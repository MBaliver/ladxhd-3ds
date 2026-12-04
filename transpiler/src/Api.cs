using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.Operations;

static class Api
{
    // Every external (non-game) member referenced, with its full signature.
    public static void Dump(Compilation comp, string path)
    {
        var set = new SortedSet<string>();
        foreach (var t in comp.SyntaxTrees)
        {
            var m = comp.GetSemanticModel(t);
            foreach (var n in t.GetRoot().DescendantNodes())
            {
                var op = m.GetOperation(n);
                if (op == null) continue;
                ISymbol s = op switch
                {
                    IInvocationOperation i => i.TargetMethod,
                    IObjectCreationOperation o => o.Constructor,
                    IPropertyReferenceOperation p => p.Property,
                    IFieldReferenceOperation f => f.Field,
                    IMethodReferenceOperation mr => mr.Method,
                    IEventReferenceOperation e => e.Event,
                    IBinaryOperation b => b.OperatorMethod,
                    IUnaryOperation u => u.OperatorMethod,
                    IConversionOperation c => c.OperatorMethod,
                    _ => null
                };
                if (s == null || Names.IsGameSymbol(s)) continue;
                if (s is IMethodSymbol ms && ms.MethodKind == MethodKind.DelegateInvoke) continue;
                var d = s is IMethodSymbol mm ? (mm.ReducedFrom ?? mm).OriginalDefinition : s.OriginalDefinition;
                set.Add($"{d.ContainingType?.ToDisplayString()} :: {d.Kind} {(d.IsStatic ? "static " : "")}{d.ToDisplayString(SymbolDisplayFormat.CSharpErrorMessageFormat)}");
            }
        }
        // Base types / interfaces of game types that are external.
        foreach (var t in Decls.Types)
        {
            if (t.BaseType != null && !Names.IsGameSymbol(t.BaseType)) set.Add($"BASE {t.BaseType.OriginalDefinition.ToDisplayString()} <- {t.Name}");
            foreach (var i in t.Interfaces.Where(i => !Names.IsGameSymbol(i))) set.Add($"IFACE {i.OriginalDefinition.ToDisplayString()} <- {t.Name}");
            foreach (var mm in t.GetMembers().OfType<IMethodSymbol>().Where(x => x.IsOverride && !Names.IsGameSymbol(Names.Root(x))))
                set.Add($"OVERRIDE {Names.Root(mm).ToDisplayString()} in {t.Name}");
        }
        File.WriteAllLines(path, set);
    }
}
