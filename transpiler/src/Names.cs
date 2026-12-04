using Microsoft.CodeAnalysis;

// C# symbols -> C++ names and types.
static class Names
{
    static readonly HashSet<string> Keywords = new()
    {
        "alignas","alignof","and","and_eq","asm","auto","bitand","bitor","bool","break","case","catch","char",
        "char8_t","char16_t","char32_t","class","compl","concept","const","consteval","constexpr","constinit",
        "const_cast","continue","co_await","co_return","co_yield","decltype","default","delete","do","double",
        "dynamic_cast","else","enum","explicit","export","extern","false","float","for","friend","goto","if",
        "inline","int","long","mutable","namespace","new","noexcept","not","not_eq","nullptr","operator","or",
        "or_eq","private","protected","public","register","reinterpret_cast","requires","return","short",
        "signed","sizeof","static","static_assert","static_cast","struct","switch","template","this",
        "thread_local","throw","true","try","typedef","typeid","typename","union","unsigned","using","virtual",
        "void","volatile","wchar_t","while","xor","xor_eq","final","override","import","module",
        // libc / platform macros and names that get in the way
        "NULL","EOF","errno","stdin","stdout","stderr","assert","min","max","DEBUG","RGB","TRUE","FALSE",
        "BIT","PI","M_PI","major","minor","linux","unix","BUFSIZ","CHAR_BIT","INT_MAX","INT_MIN",
        "KEY_A","KEY_B","KEY_X","KEY_Y","KEY_L","KEY_R","KEY_UP","KEY_DOWN","KEY_LEFT","KEY_RIGHT","KEY_START","KEY_SELECT",
        "signal","exit","abort","time","clock","index","rand","srand","abs","floor","ceil","round","sqrt",
    };

    public static string Id(string n)
    {
        n = n.Replace("@", "");
        if (n.StartsWith("<")) n = "__" + new string(n.Where(char.IsLetterOrDigit).ToArray());
        return Keywords.Contains(n) ? n + "_" : n;
    }

    // Namespace path of a type as C++ (with leading ::).
    public static string Ns(INamespaceSymbol ns)
    {
        if (ns == null || ns.IsGlobalNamespace) return "";
        var parts = new List<string>();
        for (var n = ns; n != null && !n.IsGlobalNamespace; n = n.ContainingNamespace) parts.Insert(0, Id(n.Name));
        return "::" + string.Join("::", parts);
    }

    // Unqualified C++ name of a named type (nested types are flattened: Outer_Inner).
    public static string Flat(INamedTypeSymbol t)
    {
        var n = Id(t.Name);
        for (var c = t.ContainingType; c != null; c = c.ContainingType) n = Id(c.Name) + "_" + n;
        return n;
    }

    public static string Qualified(INamedTypeSymbol t) => Ns(t.ContainingNamespace) + "::" + Flat(t);

    public static bool IsRef(ITypeSymbol t) =>
        t.TypeKind is TypeKind.Class or TypeKind.Interface or TypeKind.Delegate or TypeKind.Array
        || t.SpecialType == SpecialType.System_String || t.SpecialType == SpecialType.System_Object
        || (t is ITypeParameterSymbol tp && tp.HasReferenceTypeConstraint);

    public static bool IsDelegate(ITypeSymbol t) => t.TypeKind == TypeKind.Delegate;

    // C++ type of a value of type t (references are pointers).
    public static string Type(ITypeSymbol t)
    {
        switch (t.SpecialType)
        {
            case SpecialType.System_Void: return "void";
            case SpecialType.System_Boolean: return "bool";
            case SpecialType.System_Byte: return "uint8_t";
            case SpecialType.System_SByte: return "int8_t";
            case SpecialType.System_Int16: return "int16_t";
            case SpecialType.System_UInt16: return "uint16_t";
            case SpecialType.System_Int32: return "int32_t";
            case SpecialType.System_UInt32: return "uint32_t";
            case SpecialType.System_Int64: return "int64_t";
            case SpecialType.System_UInt64: return "uint64_t";
            case SpecialType.System_Single: return "float";
            case SpecialType.System_Double: return "double";
            case SpecialType.System_Decimal: return "double";
            case SpecialType.System_Char: return "char16_t";
            case SpecialType.System_String: return "::System::String*";
            case SpecialType.System_Object: return "::System::Object*";
            case SpecialType.System_IntPtr: return "intptr_t";
        }
        if (t is IArrayTypeSymbol a)
            return a.Rank == 1 ? $"::System::Array<{Type(a.ElementType)}>*" : $"::System::Array{a.Rank}<{Type(a.ElementType)}>*";
        if (t is ITypeParameterSymbol p) return Id(p.Name);
        if (t is IPointerTypeSymbol pt) return Type(pt.PointedAtType) + "*";
        if (t is INamedTypeSymbol n)
        {
            if (n.TypeKind == TypeKind.Delegate) return DelegateType(n) + "*";
            if (n.IsTupleType) return "::System::ValueTuple<" + string.Join(", ", n.TupleElements.Select(e => Type(e.Type))) + ">";
            // Runtime names that differ from the .NET ones (templates can't share a name with a class).
            var full = n.OriginalDefinition.ToDisplayString();
            if (full == "System.Array") return "::System::ArrayBase*";
            if (full == "System.IComparable") return "::System::IComparableNG*";
            var name = Qualified(n.OriginalDefinition);
            if (n.TypeArguments.Length > 0 && n.IsGenericType)
                name += "<" + string.Join(", ", AllTypeArgs(n).Select(Type)) + ">";
            return n.TypeKind is TypeKind.Struct or TypeKind.Enum ? name : name + "*";
        }
        if (t is IDynamicTypeSymbol) return "::System::Object*";
        return "/*?type " + t + "*/void*";
    }

    // Type arguments including those of containing generic types (flattened nested generics).
    static IEnumerable<ITypeSymbol> AllTypeArgs(INamedTypeSymbol n)
    {
        var list = new List<ITypeSymbol>();
        for (var c = n; c != null; c = c.ContainingType) list.InsertRange(0, c.TypeArguments);
        return list;
    }

    // The class itself (no pointer) for use in gc_new<>, ::, casts.
    public static string Class(ITypeSymbol t)
    {
        var s = Type(t);
        return s.EndsWith("*") ? s[..^1] : s;
    }

    public static string DelegateType(INamedTypeSymbol d)
    {
        var m = d.DelegateInvokeMethod;
        return $"::System::Delegate<{Type(m.ReturnType)}({string.Join(", ", m.Parameters.Select(Param))})>";
    }

    public static string Param(IParameterSymbol p) =>
        Type(p.Type) + (p.RefKind != RefKind.None ? "&" : "");

    // ---- member names: overloads get a stable suffix from the root declaration ----
    static readonly Dictionary<ISymbol, string> _memberName = new(SymbolEqualityComparer.Default);

    public static IMethodSymbol Root(IMethodSymbol m)
    {
        m = m.OriginalDefinition;
        if (m.ReducedFrom != null) m = m.ReducedFrom;
        while (m.OverriddenMethod != null) m = m.OverriddenMethod.OriginalDefinition;
        // An implementation of an interface method takes the interface method's name.
        if (m.ContainingType != null && m.ContainingType.TypeKind != TypeKind.Interface && m.MethodKind == MethodKind.Ordinary)
            foreach (var i in m.ContainingType.AllInterfaces)
                foreach (var im in i.GetMembers(m.Name).OfType<IMethodSymbol>())
                    if (SymbolEqualityComparer.Default.Equals(m.ContainingType.FindImplementationForInterfaceMember(im)?.OriginalDefinition, m))
                        return Root(im);
        if (m.ExplicitInterfaceImplementations.Length > 0) return Root(m.ExplicitInterfaceImplementations[0]);
        return m;
    }

    public static string Method(IMethodSymbol m)
    {
        var r = Root(m);
        if (_memberName.TryGetValue(r, out var s)) return s;
        var name = r.MethodKind == MethodKind.Constructor ? "__ctor" : Id(r.Name);
        if (r.MethodKind == MethodKind.ExplicitInterfaceImplementation) name = Id(r.Name.Split('.').Last());
        // Overloaded in its type hierarchy (or ctor overloads)? Add a signature suffix.
        if (IsGameSymbol(r) && Overloaded(r)) name += "_" + Sig(r);
        _memberName[r] = name;
        return name;
    }

    static bool Overloaded(IMethodSymbol m)
    {
        if (m.MethodKind == MethodKind.Constructor)
            return m.ContainingType.InstanceConstructors.Length > 1;
        for (var t = m.ContainingType; t != null; t = t.BaseType)
            if (t.GetMembers(m.Name).OfType<IMethodSymbol>().Any(o => !SymbolEqualityComparer.Default.Equals(Root(o), m) && o.MethodKind == m.MethodKind))
                return true;
        foreach (var i in m.ContainingType.AllInterfaces)
            if (i.GetMembers(m.Name).OfType<IMethodSymbol>().Any(o => !SymbolEqualityComparer.Default.Equals(Root(o), m)))
                return true;
        return false;
    }

    static string Sig(IMethodSymbol m)
    {
        if (m.Parameters.Length == 0) return "0";
        return string.Join("_", m.Parameters.Select(p => Short(p.Type) + (p.RefKind != RefKind.None ? "R" : "")));
    }

    static string Short(ITypeSymbol t)
    {
        if (t is IArrayTypeSymbol a) return Short(a.ElementType) + "A";
        if (t is INamedTypeSymbol n && n.TypeArguments.Length > 0) return Id(n.Name) + string.Join("", n.TypeArguments.Select(Short));
        return t.SpecialType switch
        {
            SpecialType.System_Int32 => "i", SpecialType.System_Single => "f", SpecialType.System_Boolean => "b",
            SpecialType.System_String => "s", SpecialType.System_Double => "d", SpecialType.System_Object => "o",
            _ => Id(t.Name),
        };
    }

    public static bool IsGameSymbol(ISymbol s) => s.ContainingAssembly?.Name == "ProjectZ.Core";

    public static string Field(IFieldSymbol f)
    {
        if (f.AssociatedSymbol is IPropertySymbol p) return "__p_" + Id(p.Name);
        return Id(f.Name);
    }

    public static string Prop(IPropertySymbol p) => p.IsIndexer ? "Item" : Id((p.ExplicitInterfaceImplementations.FirstOrDefault() ?? p).Name);

    public static string Local(ISymbol l) => Id(l.Name);
}
