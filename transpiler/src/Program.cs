using System.Text;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp.Syntax;

// LADX HD transpiler: ProjectZ.Core (C#) -> C++ for the 3DS port.
// usage: transpiler <out dir> [overrides dir]
var outDir = args.Length > 0 ? args[0] : "../gen";
var overrides = args.Length > 1 ? args[1] : "../overrides";
Directory.CreateDirectory(outDir);

var comp = Load.Compile(overrides);
var errors = comp.GetDiagnostics().Where(d => d.Severity == DiagnosticSeverity.Error).ToList();
if (errors.Count > 0)
{
    foreach (var e in errors.Take(30)) Console.WriteLine(e);
    Console.WriteLine($"{errors.Count} C# errors");
    return 1;
}
Bodies.Comp = comp;
Decls.Collect(comp);
if (args.Length > 2 && args[2] == "api") { Api.Dump(comp, Path.Combine(outDir, "api.txt")); return 0; }

// Method bodies are collected while the declarations are emitted.
var bodies = new List<(string file, string code)>();
var genericBodies = new StringBuilder();
Decls.BodyProvider = m =>
{
    var code = m.IsImplicitlyDeclared && m.MethodKind == MethodKind.Constructor
        ? ImplicitCtor(m)
        : Bodies.MethodDefinition(m, false);
    if (code == null) return ";";
    if (Decls.IsGeneric(m.ContainingType) || m.TypeParameters.Length > 0) genericBodies.AppendLine(System.Text.RegularExpressions.Regex.IsMatch(code, "^template<[^>]*> ") ? System.Text.RegularExpressions.Regex.Replace(code, "^((?:template<[^>]*> )+)", "$1inline ") : "inline " + code);
    else bodies.Add((m.DeclaringSyntaxReferences.FirstOrDefault()?.SyntaxTree.FilePath ?? "implicit", code));
    return ";";
};
string ImplicitCtor(IMethodSymbol m)
{
    var t = m.ContainingType;
    if (t.TypeKind == TypeKind.Struct) return null;
    var syn = t.DeclaringSyntaxReferences[0].GetSyntax();
    return Bodies.MethodDefinition(m, false, syn);
}

var types = Decls.Emit();
var sbT = new StringBuilder(types);
sbT.Replace("#include \"runtime.h\"", "#include \"runtime.h\"\nextern ::System::String* __strtab[];\n#define __S(i) (::__strtab[i])");
File.WriteAllText(Path.Combine(outDir, "types.h"), sbT.ToString());
File.WriteAllText(Path.Combine(outDir, "types_impl.h"), "#pragma once\n#include \"types.h\"\n" + genericBodies);

// Bodies: unity build in N parts.
const int Parts = 24;
var byFile = bodies.GroupBy(b => b.file).OrderBy(g => g.Key).ToList();
var parts = Enumerable.Range(0, Parts).Select(_ => new StringBuilder("// Generated. Do not edit.\n#include \"types_impl.h\"\n")).ToArray();
var sizes = new long[Parts];
foreach (var g in byFile)
{
    var i = Array.IndexOf(sizes, sizes.Min());
    parts[i].AppendLine($"// ---- {Path.GetFileName(g.Key)}");
    foreach (var b in g) { parts[i].AppendLine(b.code); sizes[i] += b.code.Length; }
}
for (int i = 0; i < Parts; i++) File.WriteAllText(Path.Combine(outDir, $"part{i:D2}.cpp"), parts[i].ToString());

// Statics: initializers in dependency order, GC roots.
var st = new StringBuilder("// Generated. Do not edit.\n#include \"types_impl.h\"\n");
var inits = Bodies.StaticInits;
foreach (var (t, code) in inits)
    st.AppendLine($"void {Names.Class(t)}::__cinit() {{\n{code}}}");
var names = inits.Select(i => Names.Class(i.Item1)).ToList();
var order = new List<int>(); var state = new int[inits.Count];
void Visit(int i)
{
    if (state[i] != 0) return;
    state[i] = 1;
    for (int j = 0; j < inits.Count; j++)
        if (j != i && inits[i].Item2.Contains(names[j] + "::")) Visit(j);
    state[i] = 2; order.Add(i);
}
for (int i = 0; i < inits.Count; i++) Visit(i);
foreach (var t in Decls.Types.Where(t => !Decls.IsGeneric(t) && t.TypeKind is TypeKind.Class or TypeKind.Struct or TypeKind.Interface))
{
    var fs = t.GetMembers().OfType<IFieldSymbol>().Where(f => f.IsStatic && !f.IsConst).ToList();
    if (fs.Count == 0) continue;
    var ns = Names.Ns(t.ContainingNamespace);
    if (ns.Length > 0) st.AppendLine($"namespace {ns[2..]} {{");
    foreach (var f in fs)
        st.AppendLine($"    {Names.Type(f.Type)} {Names.Flat(t)}::{Names.Field(f)}{{}};");
    if (ns.Length > 0) st.AppendLine("}");
}
st.AppendLine("void __init_statics() {");
foreach (var i in order) st.AppendLine($"    {names[i]}::__cinit();");
st.AppendLine("}");
st.AppendLine("void __trace_statics() {");
foreach (var t in Decls.Types.Where(t => !Decls.IsGeneric(t)))
    foreach (var f in t.GetMembers().OfType<IFieldSymbol>().Where(f => f.IsStatic && !f.IsConst && Bodies.NeedsTrace(f.Type)))
        st.AppendLine($"    ::System::gc_mark({Names.Class(t)}::{Names.Field(f)});");
st.AppendLine("}");
File.WriteAllText(Path.Combine(outDir, "statics.cpp"), st.ToString());

// String literals.
var ss = new StringBuilder("// Generated. Do not edit.\n#include \"runtime.h\"\n");
ss.AppendLine($"::System::String* __strtab[{Math.Max(1, Bodies.Strings.Count)}];");
ss.AppendLine("void __init_strings() {");
for (int i = 0; i < Bodies.Strings.Count; i++)
{
    var s = Bodies.Strings[i];
    ss.AppendLine($"    {{ static const char16_t d[] = {{{string.Join(",", s.Select(c => ((int)c).ToString()))}{(s.Length == 0 ? "" : ",")}0}}; __strtab[{i}] = ::System::String::Lit(d, {s.Length}); }}");
}
ss.AppendLine("}");
File.WriteAllText(Path.Combine(outDir, "strings.cpp"), ss.ToString());

// Reflection: constructors and reflected fields of classes (object templates, GameSettings, EnemyLives, ModFile).
var rf = new StringBuilder("// Generated. Do not edit.\n#include \"types_impl.h\"\n");
rf.AppendLine("void __register_types() {");
foreach (var t in Decls.Types.Where(t => t.TypeKind == TypeKind.Class && !Decls.IsGeneric(t)))
{
    var cls = Names.Class(t);
    rf.AppendLine($"    {{ auto ty = ::System::TypeOf<{cls}>(); ty->Name = __S_lit(u\"{t.Name}\"); ty->FullName = __S_lit(u\"{t.ToDisplayString()}\");");
    if (t.BaseType != null) rf.AppendLine($"      ty->BaseType = ::System::TypeOf<{Names.Class(t.BaseType)}>();");
    if (!t.IsAbstract && !t.IsStatic && (t.AllInterfaces.Any(i => i.Name == "IDisposable") || InheritsGameObject(t)))
        foreach (var c in t.InstanceConstructors.Where(c => c.DeclaredAccessibility == Accessibility.Public))
        {
            var ps = c.Parameters;
            var types2 = string.Join(", ", ps.Select(p => $"::System::TypeOf<{Names.Class(p.Type)}>()"));
            var call = string.Join(", ", ps.Select((p, i) => Names.IsRef(p.Type) ? $"::System::cast<{Names.Class(p.Type)}>(a->at({i}))" : $"::System::unbox<{Names.Type(p.Type)}>(a->at({i}))"));
            rf.AppendLine($"      ty->AddConstructor({{{types2}}}, [](::System::Array<::System::Object*>* a) -> ::System::Object* {{ return (::System::gc_alloc<{cls}>())->{Names.Method(c)}({call}); }});");
        }
    foreach (var f in t.GetMembers().OfType<IFieldSymbol>().Where(f => !f.IsConst && f.AssociatedSymbol == null && IsReflectedField(f.Type)))
    {
        if (!f.IsStatic && t.IsStatic) continue;
        var fname = Names.Field(f);
        var ftype = Names.Type(f.Type);
        var isPub = f.DeclaredAccessibility == Accessibility.Public ? "true" : "false";
        var isStat = f.IsStatic ? "true" : "false";
        string getExpr = f.IsStatic
            ? (f.Type.SpecialType == SpecialType.System_String ? $"static_cast<::System::Object*>({cls}::{fname})" : $"::System::box<{ftype}>({cls}::{fname})")
            : (f.Type.SpecialType == SpecialType.System_String ? $"([&]() -> ::System::Object* {{ auto* __o = dynamic_cast<{cls}*>(o); return __o ? static_cast<::System::Object*>(__o->{fname}) : nullptr; }}())" : $"([&]() -> ::System::Object* {{ auto* __o = dynamic_cast<{cls}*>(o); return __o ? ::System::box<{ftype}>(__o->{fname}) : nullptr; }}())");
        string valExpr = f.Type.SpecialType == SpecialType.System_String
            ? "::System::cast<::System::String>(v)"
            : $"::System::unbox<{ftype}>(v)";
        string setStmt = f.IsStatic
            ? $"{cls}::{fname} = {valExpr};"
            : $"if (auto* __o = dynamic_cast<{cls}*>(o)) __o->{fname} = {valExpr};";
        rf.AppendLine($"      ty->AddField(u\"{f.Name}\", ::System::TypeOf<{Names.Class(f.Type)}>(), [](::System::Object* o) -> ::System::Object* {{ return {getExpr}; }}, [](::System::Object* o, ::System::Object* v) {{ {setStmt} }}, {isStat}, {isPub});");
    }
    rf.AppendLine("    }");
}
rf.AppendLine("}");
File.WriteAllText(Path.Combine(outDir, "reflection.cpp"), rf.ToString());

Console.WriteLine($"types {Decls.Types.Count}, methods {bodies.Count}, strings {Bodies.Strings.Count}, unsupported {Bodies.Unsupported.Count}");
File.WriteAllLines(Path.Combine(outDir, "unsupported.txt"), Bodies.Unsupported.GroupBy(u => u.Split(" at ")[0]).OrderByDescending(g => g.Count())
    .Select(g => $"{g.Count(),5} {g.Key}   e.g. {g.First().Split(" at ").Last()}"));
return 0;

static bool InheritsGameObject(INamedTypeSymbol t)
{
    for (var b = t; b != null; b = b.BaseType) if (b.Name == "GameObject") return true;
    return false;
}

static bool IsReflectedField(ITypeSymbol t)
{
    if (t.TypeKind == TypeKind.Enum) return true;
    return t.SpecialType is SpecialType.System_Boolean or SpecialType.System_Char
        or SpecialType.System_SByte or SpecialType.System_Byte
        or SpecialType.System_Int16 or SpecialType.System_UInt16
        or SpecialType.System_Int32 or SpecialType.System_UInt32
        or SpecialType.System_Int64 or SpecialType.System_UInt64
        or SpecialType.System_Single or SpecialType.System_Double
        or SpecialType.System_String;
}
