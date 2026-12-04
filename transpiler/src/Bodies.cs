using System.Globalization;
using System.Text;
using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.CSharp.Syntax;
using Microsoft.CodeAnalysis.Operations;

// Method bodies: Roslyn IOperation trees -> C++.
class Bodies
{
    public static Compilation Comp;
    public static List<string> Strings = new();
    static readonly Dictionary<string, int> _strIndex = new();
    public static List<string> Unsupported = new();

    readonly SemanticModel _model;
    readonly StringBuilder _out = new();
    int _indent = 1;
    int _tmp;
    readonly HashSet<ISymbol> _cells = new(SymbolEqualityComparer.Default);   // captured locals -> heap cells
    readonly List<string> _hoist = new();                                     // declarations for the current statement
    readonly Dictionary<ILabelSymbol, string> _breakAs = new(SymbolEqualityComparer.Default);
    readonly Stack<string> _condAccess = new();
    IMethodSymbol _method;
    bool _iterator;
    string _iterList;

    Bodies(SemanticModel model) { _model = model; }

    // ================================================================ entry points

    public static string MethodDefinition(IMethodSymbol m, bool inlineInClass, SyntaxNode forced = null)
    {
        var syn = forced ?? m.DeclaringSyntaxReferences.FirstOrDefault()?.GetSyntax();
        if (syn == null) return null;
        var model = Comp.GetSemanticModel(syn.SyntaxTree);
        var b = new Bodies(model) { _method = m };
        return b.Method(m, syn, inlineInClass);
    }

    string Header(IMethodSymbol m, bool inlineInClass)
    {
        var t = m.ContainingType;
        var cls = Names.Class(t);
        string tpl = "";
        if (Decls.IsGeneric(t))
        {
            var ps = new List<ITypeParameterSymbol>();
            for (var c = t; c != null; c = c.ContainingType) ps.InsertRange(0, c.TypeParameters);
            tpl = "template<" + string.Join(", ", ps.Select(p => "class " + Names.Id(p.Name))) + "> ";
            cls = Names.Qualified(t.OriginalDefinition) + "<" + string.Join(", ", ps.Select(p => Names.Id(p.Name))) + ">";
        }
        if (m.TypeParameters.Length > 0)
            tpl += "template<" + string.Join(", ", m.TypeParameters.Select(p => "class " + Names.Id(p.Name))) + "> ";
        var pars = Decls.Params(m);
        switch (m.MethodKind)
        {
            case MethodKind.Constructor when t.TypeKind == TypeKind.Struct:
                return $"{tpl}{cls}::{Names.Flat(t)}({pars})";
            case MethodKind.Constructor:
                return $"{tpl}auto {cls}::{Names.Method(m)}({pars}) -> {Names.Type(t)}";
            case MethodKind.StaticConstructor:
                return null;
            case MethodKind.PropertyGet:
            {
                var p = (IPropertySymbol)m.AssociatedSymbol;
                return $"{tpl}auto {cls}::get_{Names.Prop(p)}({pars}) -> {Names.Type(p.Type)}";
            }
            case MethodKind.PropertySet:
            {
                var p = (IPropertySymbol)m.AssociatedSymbol;
                return $"{tpl}void {cls}::set_{Names.Prop(p)}({pars})";
            }
            default:
                return $"{tpl}auto {cls}::{Names.Method(m)}({pars}) -> {Names.Type(m.ReturnType)}";
        }
    }

    IOperation GetExprOp(ExpressionSyntax e)
    {
        while (e is ParenthesizedExpressionSyntax p) e = p.Expression;
        return _model.GetOperation(e);
    }

    string Method(IMethodSymbol m, SyntaxNode syn, bool inlineInClass)
    {
        var head = Header(m, inlineInClass);
        if (head == null) return null;
        IOperation body = null;
        ConstructorInitializerSyntax init = null;
        switch (syn)
        {
            case BaseMethodDeclarationSyntax bm:
                body = (IOperation)(bm.Body != null ? _model.GetOperation(bm.Body) : bm.ExpressionBody != null ? GetExprOp(bm.ExpressionBody.Expression) : null);
                if (bm is ConstructorDeclarationSyntax cd) init = cd.Initializer;
                break;
            case AccessorDeclarationSyntax acc:
                body = acc.Body != null ? _model.GetOperation(acc.Body) : acc.ExpressionBody != null ? GetExprOp(acc.ExpressionBody.Expression) : null;
                break;
            case ArrowExpressionClauseSyntax arrow:
                body = GetExprOp(arrow.Expression);
                break;
            case TypeDeclarationSyntax:      // implicit default ctor
                break;
            default:
                return $"// unsupported member syntax {syn.Kind()}\n";
        }
        bool member = syn is not TypeDeclarationSyntax;
        if (member) FindCells(syn);
        _iterator = member && syn.DescendantNodes().OfType<YieldStatementSyntax>().Any() && m.ReturnType is INamedTypeSymbol { TypeArguments.Length: 1 };
        var sb = new StringBuilder();
        sb.AppendLine(head + " {");
        // Captured parameters live in cells.
        foreach (var p in m.Parameters.Where(p => _cells.Contains(p)))
            Line($"auto __c_{Names.Local(p)} = ::System::gc_new<::System::Cell<{Names.Type(p.Type)}>>({Names.Local(p)});");
        if (_iterator)
        {
            var elem = ((INamedTypeSymbol)m.ReturnType).TypeArguments[0];
            _iterList = "__yield";
            Line($"auto __yield = ::System::gc_new<::System::Collections::Generic::List<{Names.Type(elem)}>>();");
        }
        if (m.MethodKind == MethodKind.Constructor && m.ContainingType.TypeKind != TypeKind.Struct)
            Ctor(m, init);
        if (m.MethodKind == MethodKind.Constructor && m.ContainingType.TypeKind == TypeKind.Struct && init != null && init.ThisOrBaseKeyword.IsKind(SyntaxKind.ThisKeyword))
            Line($"*this = {Names.Flat(m.ContainingType)}({string.Join(", ", init.ArgumentList.Arguments.Select(a => Expr(GetExprOp(a.Expression))))});");
        if (body is IBlockOperation blk)
        {
            var hoisted = LocalFunctions(blk);
            foreach (var s in blk.Operations) if (s is not ILocalFunctionOperation lf || !hoisted.Contains(lf.Symbol)) Stmt(s);
        }
        else if (body != null)
        {
            var e = body is IExpressionStatementOperation es ? es.Operation : body;
            if (m.ReturnsVoid || m.MethodKind == MethodKind.Constructor || m.MethodKind == MethodKind.PropertySet) Line(WithHoist(Expr(e)) + ";");
            else { var x = Expr(e, ReturnType(m)); Flush(); Line($"return {x};"); }
        }
        if (_iterator) Line("return __yield;");
        if (m.MethodKind == MethodKind.Constructor && m.ContainingType.TypeKind != TypeKind.Struct) Line("return this;");
        sb.Append(_out);
        sb.AppendLine("}");
        return sb.ToString();
    }

    static bool InNestedFunc(IOperation op)
    {
        for (var p = op.Parent; p != null; p = p.Parent)
            if (p is IAnonymousFunctionOperation or ILocalFunctionOperation) return true;
        return false;
    }

    ITypeSymbol ReturnType(IMethodSymbol m) =>
        m.MethodKind == MethodKind.PropertyGet ? ((IPropertySymbol)m.AssociatedSymbol).Type : m.ReturnType;

    void Ctor(IMethodSymbol m, ConstructorInitializerSyntax init)
    {
        var t = m.ContainingType;
        bool chainsThis = init != null && init.ThisOrBaseKeyword.IsKind(SyntaxKind.ThisKeyword);
        if (!chainsThis) FieldInitializers(t, false);
        if (init != null)
        {
            var op = _model.GetOperation(init);
            IInvocationOperation inv = op as IInvocationOperation ?? (op as IExpressionStatementOperation)?.Operation as IInvocationOperation;
            if (inv != null)
            {
                var target = inv.TargetMethod;
                var args = Args(inv.Arguments, target);
                if (Names.IsGameSymbol(target))
                    Line(WithHoist($"this->{Names.Class(target.ContainingType)}::{Names.Method(target)}({args})") + ";");
                else
                    Line(WithHoist($"this->{Names.Class(target.ContainingType)}::__ctor({args})") + ";");
            }
        }
        else if (t.BaseType != null && t.BaseType.SpecialType != SpecialType.System_Object)
        {
            var bc = t.BaseType.InstanceConstructors.FirstOrDefault(c => c.Parameters.Length == 0 || c.Parameters.All(p => p.IsOptional));
            if (bc != null && Names.IsGameSymbol(bc))
                Line($"this->{Names.Class(t.BaseType)}::{Names.Method(bc)}({string.Join(", ", bc.Parameters.Select(p => Literal(p.ExplicitDefaultValue, p.Type)))});");
            else if (!Names.IsGameSymbol(t.BaseType)) Line($"this->{Names.Class(t.BaseType)}::__ctor();");
        }
    }

    // Field / auto-property initializers (instance: run in every ctor that doesn't chain to this()).
    void FieldInitializers(INamedTypeSymbol t, bool statics)
    {
        foreach (var m in t.GetMembers())
        {
            if (m.IsStatic != statics) continue;
            EqualsValueClauseSyntax ev = null;
            string target = null;
            ITypeSymbol ty = null;
            if (m is IFieldSymbol f && !f.IsConst && f.AssociatedSymbol == null)
            {
                ev = (f.DeclaringSyntaxReferences.FirstOrDefault()?.GetSyntax() as VariableDeclaratorSyntax)?.Initializer;
                target = (statics ? Names.Class(t) + "::" : "this->") + Names.Field(f);
                ty = f.Type;
            }
            else if (m is IPropertySymbol p && Decls.IsAuto(p))
            {
                ev = (p.DeclaringSyntaxReferences.FirstOrDefault()?.GetSyntax() as PropertyDeclarationSyntax)?.Initializer;
                target = (statics ? Names.Class(t) + "::" : "this->") + "__p_" + Names.Id(p.Name);
                ty = p.Type;
            }
            if (ev == null) continue;
            var model = Comp.GetSemanticModel(ev.SyntaxTree);
            var saved = (Bodies)null;
            var op = model.GetOperation(ev) switch
            {
                IFieldInitializerOperation fi => fi.Value,
                IPropertyInitializerOperation pi => pi.Value,
                var o => o,
            };
            if (op == null) continue;
            var sub = new Bodies(model) { _method = _method, _indent = _indent };
            sub.FindCells(ev);
            var x = sub.Expr(op, ty);
            sub.Flush();
            _out.Append(sub._out);
            Line($"{target} = {x};");
            _ = saved;
        }
    }

    public static string StaticInitInline(INamedTypeSymbol t, bool generic)
    {
        // Static field initializers + static constructor body.
        var b = new Bodies(null) { _indent = 2 };
        b.FieldInitializers(t, true);
        var cctor = t.StaticConstructors.FirstOrDefault(c => !c.IsImplicitlyDeclared && c.DeclaringSyntaxReferences.Length > 0);
        if (cctor != null)
        {
            var syn = cctor.DeclaringSyntaxReferences[0].GetSyntax() as ConstructorDeclarationSyntax;
            var model = Comp.GetSemanticModel(syn.SyntaxTree);
            var sub = new Bodies(model) { _method = cctor, _indent = 2 };
            sub.FindCells(syn);
            if (syn.Body != null && model.GetOperation(syn.Body) is IBlockOperation blk) foreach (var s in blk.Operations) sub.Stmt(s);
            b._out.Append(sub._out);
        }
        if (b._out.Length == 0) return " {}";
        if (!generic)
        {
            StaticInits.Add((t, b._out.ToString()));
            return ";";
        }
        return " {\n" + b._out + "    }";
    }
    public static List<(INamedTypeSymbol, string)> StaticInits = new();

    // Locals / parameters captured by lambdas become heap cells (shared, GC-traced).
    void FindCells(SyntaxNode root)
    {
        if (_model == null) return;
        foreach (var lam in root.DescendantNodes().Where(n => n is AnonymousFunctionExpressionSyntax || n is LocalFunctionStatementSyntax))
        {
            DataFlowAnalysis df;
            try { df = lam is LocalFunctionStatementSyntax lf ? (lf.Body != null ? _model.AnalyzeDataFlow(lf.Body) : _model.AnalyzeDataFlow(lf.ExpressionBody.Expression)) : _model.AnalyzeDataFlow(((AnonymousFunctionExpressionSyntax)lam).Body); }
            catch { continue; }
            if (df == null || !df.Succeeded) continue;
            // Variables used inside the lambda but declared outside it.
            foreach (var s in df.ReadInside.Concat(df.WrittenInside))
                if ((s is ILocalSymbol || s is IParameterSymbol) && !df.VariablesDeclared.Contains(s, SymbolEqualityComparer.Default)
                    && !(s is IParameterSymbol ps && SymbolEqualityComparer.Default.Equals(ps.ContainingSymbol, LambdaSymbol(lam))) && !s.IsImplicitlyDeclared)
                {
                    if (lam is LocalFunctionStatementSyntax) continue;   // local functions capture by reference
                    if (s is IParameterSymbol p2 && p2.ContainingSymbol is IMethodSymbol cm && cm.MethodKind is MethodKind.AnonymousFunction or MethodKind.LocalFunction && !lam.Ancestors().Any(a => SymbolEqualityComparer.Default.Equals(LambdaSymbol(a), cm))) continue;
                    _cells.Add(s);
                }
        }
    }

    ISymbol LambdaSymbol(SyntaxNode n) => n is AnonymousFunctionExpressionSyntax or LocalFunctionStatementSyntax ? _model.GetSymbolInfo(n).Symbol ?? _model.GetDeclaredSymbol(n) : null;

    // ================================================================ output helpers

    void Line(string s) { _out.Append(new string(' ', _indent * 4)).AppendLine(s); }
    void Flush() { foreach (var h in _hoist) Line(h); _hoist.Clear(); }
    string WithHoist(string s) { Flush(); return s; }
    string Tmp() => "__t" + (++_tmp);

    void Unsup(IOperation op, string what)
    {
        var loc = op?.Syntax?.GetLocation().GetLineSpan();
        Unsupported.Add($"{what} at {loc?.Path}:{loc?.StartLinePosition.Line + 1}");
    }

    // ================================================================ statements

    void Stmt(IOperation op)
    {
        switch (op)
        {
            case IBlockOperation b:
            {
                Line("{"); _indent++;
                var hoisted = LocalFunctions(b);
                foreach (var s in b.Operations) if (s is not ILocalFunctionOperation lf || !hoisted.Contains(lf.Symbol)) Stmt(s);
                _indent--; Line("}");
                break;
            }
            case IVariableDeclarationGroupOperation g:
                foreach (var d in g.Declarations)
                    foreach (var v in d.Declarators)
                    {
                        var sym = v.Symbol;
                        var init = v.Initializer?.Value ?? d.Initializer?.Value;
                        var ty = Names.Type(sym.Type);
                        if (sym.IsRef)
                        {
                            var rv = Expr(init); Flush();
                            Line($"{ty}& {Names.Local(sym)} = {rv};");
                            continue;
                        }
                        var val = init != null ? Expr(init, sym.Type) : Default(sym.Type);
                        Flush();
                        if (_cells.Contains(sym)) Line($"auto {Names.Local(sym)} = ::System::gc_new<::System::Cell<{ty}>>({val});");
                        else Line($"{ty} {Names.Local(sym)} = {val};");
                    }
                break;
            case IExpressionStatementOperation es:
            {
                var x = StmtExpr(es.Operation);
                Flush();
                if (x.Length > 0) Line(x + ";");
                break;
            }
            case IConditionalOperation c:
                If(c, false);
                break;
            case IWhileLoopOperation w:
            {
                var lbl = LoopLabels(w);
                if (w.ConditionIsTop)
                {
                    var cond = w.Condition != null ? Expr(w.Condition) : "true";
                    Flush();
                    Line($"while ({cond})");
                    Body(w.Body);
                }
                else
                {
                    Line("do");
                    Body(w.Body);
                    var cond = Expr(w.Condition);
                    if (_hoist.Count > 0) { Unsup(w, "do-while condition declarations"); _hoist.Clear(); }
                    Line($"while ({cond});");
                }
                break;
            }
            case IForLoopOperation f:
            {
                LoopLabels(f);
                Line("{"); _indent++;
                foreach (var s in f.Before) Stmt(s);
                var cond = f.Condition != null ? Expr(f.Condition) : "";
                Flush();
                var steps = string.Join(", ", f.AtLoopBottom.Select(s => StmtExpr(s is IExpressionStatementOperation e ? e.Operation : s)));
                if (_hoist.Count > 0) { Unsup(f, "for-step declarations"); _hoist.Clear(); }
                Line($"for (; {cond}; {steps})");
                Body(f.Body);
                _indent--; Line("}");
                break;
            }
            case IForEachLoopOperation fe:
                ForEach(fe);
                break;
            case IBranchOperation br:
                Branch(br);
                break;
            case IReturnOperation r when r.Kind == OperationKind.YieldReturn:
            {
                var x = Expr(r.ReturnedValue, ((INamedTypeSymbol)_method.ReturnType).TypeArguments[0]);
                Flush();
                Line($"{_iterList}->Add({x});");
                break;
            }
            case IReturnOperation r when r.Kind == OperationKind.YieldBreak:
                Line($"return {_iterList};");
                break;
            case IReturnOperation r:
                if (r.ReturnedValue == null)
                {
                    if (_iterator) Line($"return {_iterList};");
                    else if (_method.MethodKind == MethodKind.Constructor && _method.ContainingType.TypeKind != TypeKind.Struct && !InNestedFunc(r)) Line("return this;");
                    else Line("return;");
                    break;
                }
                {
                    var rt = CurrentReturnType(r);
                    var x = Expr(r.ReturnedValue, rt);
                    Flush();
                    Line($"return {x};");
                }
                break;
            case ISwitchOperation sw:
                Switch(sw);
                break;
            case ITryOperation tr:
                Try(tr);
                break;
            case ILockOperation lk:
                Line("{"); _indent++;
                var lx = Expr(lk.LockedValue); Flush();
                Line($"::System::Lock __lock{_indent}({lx});");
                Body(lk.Body);
                _indent--; Line("}");
                break;
            case IUsingOperation us:
            {
                Line("{"); _indent++;
                if (us.Resources is IVariableDeclarationGroupOperation vg)
                {
                    Stmt(vg);
                    foreach (var d in vg.Declarations) foreach (var v in d.Declarators)
                        Line($"::System::Finally __dispose_{Names.Local(v.Symbol)}([&]{{ if ({Names.Local(v.Symbol)}) {Names.Local(v.Symbol)}->Dispose(); }});");
                }
                else if (us.Resources != null)
                {
                    var t = Tmp();
                    var x = Expr(us.Resources); Flush();
                    Line($"auto {t} = {x};");
                    Line($"::System::Finally __dispose_{t}([&]{{ if ({t}) {t}->Dispose(); }});");
                }
                Body(us.Body);
                _indent--; Line("}");
                break;
            }
            case IUsingDeclarationOperation ud:
                Stmt(ud.DeclarationGroup);
                foreach (var d in ud.DeclarationGroup.Declarations) foreach (var v in d.Declarators)
                    Line($"::System::Finally __dispose_{Names.Local(v.Symbol)}([&]{{ if ({Names.Local(v.Symbol)}) {Names.Local(v.Symbol)}->Dispose(); }});");
                break;
            case IThrowOperation th:
            {
                var x = th.Exception != null ? Expr(th.Exception) : null; Flush();
                Line(x != null ? $"throw {x};" : "throw;");
                break;
            }
            case IEmptyOperation:
                break;
            case ILabeledOperation lb:
                Line($"{Names.Id(lb.Label.Name)}:;");
                if (lb.Operation != null) Stmt(lb.Operation);
                break;
            case ILocalFunctionOperation lf:
                LocalFunction(lf);
                break;
            default:
                Unsup(op, "statement " + op.Kind);
                Line($"/* UNSUPPORTED statement {op.Kind} */ ::System::unsupported();");
                break;
        }
    }

    ITypeSymbol CurrentReturnType(IOperation r)
    {
        for (var p = r.Parent; p != null; p = p.Parent)
        {
            if (p is IAnonymousFunctionOperation af) return af.Symbol.ReturnType;
            if (p is ILocalFunctionOperation lf) return lf.Symbol.ReturnType;
        }
        return ReturnType(_method);
    }

    void Body(IOperation op)
    {
        if (op is IBlockOperation) Stmt(op);
        else { Line("{"); _indent++; if (op != null) Stmt(op); _indent--; Line("}"); }
    }

    void If(IConditionalOperation c, bool isElseIf)
    {
        var cond = Expr(c.Condition, Comp.GetSpecialType(SpecialType.System_Boolean));
        Flush();
        Line($"if ({cond})");
        Body(c.WhenTrue);
        if (c.WhenFalse != null)
        {
            Line("else");
            Body(c.WhenFalse);
        }
    }

    string LoopLabels(ILoopOperation l)
    {
        _breakAs[l.ExitLabel] = "break;";
        _breakAs[l.ContinueLabel] = "continue;";
        return null;
    }

    void Branch(IBranchOperation br)
    {
        if (_breakAs.TryGetValue(br.Target, out var s)) { Line(s); return; }
        if (br.BranchKind == BranchKind.GoTo) { Line($"goto {Names.Id(br.Target.Name)};"); return; }
        Line(br.BranchKind == BranchKind.Break ? "break;" : br.BranchKind == BranchKind.Continue ? "continue;" : $"goto {Names.Id(br.Target.Name)};");
    }

    void ForEach(IForEachLoopOperation fe)
    {
        LoopLabels(fe);
        var coll = Expr(fe.Collection is IConversionOperation cv && cv.IsImplicit ? cv.Operand : fe.Collection);
        Flush();
        var collType = (fe.Collection is IConversionOperation cv2 && cv2.IsImplicit ? cv2.Operand : fe.Collection).Type;
        var elemType = ForEachElement(fe);
        if (fe.LoopControlVariable is IVariableDeclaratorOperation vd)
        {
            var sym = vd.Symbol;
            var ty = Names.Type(sym.Type);
            var src = Names.IsRef(collType) ? $"*({coll})" : $"({coll})";
            bool diff = elemType != null && !SymbolEqualityComparer.Default.Equals(sym.Type, elemType);
            string CastElem(string v)
            {
                if (!diff) return v;
                if (Names.IsRef(sym.Type) && Names.IsRef(elemType)) return $"::System::cast<{Names.Class(sym.Type)}>({v})";
                if (sym.Type.IsValueType && Names.IsRef(elemType)) return $"::System::unbox<{ty}>({v})";
                if (Names.IsRef(sym.Type) && elemType.IsValueType) return $"static_cast<{ty}>(::System::box({v}))";
                return $"static_cast<{ty}>({v})";
            }
            if (_cells.Contains(sym))
            {
                Line($"for ({Names.Type(elemType)} __e_{Names.Local(sym)} : ::System::iter({src}))");
                Line("{"); _indent++;
                Line($"auto {Names.Local(sym)} = ::System::gc_new<::System::Cell<{ty}>>({CastElem($"__e_{Names.Local(sym)}")});");
                Body(fe.Body);
                _indent--; Line("}");
            }
            else if (diff)
            {
                Line($"for (auto __e_{Names.Local(sym)} : ::System::iter({src}))");
                Line("{"); _indent++;
                Line($"{ty} {Names.Local(sym)} = {CastElem($"__e_{Names.Local(sym)}")};");
                Body(fe.Body);
                _indent--; Line("}");
            }
            else
            {
                Line($"for ({ty} {Names.Local(sym)} : ::System::iter({src}))");
                Body(fe.Body);
            }
        }
        else if (fe.LoopControlVariable is IDeclarationExpressionOperation de && de.Expression is ITupleOperation tup)
        {
            var t = Tmp();
            Line($"for (auto {t} : ::System::iter({(Names.IsRef(collType) ? "*" : "")}({coll})))");
            Line("{"); _indent++;
            Deconstruct(tup, t, de.Type);
            Body(fe.Body);
            _indent--; Line("}");
        }
        else Unsup(fe, "foreach variable " + fe.LoopControlVariable?.Kind);
    }

    void Deconstruct(ITupleOperation tup, string src, ITypeSymbol type)
    {
        var tt = type as INamedTypeSymbol;
        for (int i = 0; i < tup.Elements.Length; i++)
        {
            var e = tup.Elements[i];
            var item = $"{src}.Item{i + 1}";
            if (tt != null && !tt.IsTupleType)    // KeyValuePair etc.: Deconstruct
                item = i == 0 ? $"{src}.get_Key()" : $"{src}.get_Value()";
            if (e is ILocalReferenceOperation lr) Line($"{Names.Type(lr.Local.Type)} {Names.Local(lr.Local)} = {item};");
            else if (e is IDeclarationExpressionOperation d2 && d2.Expression is ILocalReferenceOperation lr2) Line($"{Names.Type(lr2.Local.Type)} {Names.Local(lr2.Local)} = {item};");
            else if (e is IDiscardOperation) { }
            else Unsup(e, "deconstruct element " + e.Kind);
        }
    }

    ITypeSymbol ForEachElement(IForEachLoopOperation fe)
    {
        if (fe.Syntax is Microsoft.CodeAnalysis.CSharp.Syntax.CommonForEachStatementSyntax syn)
        {
            var info = _model.GetForEachStatementInfo(syn);
            if (info.ElementType != null) return info.ElementType;
        }
        return fe.LoopControlVariable is IVariableDeclaratorOperation vd ? vd.Symbol.Type : null;
    }

    bool SimpleSwitch(ISwitchOperation sw)
    {
        var t = sw.Value.Type;
        bool integral = t.TypeKind == TypeKind.Enum || t.SpecialType is SpecialType.System_Int32 or SpecialType.System_Int16 or SpecialType.System_Byte
            or SpecialType.System_Char or SpecialType.System_UInt32 or SpecialType.System_Int64 or SpecialType.System_UInt16 or SpecialType.System_SByte;
        return integral && sw.Cases.All(c => c.Clauses.All(cl => cl is IDefaultCaseClauseOperation || (cl is ISingleValueCaseClauseOperation sv && sv.Value.ConstantValue.HasValue)));
    }

    void Switch(ISwitchOperation sw)
    {
        var v = Expr(sw.Value);
        Flush();
        if (SimpleSwitch(sw))
        {
            _breakAs[sw.ExitLabel] = "break;";
            Line($"switch ({v})");
            Line("{");
            foreach (var c in sw.Cases)
            {
                foreach (var cl in c.Clauses)
                    if (cl is IDefaultCaseClauseOperation) Line("default:");
                    else Line($"case {Expr(((ISingleValueCaseClauseOperation)cl).Value)}:");
                Line("{"); _indent++;
                foreach (var s in c.Body) Stmt(s);
                _indent--; Line("}");
            }
            Line("}");
            return;
        }
        // General switch: if-chain on a temp; break -> goto end.
        var end = "__sw_end" + (++_tmp);
        _breakAs[sw.ExitLabel] = $"goto {end};";
        var t = Tmp();
        Line("{"); _indent++;
        Line($"auto {t} = {v};");
        ISwitchCaseOperation def = null;
        var first = true;
        foreach (var c in sw.Cases)
        {
            if (c.Clauses.Any(cl => cl is IDefaultCaseClauseOperation) && c.Clauses.Length == 1) { def = c; continue; }
            var conds = new List<string>();
            foreach (var cl in c.Clauses)
            {
                if (cl is IDefaultCaseClauseOperation) { def = c; continue; }
                if (cl is ISingleValueCaseClauseOperation sv) conds.Add(Equal(t, sw.Value.Type, sv.Value));
                else if (cl is IPatternCaseClauseOperation pc)
                    conds.Add("(" + Pattern(pc.Pattern, t, sw.Value.Type) + (pc.Guard != null ? " && " + Expr(pc.Guard) : "") + ")");
                else Unsup(cl, "case clause " + cl.CaseKind);
            }
            Flush();
            Line($"{(first ? "" : "else ")}if ({string.Join(" || ", conds)})");
            first = false;
            Line("{"); _indent++;
            foreach (var s in c.Body) Stmt(s);
            _indent--; Line("}");
        }
        if (def != null)
        {
            if (!first) Line("else");
            Line("{"); _indent++;
            foreach (var s in def.Body) Stmt(s);
            _indent--; Line("}");
        }
        _indent--; Line("}");
        Line($"{end}:;");
    }

    string Equal(string left, ITypeSymbol lt, IOperation right)
    {
        if (lt.SpecialType == SpecialType.System_String) return $"::System::String::op_Equality({left}, {Expr(right)})";
        return $"({left} == {Expr(right, lt)})";
    }

    void Try(ITryOperation tr)
    {
        Line("{"); _indent++;
        if (tr.Finally != null)
        {
            // finally: a scope guard (runs on normal exit, return, break and exceptions)
            var sub = new Bodies(_model) { _method = _method, _indent = _indent + 1 };
            foreach (var c in _cells) sub._cells.Add(c);
            foreach (var s in tr.Finally.Operations) sub.Stmt(s);
            Line("::System::Finally __finally([&] {");
            _out.Append(sub._out);
            Line("});");
        }
        if (tr.Catches.Length > 0)
        {
            Line("try");
            Body(tr.Body);
            foreach (var c in tr.Catches)
            {
                var ex = c.ExceptionType;
                var local = c.ExceptionDeclarationOrExpression is IVariableDeclaratorOperation vd ? Names.Local(vd.Symbol) : "__ex";
                if (ex == null || ex.SpecialType == SpecialType.System_Object) Line("catch (...)");
                else Line($"catch ({Names.Type(ex)} {local})");
                Line("{"); _indent++;
                if (c.Filter != null) { Line($"if (!({Expr(c.Filter)})) throw;"); }
                Body(c.Handler);
                _indent--; Line("}");
            }
        }
        else Body(tr.Body);
        _indent--; Line("}");
    }

    HashSet<IMethodSymbol> LocalFunctions(IBlockOperation b)
    {
        // Always forward-declare local functions; only hoist definitions that are called before their declaration.
        var lfs = b.Operations.OfType<ILocalFunctionOperation>().ToList();
        var hoisted = new HashSet<IMethodSymbol>(SymbolEqualityComparer.Default);
        if (lfs.Count == 0) return hoisted;
        foreach (var lf in lfs)
            Line($"std::function<{Names.Type(lf.Symbol.ReturnType)}({string.Join(", ", lf.Symbol.Parameters.Select(Names.Param))})> {Names.Id(lf.Symbol.Name)};");
        var lfPos = new Dictionary<IMethodSymbol, int>(SymbolEqualityComparer.Default);
        for (int i = 0; i < b.Operations.Length; i++)
            if (b.Operations[i] is ILocalFunctionOperation lf) lfPos[lf.Symbol] = i;
        for (int i = 0; i < b.Operations.Length; i++)
        {
            foreach (var inv in b.Operations[i].DescendantsAndSelf().OfType<IInvocationOperation>())
                if (lfPos.TryGetValue(inv.TargetMethod, out int defIdx) && i < defIdx)
                    hoisted.Add(inv.TargetMethod);
            foreach (var mr in b.Operations[i].DescendantsAndSelf().OfType<IMethodReferenceOperation>())
                if (mr.Method is IMethodSymbol ms && lfPos.TryGetValue(ms, out int defIdx) && i < defIdx)
                    hoisted.Add(ms);
        }
        foreach (var lf in lfs) if (hoisted.Contains(lf.Symbol)) LocalFunction(lf);
        return hoisted;
    }

    static string LambdaParams(IEnumerable<IParameterSymbol> ps)
    {
        var seen = new HashSet<string>();
        return string.Join(", ", ps.Select((p, i) =>
        {
            var n = Names.Local(p);
            if (!seen.Add(n)) n = $"__d{i}";
            return Names.Param(p) + " " + n;
        }));
    }

    void LocalFunction(ILocalFunctionOperation lf)
    {
        var s = lf.Symbol;
        Line($"{Names.Id(s.Name)} = [&]({LambdaParams(s.Parameters)}) -> {Names.Type(s.ReturnType)}");
        var body = lf.Body ?? lf.IgnoredBody;
        LambdaBody(body, s.ReturnType, s.Parameters);
        _out.Length -= Environment.NewLine.Length;
        _out.AppendLine(";");
    }

    void LambdaBody(IBlockOperation body, ITypeSymbol ret, IEnumerable<IParameterSymbol> pars)
    {
        Line("{"); _indent++;
        foreach (var p in pars.Where(p => _cells.Contains(p)))
            Line($"auto __c_{Names.Local(p)} = ::System::gc_new<::System::Cell<{Names.Type(p.Type)}>>({Names.Local(p)});");
        var hoisted = LocalFunctions(body);
        foreach (var st in body.Operations) if (st is not ILocalFunctionOperation lf || !hoisted.Contains(lf.Symbol)) Stmt(st);
        _indent--; Line("}");
    }

    // An expression used as a statement: drop the value, prefer statement forms.
    string StmtExpr(IOperation op)
    {
        if (op is IConditionalAccessOperation ca)
        {
            var t = Tmp();
            var x = Expr(ca.Operation);
            _condAccess.Push(t);
            var w = StmtExpr(ca.WhenNotNull);
            _condAccess.Pop();
            var test = IsNullable(ca.Operation.Type) ? $"{t}.HasValue" : $"{t} != nullptr";
            return $"{{ auto {t} = {x}; if ({test}) {{ {w}; }} }}";
        }
        if (op is IIncrementOrDecrementOperation inc && inc.Target is not IPropertyReferenceOperation)
            return Expr(op);
        return Expr(op, null, true);
    }

    // ================================================================ expressions

    public string Expr(IOperation op, ITypeSymbol want = null, bool discard = false)
    {
        var s = ExprCore(op, discard);
        if (want != null && op.Type != null && !SymbolEqualityComparer.Default.Equals(op.Type, want) && op is not IConversionOperation)
            s = Convert(s, op.Type, want, op);
        return s;
    }

    string ExprCore(IOperation op, bool discard)
    {
        if (op == null) return "/*null op*/";
        // Constants (incl. consts and enum members) are emitted as literals.
        if (op.ConstantValue.HasValue && op.Type != null && op is not ILiteralOperation && op is not IConversionOperation && op.Kind != OperationKind.DefaultValue)
            return Constant(op.ConstantValue.Value, op.Type);
        switch (op)
        {
            case ILiteralOperation lit: return Constant(lit.ConstantValue.Value, lit.Type);
            case ILocalReferenceOperation l:
                if (op.Parent is IDeclarationExpressionOperation) Hoist(l.Local);
                return _cells.Contains(l.Local) ? $"{Names.Local(l.Local)}->v" : Names.Local(l.Local);
            case IParameterReferenceOperation p:
                return _cells.Contains(p.Parameter) ? $"__c_{Names.Local(p.Parameter)}->v" : Names.Local(p.Parameter);
            case IInstanceReferenceOperation ir:
                if (ir.ReferenceKind == InstanceReferenceKind.ContainingTypeInstance)
                    return ir.Type.IsValueType ? "(*this)" : "this";
                if (ir.ReferenceKind == InstanceReferenceKind.ImplicitReceiver) return _condAccess.Peek();
                return "this";
            case IFieldReferenceOperation f: return Field(f);
            case IPropertyReferenceOperation p: return PropertyGet(p);
            case IEventReferenceOperation ev: return Receiver(ev.Instance, ev.Event) + Names.Id(ev.Event.Name);
            case IInvocationOperation inv: return Invocation(inv);
            case IObjectCreationOperation oc: return ObjectCreation(oc);
            case IArrayCreationOperation ac: return ArrayCreation(ac);
            case IArrayElementReferenceOperation ae:
                return $"{Expr(ae.ArrayReference)}->at({string.Join(", ", ae.Indices.Select(i => Expr(i)))})";
            case IConversionOperation cv: return Conversion(cv);
            case IBinaryOperation bin: return Binary(bin);
            case IUnaryOperation un: return Unary(un);
            case ISimpleAssignmentOperation sa: return Assign(sa, discard);
            case ICompoundAssignmentOperation ca: return CompoundAssign(ca, discard);
            case IIncrementOrDecrementOperation inc: return IncDec(inc, discard);
            case IConditionalOperation c:
            {
                var t = c.Type;
                return $"({Expr(c.Condition)} ? {Expr(c.WhenTrue, t)} : {Expr(c.WhenFalse, t)})";
            }
            case ICoalesceOperation co:
            {
                var t = Tmp();
                var left = Expr(co.Value);
                var test = IsNullable(co.Value.Type) ? $"{t}.HasValue" : $"{t} != nullptr";
                var val = IsNullable(co.Value.Type) && !IsNullable(co.Type) ? $"{t}.Value" : t;
                return $"([&]() -> {Names.Type(co.Type)} {{ auto {t} = {left}; return {test} ? ({Names.Type(co.Type)}){val} : {Expr(co.WhenNull, co.Type)}; }}())";
            }
            case ICoalesceAssignmentOperation cas:
            {
                var target = Expr(cas.Target);
                return $"({target} != nullptr ? {target} : ({target} = {Expr(cas.Value, cas.Target.Type)}))";
            }
            case IConditionalAccessOperation ca:
            {
                var t = Tmp();
                var x = Expr(ca.Operation);
                _condAccess.Push(t);
                var w = Expr(ca.WhenNotNull);
                _condAccess.Pop();
                var test = IsNullable(ca.Operation.Type) ? $"{t}.HasValue" : $"{t} != nullptr";
                var rt = Names.Type(ca.Type);
                if (ca.Type.SpecialType == SpecialType.System_Void || discard)
                    return $"([&]() {{ auto {t} = {x}; if ({test}) {w}; }}())";
                var wv = IsNullable(ca.Type) && !IsNullable(ca.WhenNotNull.Type) ? $"{rt}({w})" : w;
                return $"([&]() -> {rt} {{ auto {t} = {x}; return {test} ? ({rt}){wv} : {Default(ca.Type)}; }}())";
            }
            case IConditionalAccessInstanceOperation:
            {
                var t = _condAccess.Peek();
                var ca = (IConditionalAccessOperation)FindParent<IConditionalAccessOperation>(op);
                return IsNullable(ca.Operation.Type) ? $"{t}.Value" : t;
            }
            case IIsTypeOperation it: return IsType(Expr(it.ValueOperand), it.ValueOperand.Type, it.TypeOperand, it.IsNegated);
            case IIsPatternOperation ip:
            {
                var v = Expr(ip.Value);
                if (!IsSimple(ip.Value)) { var t = Tmp(); _hoist.Add($"{Names.Type(ip.Value.Type)} {t}{{}};"); v = $"({t} = {v})"; return "(" + Pattern(ip.Pattern, v, ip.Value.Type, t) + ")"; }
                return "(" + Pattern(ip.Pattern, v, ip.Value.Type) + ")";
            }
            case ISwitchExpressionOperation se: return SwitchExpr(se);
            case ITypeOfOperation to: return $"::System::TypeOf<{Names.Class(to.TypeOperand)}>()";
            case IDefaultValueOperation dv: return Default(dv.Type);
            case ITupleOperation tu:
                if (op.Parent is IDeconstructionAssignmentOperation) return null;
                return $"{Names.Type(tu.Type ?? tu.NaturalType)}({string.Join(", ", tu.Elements.Select(e => Expr(e)))})";
            case IDeconstructionAssignmentOperation da: return DeconstructAssign(da);
            case IDeclarationExpressionOperation de: return Expr(de.Expression);
            case IDiscardOperation di:
            {
                var t = Tmp();
                _hoist.Add($"{Names.Type(di.Type)} {t}{{}};");
                return t;
            }
            case IDelegateCreationOperation dc: return DelegateCreation(dc);
            case IAnonymousFunctionOperation af: return Lambda(af, null);
            case IMethodReferenceOperation mr: return MethodGroup(mr, (INamedTypeSymbol)op.Parent?.Type);
            case IInterpolatedStringOperation isx: return Interpolated(isx);
            case IThrowOperation th: return $"::System::throw_expr({Expr(th.Exception)})";
            case IEventAssignmentOperation ea:
            {
                var target = Receiver(((IEventReferenceOperation)ea.EventReference).Instance, ((IEventReferenceOperation)ea.EventReference).Event) + Names.Id(((IEventReferenceOperation)ea.EventReference).Event.Name);
                var h = Expr(ea.HandlerValue, ea.EventReference.Type);
                return $"({target} = ::System::Delegate_{(ea.Adds ? "Combine" : "Remove")}({target}, {h}))";
            }
            case INameOfOperation no: return Constant(no.ConstantValue.Value, no.Type);
            case ISizeOfOperation so: return $"(int32_t)sizeof({Names.Type(so.TypeOperand)})";
            case IParenthesizedOperation pa: return Expr(pa.Operand);
            case IArrayInitializerOperation:
                Unsup(op, "bare array initializer"); return "/*arrinit*/";
            case IObjectOrCollectionInitializerOperation:
                Unsup(op, "bare initializer"); return "/*init*/";
            case ITypeParameterObjectCreationOperation tpc: return $"::System::gc_new<{Names.Class(tpc.Type)}>()";
            case ICollectionExpressionOperation ce: return CollectionExpr(ce);
            case IImplicitIndexerReferenceOperation iir when iir.Argument is IRangeOperation rg && iir.Instance.Type?.SpecialType == SpecialType.System_String:
            {
                // s[a..] / s[a..b] on strings (no ^ indices in the game code)
                var inst = Expr(iir.Instance);
                var from = rg.LeftOperand != null ? Expr(rg.LeftOperand) : "0";
                return rg.RightOperand == null ? $"{inst}->Substring({from})" : $"([&](){{ auto __f = {from}; return {inst}->Substring(__f, ({Expr(rg.RightOperand)}) - __f); }}())";
            }
            case IRangeOperation:
            case IImplicitIndexerReferenceOperation:
            default:
                Unsup(op, "expression " + op.Kind);
                return $"/* UNSUPPORTED {op.Kind} */ ::System::unsupported_v<{(op.Type != null ? Names.Type(op.Type) : "int")}>()";
        }
    }

    static T FindParent<T>(IOperation op) where T : class, IOperation
    {
        for (var p = op.Parent; p != null; p = p.Parent) if (p is T t) return t;
        return null;
    }

    static bool IsSimple(IOperation op) => op is ILocalReferenceOperation or IParameterReferenceOperation or IInstanceReferenceOperation
        || (op is IFieldReferenceOperation f && (f.Instance == null || IsSimple(f.Instance)));

    void Hoist(ILocalSymbol l)
    {
        var decl = _cells.Contains(l)
            ? $"auto {Names.Local(l)} = ::System::gc_new<::System::Cell<{Names.Type(l.Type)}>>();"
            : $"{Names.Type(l.Type)} {Names.Local(l)}{{}};";
        if (!_hoist.Contains(decl)) _hoist.Add(decl);
    }

    public static bool IsNullable(ITypeSymbol t) => t is INamedTypeSymbol n && n.OriginalDefinition.SpecialType == SpecialType.System_Nullable_T;

    public static bool NeedsTrace(ITypeSymbol t)
    {
        if (Names.IsRef(t) || t is ITypeParameterSymbol) return true;
        if (t is INamedTypeSymbol n && n.TypeKind == TypeKind.Struct)
        {
            if (n.IsTupleType) return n.TupleElements.Any(e => NeedsTrace(e.Type));
            if (n.TypeArguments.Any(NeedsTrace)) return true;
            if (Names.IsGameSymbol(n)) return n.GetMembers().OfType<IFieldSymbol>().Any(f => !f.IsStatic && NeedsTrace(f.Type));
        }
        return false;
    }

    // ---------------------------------------------------------------- literals
    public static string Literal(object v, ITypeSymbol t) => Constant(v, t);

    public static string Constant(object v, ITypeSymbol t)
    {
        if (t != null && t.TypeKind == TypeKind.Enum)
        {
            var en = (INamedTypeSymbol)t;
            var member = en.GetMembers().OfType<IFieldSymbol>().FirstOrDefault(f => f.HasConstantValue && Equals(f.ConstantValue, v));
            if (member != null && Names.IsGameSymbol(en)) return $"{Names.Qualified(en)}::{Names.Id(member.Name)}";
            return $"static_cast<{Names.Type(t)}>({Num(v)})";
        }
        if (v == null) return t != null && Names.IsRef(t) ? $"static_cast<{Names.Type(t)}>(nullptr)" : t != null && IsNullable(t) ? $"{Names.Type(t)}()" : "nullptr";
        switch (v)
        {
            case bool b: return b ? "true" : "false";
            case string s: return Str(s);
            case char c: return $"(char16_t){(int)c}";
            case float f:
                if (float.IsNaN(f)) return "::System::Single::NaN";
                if (float.IsPositiveInfinity(f)) return "::System::Single::PositiveInfinity";
                if (float.IsNegativeInfinity(f)) return "::System::Single::NegativeInfinity";
                { var s = f.ToString("R", CultureInfo.InvariantCulture); if (!s.Contains('.') && !s.Contains('E')) s += ".0"; return s + "f"; }
            case double d:
                if (double.IsNaN(d)) return "::System::Double::NaN";
                if (double.IsPositiveInfinity(d)) return "::System::Double::PositiveInfinity";
                if (double.IsNegativeInfinity(d)) return "::System::Double::NegativeInfinity";
                { var s = d.ToString("R", CultureInfo.InvariantCulture); if (!s.Contains('.') && !s.Contains('E')) s += ".0"; return s; }
        }
        var num = Num(v);
        var cast = t != null ? Names.Type(t) : null;
        if (t != null && t.SpecialType is SpecialType.System_Single or SpecialType.System_Double)
            return $"(({cast}){num})";
        return cast != null && cast != "int32_t" ? $"(({cast}){num})" : num;
    }

    static string Num(object v) => v switch
    {
        int i => i == int.MinValue ? "(-2147483647-1)" : i.ToString(CultureInfo.InvariantCulture),
        uint u => u + "u",
        long l => l == long.MinValue ? "(-9223372036854775807LL-1)" : l + "LL",
        ulong ul => ul + "ULL",
        short s => s.ToString(), ushort us => us.ToString(), byte b => b.ToString(), sbyte sb => sb.ToString(),
        char c => ((int)c).ToString(),
        float f => Constant(f, null),
        double d => Constant(d, null),
        _ => System.Convert.ToString(v, CultureInfo.InvariantCulture),
    };

    public static string Str(string s)
    {
        if (!_strIndex.TryGetValue(s, out var i))
        {
            i = Strings.Count;
            Strings.Add(s);
            _strIndex[s] = i;
        }
        return $"__S({i})";
    }

    string Default(ITypeSymbol t) =>
        Names.IsRef(t) ? $"static_cast<{Names.Type(t)}>(nullptr)" : t is ITypeParameterSymbol ? $"{Names.Type(t)}{{}}" : $"{Names.Type(t)}{{}}";

    // ---------------------------------------------------------------- members
    string Receiver(IOperation inst, ISymbol member)
    {
        if (member.IsStatic || inst == null)
            return Names.Class(member.ContainingType) + "::";
        if (inst is IInstanceReferenceOperation ir)
        {
            if (ir.ReferenceKind == InstanceReferenceKind.ImplicitReceiver) return _condAccess.Peek() + (inst.Type.IsValueType ? "." : "->");
            if (ir.Syntax is BaseExpressionSyntax) return $"this->{Names.Class(member.ContainingType)}::";
            return "this->";
        }
        var x = Expr(inst);
        if (inst.Type is ITypeParameterSymbol tp && !tp.HasReferenceTypeConstraint) return $"::System::deref({x}).";
        return inst.Type != null && inst.Type.IsValueType && inst.Type.TypeKind != TypeKind.TypeParameter ? $"({x})." : $"{x}->";
    }

    string Field(IFieldReferenceOperation f)
    {
        var fs = f.Field;
        if (fs.ContainingType != null && fs.ContainingType.IsTupleType)
        {
            var idx = fs.CorrespondingTupleField?.Name ?? fs.Name;
            if (!idx.StartsWith("Item")) idx = "Item" + (fs.ContainingType.TupleElements.IndexOf(fs.CorrespondingTupleField ?? fs) + 1);
            return $"({Expr(f.Instance)}).{idx}";
        }
        if (!Names.IsGameSymbol(fs) && fs.IsStatic) return $"{Names.Class(fs.ContainingType)}::{Names.Id(fs.Name)}";
        return Receiver(f.Instance, fs) + Names.Field(fs);
    }

    string PropertyGet(IPropertyReferenceOperation p)
    {
        var prop = p.Property;
        if (p.Instance?.Type?.SpecialType == SpecialType.System_String && prop.IsIndexer)
            return $"{Expr(p.Instance)}->get_Chars({Expr(p.Arguments[0].Value)})";
        if (IsNullable(prop.ContainingType) && p.Instance != null)
            return $"({Expr(p.Instance)}).{(prop.Name == "Value" ? "get_Value()" : "HasValue")}";
        var prim = PrimitiveReceiver(p.Instance, prop);
        var recv = prim ?? Receiver(p.Instance, prop);
        var args = p.Arguments.Length > 0 ? string.Join(", ", p.Arguments.OrderBy(a => a.Parameter?.Ordinal ?? 0).Select(a => Expr(a.Value, a.Parameter?.Type))) : "";
        if (prim != null)
            return $"{recv}get_{Names.Prop(prop)}({ExprPrimSelf(p.Instance)}{(args.Length > 0 ? ", " + args : "")})";
        return $"{recv}get_{Names.Prop(prop)}({args})";
    }

    // Members of primitive types (int, float, char, bool...) live in ::System::Prim<T>.
    string PrimitiveReceiver(IOperation inst, ISymbol member)
    {
        var t = member.ContainingType;
        if (t == null) return null;
        bool prim = t.SpecialType is SpecialType.System_Int32 or SpecialType.System_Single or SpecialType.System_Double or SpecialType.System_Boolean
            or SpecialType.System_Char or SpecialType.System_Int64 or SpecialType.System_Byte or SpecialType.System_Int16 or SpecialType.System_UInt32
            or SpecialType.System_UInt16 or SpecialType.System_UInt64 or SpecialType.System_SByte;
        if (!prim) return null;
        return $"::System::Prim<{Names.Type(t)}>::";
    }
    string ExprPrimSelf(IOperation inst) => inst == null ? "" : Expr(inst);

    static bool HasMutatingOp(IOperation op) =>
        op != null && op.DescendantsAndSelf().Any(d => d is IIncrementOrDecrementOperation or IAssignmentOperation or ICompoundAssignmentOperation);

    string WrapArgsLtr(IEnumerable<IArgumentOperation> rawArgs, Func<string, string> buildCall, bool returnsVoid = false)
    {
        var list = rawArgs.OrderBy(a => a.Parameter?.Ordinal ?? 0).ToList();
        if (list.Count < 2 || !list.Any(a => HasMutatingOp(a.Value)))
            return buildCall(string.Join(", ", list.Select(Arg)));
        var temps = new List<string>();
        var bindings = new StringBuilder();
        foreach (var a in list)
        {
            var t = Tmp();
            var isRef = a.Parameter != null && a.Parameter.RefKind != RefKind.None;
            bindings.Append($"auto{(isRef ? "&" : "")} {t} = {Arg(a)}; ");
            temps.Add(t);
        }
        var call = buildCall(string.Join(", ", temps));
        return returnsVoid
            ? $"([&]() {{ {bindings}{call}; }}())"
            : $"([&]() {{ {bindings}return {call}; }}())";
    }

    string Args(IEnumerable<IArgumentOperation> args, IMethodSymbol target)
    {
        var list = args.OrderBy(a => a.Parameter?.Ordinal ?? 0).ToList();
        return string.Join(", ", list.Select(a => Arg(a)));
    }

    string Arg(IArgumentOperation a)
    {
        var p = a.Parameter;
        if (a.ArgumentKind == ArgumentKind.DefaultValue)
            return p != null && p.HasExplicitDefaultValue ? Constant(p.ExplicitDefaultValue, p.Type) : Expr(a.Value, p?.Type);
        if (p != null && p.RefKind != RefKind.None) return Expr(a.Value);
        return Expr(a.Value, p?.Type);
    }

    string Invocation(IInvocationOperation inv)
    {
        var m = inv.TargetMethod;
        var tArgs = m.IsGenericMethod && m.TypeArguments.Length > 0 ? "<" + string.Join(", ", m.TypeArguments.Select(Names.Type)) + ">" : "";
        bool ltr = inv.Arguments.Length >= 2 && inv.Arguments.Any(a => HasMutatingOp(a.Value));
        string instPrefix = "";
        string instExpr = null;
        if (ltr && inv.Instance != null && !m.IsStatic && inv.Instance is not IInstanceReferenceOperation)
        {
            var it = Tmp();
            instPrefix = $"auto {it} = {Expr(inv.Instance)}; ";
            instExpr = it;
        }
        string BuildInv(string args)
        {
            // Delegate invoke
            if (m.MethodKind == MethodKind.DelegateInvoke)
                return $"{instExpr ?? Expr(inv.Instance)}->Invoke({args})";
            // Extension methods: static call with the receiver first.
            if (m.IsExtensionMethod || (m.ReducedFrom != null))
            {
                var def = m.ReducedFrom ?? m;
                var cls = Names.Class(def.ContainingType);
                var name = Names.IsGameSymbol(def) ? Names.Method(def) : Names.Id(def.Name);
                var recvArgs = new List<string>();
                if (inv.Instance != null) recvArgs.Add(instExpr ?? Expr(inv.Instance));
                if (args.Length > 0) recvArgs.Add(args);
                return $"{cls}::{name}{tArgs}({string.Join(", ", recvArgs)})";
            }
            if (m.MethodKind == MethodKind.LocalFunction) return $"{Names.Id(m.Name)}({args})";
            var mname = Names.IsGameSymbol(m) ? Names.Method(m) : Names.Id(m.Name);
            // Object members on value types / primitives / enums.
            if (inv.Instance != null && inv.Instance.Type != null && (inv.Instance.Type.IsValueType || inv.Instance.Type is ITypeParameterSymbol)
                && m.ContainingType.SpecialType is SpecialType.System_Object or SpecialType.System_ValueType or SpecialType.System_Enum)
                return $"::System::Obj_{m.Name}({instExpr ?? Expr(inv.Instance)}{(args.Length > 0 ? ", " + args : "")})";
            var prim = PrimitiveReceiver(inv.Instance, m);
            if (prim != null)
                return inv.Instance != null && !m.IsStatic
                    ? $"{prim}{mname}{tArgs}({instExpr ?? Expr(inv.Instance)}{(args.Length > 0 ? ", " + args : "")})"
                    : $"{prim}{mname}{tArgs}({args})";
            if (IsNullable(m.ContainingType) && inv.Instance != null)
                return $"({instExpr ?? Expr(inv.Instance)}).{mname}({args})";
            // Non-virtual base call
            if (inv.Instance is IInstanceReferenceOperation ir && ir.Syntax is BaseExpressionSyntax)
                return $"this->{Names.Class(m.ContainingType)}::{mname}{tArgs}({args})";
            var recv = instExpr != null
                ? $"{instExpr}{(inv.Instance.Type.IsValueType ? "." : "->")}"
                : Receiver(inv.Instance, m);
            return $"{recv}{mname}{tArgs}({args})";
        }
        if (!ltr) return BuildInv(Args(inv.Arguments, m));
        var list = inv.Arguments.OrderBy(a => a.Parameter?.Ordinal ?? 0).ToList();
        var temps = new List<string>();
        var bindings = new StringBuilder(instPrefix);
        foreach (var a in list)
        {
            var t = Tmp();
            var isRef = a.Parameter != null && a.Parameter.RefKind != RefKind.None;
            bindings.Append($"auto{(isRef ? "&" : "")} {t} = {Arg(a)}; ");
            temps.Add(t);
        }
        var call = BuildInv(string.Join(", ", temps));
        return m.ReturnsVoid
            ? $"([&]() {{ {bindings}{call}; }}())"
            : $"([&]() {{ {bindings}return {call}; }}())";
    }

    string ObjectCreation(IObjectCreationOperation oc)
    {
        var t = oc.Type;
        var ctor = oc.Constructor;
        string BuildCreate(string args)
        {
            if (Names.IsDelegate(t))
                return Expr(oc.Arguments[0].Value, t);
            if (t.IsValueType)
            {
                if (IsNullable(t)) return args.Length == 0 ? $"{Names.Type(t)}()" : $"{Names.Type(t)}({args})";
                return args.Length == 0 ? $"{Names.Type(t)}{{}}" : $"{Names.Type(t)}({args})";
            }
            if (Names.IsGameSymbol(t) && ctor != null)
                return $"(::System::gc_alloc<{Names.Class(t)}>())->{Names.Method(ctor)}({args})";
            return $"::System::gc_new<{Names.Class(t)}>({args})";
        }
        string create = ctor != null ? WrapArgsLtr(oc.Arguments, BuildCreate) : BuildCreate("");
        if (oc.Initializer == null || oc.Initializer.Initializers.Length == 0) return create;
        // Object / collection initializer: build in a temp.
        var tmp = Tmp();
        var sb = new StringBuilder();
        sb.Append($"([&]() -> {Names.Type(t)} {{ auto {tmp} = {create}; ");
        _condAccess.Push(tmp);
        foreach (var i in oc.Initializer.Initializers)
            sb.Append(InitStmt(i, tmp, t)).Append("; ");
        _condAccess.Pop();
        sb.Append($"return {tmp}; }}())");
        return sb.ToString();
    }

    string InitStmt(IOperation i, string tmp, ITypeSymbol t)
    {
        var arrow = t.IsValueType ? "." : "->";
        switch (i)
        {
            case ISimpleAssignmentOperation sa when sa.Value is IObjectOrCollectionInitializerOperation nested:
            {
                // Member = { ... } : initialize the existing member's contents.
                var member = sa.Target switch
                {
                    IPropertyReferenceOperation pr => $"{tmp}{arrow}get_{Names.Prop(pr.Property)}()",
                    IFieldReferenceOperation fr => $"{tmp}{arrow}{Names.Field(fr.Field)}",
                    _ => "/*?*/"
                };
                var t2 = Tmp();
                var parts = new List<string> { $"auto {t2} = {member}" };
                _condAccess.Push(t2);
                parts.AddRange(nested.Initializers.Select(n => InitStmt(n, t2, sa.Target.Type)));
                _condAccess.Pop();
                return string.Join("; ", parts);
            }
            case IMemberInitializerOperation mi:
            {
                var member = mi.InitializedMember switch
                {
                    IPropertyReferenceOperation pr => $"{tmp}{arrow}get_{Names.Prop(pr.Property)}()",
                    IFieldReferenceOperation fr => $"{tmp}{arrow}{Names.Field(fr.Field)}",
                    _ => "/*?*/"
                };
                var t2 = Tmp();
                var parts = new List<string> { $"auto {t2} = {member}" };
                _condAccess.Push(t2);
                parts.AddRange(mi.Initializer.Initializers.Select(n => InitStmt(n, t2, mi.InitializedMember.Type)));
                _condAccess.Pop();
                return string.Join("; ", parts);
            }
            case ISimpleAssignmentOperation sa:
                return Assign(sa, true);
            case IInvocationOperation inv:   // collection Add
                return Invocation(inv);
            case IDynamicInvocationOperation:
            default:
                Unsup(i, "initializer " + i.Kind);
                return "/*?init*/";
        }
    }

    string ArrayCreation(IArrayCreationOperation ac)
    {
        var at = (IArrayTypeSymbol)ac.Type;
        var et = Names.Type(at.ElementType);
        if (at.Rank == 1)
        {
            if (ac.Initializer != null)
                return $"::System::Array<{et}>::Of({{{string.Join(", ", ac.Initializer.ElementValues.Select(e => Expr(e, at.ElementType)))}}})";
            return $"::System::Array<{et}>::New({Expr(ac.DimensionSizes[0])})";
        }
        if (ac.Initializer != null)
        {
            var rows = ac.Initializer.ElementValues.Select(r => "{" + string.Join(", ", ((IArrayInitializerOperation)r).ElementValues.Select(e => Expr(e, at.ElementType))) + "}");
            return $"::System::Array{at.Rank}<{et}>::Of({{{string.Join(", ", rows)}}})";
        }
        return $"::System::Array{at.Rank}<{et}>::New({string.Join(", ", ac.DimensionSizes.Select(d => Expr(d)))})";
    }

    string CollectionExpr(ICollectionExpressionOperation ce)
    {
        var t = ce.Type;
        if (t is IArrayTypeSymbol at)
            return $"::System::Array<{Names.Type(at.ElementType)}>::Of({{{string.Join(", ", ce.Elements.Select(e => Expr(e, at.ElementType)))}}})";
        var elem = (t as INamedTypeSymbol)?.TypeArguments.FirstOrDefault();
        var cls = t is INamedTypeSymbol nt && nt.TypeKind == TypeKind.Interface
            ? $"::System::Collections::Generic::List<{Names.Type(elem)}>"
            : Names.Class(t);
        return $"::System::gc_new<{cls}>(std::initializer_list<{Names.Type(elem)}>{{{string.Join(", ", ce.Elements.Select(e => Expr(e, elem)))}}})";
    }

    // ---------------------------------------------------------------- conversions
    string Conversion(IConversionOperation cv)
    {
        var from = cv.Operand.Type;
        var to = cv.Type;
        if (cv.Operand is IAnonymousFunctionOperation af) return Lambda(af, (INamedTypeSymbol)to);
        if (cv.Operand is IMethodReferenceOperation mr) return MethodGroup(mr, (INamedTypeSymbol)to);
        if (cv.Operand.ConstantValue.HasValue && cv.ConstantValue.HasValue && to.TypeKind != TypeKind.Enum)
        {
            if (cv.ConstantValue.Value == null) return Default(to);
            return Constant(cv.ConstantValue.Value, to);
        }
        var x = Expr(cv.Operand);
        if (from == null) return Names.IsRef(to) ? $"static_cast<{Names.Type(to)}>({x})" : x;
        var conv = cv.GetConversion();
        if (conv.IsUserDefined && cv.OperatorMethod != null && Names.IsGameSymbol(cv.OperatorMethod))
            return $"{Names.Class(cv.OperatorMethod.ContainingType)}::{Names.Method(cv.OperatorMethod)}({x})";
        return Convert(x, from, to, cv);
    }

    string Convert(string x, ITypeSymbol from, ITypeSymbol to, IOperation op)
    {
        if (SymbolEqualityComparer.Default.Equals(from, to)) return x;
        if (to.SpecialType == SpecialType.System_Void) return x;
        bool fromRef = Names.IsRef(from), toRef = Names.IsRef(to);
        if (from.IsValueType && toRef && from.TypeKind != TypeKind.TypeParameter)
            return $"::System::box<{Names.Type(from)}>({x})";                 // boxing
        if (fromRef && to.IsValueType && to.TypeKind != TypeKind.TypeParameter)
        {
            if (IsNullable(to)) return $"::System::unbox_nullable<{Names.Type(((INamedTypeSymbol)to).TypeArguments[0])}>({x})";
            return $"::System::unbox<{Names.Type(to)}>({x})";                // unboxing
        }
        if (fromRef && toRef)
        {
            bool isTry = op is IConversionOperation tryCv && tryCv.IsTryCast;
            if (from.TypeKind == TypeKind.Array && to.TypeKind == TypeKind.Array) return $"reinterpret_cast<{Names.Type(to)}>({x})";
            var c = Comp.ClassifyConversion(from, to);
            if (c.IsImplicit) return $"static_cast<{Names.Type(to)}>({x})";
            if (isTry) return $"dynamic_cast<{Names.Type(to)}>({x})";
            return $"::System::cast<{Names.Class(to)}>({x})";
        }
        if (IsNullable(to))
        {
            if (IsNullable(from)) return $"{Names.Type(to)}({x})";
            return $"{Names.Type(to)}(({Names.Type(((INamedTypeSymbol)to).TypeArguments[0])})({x}))";
        }
        if (IsNullable(from)) return $"(({Names.Type(to)})({x}).get_Value())";
        if (to.IsTupleType && from.IsTupleType) return $"{Names.Type(to)}({x})";
        if (from.TypeKind == TypeKind.TypeParameter || to.TypeKind == TypeKind.TypeParameter) return $"::System::conv<{Names.Type(to)}>({x})";
        // numeric / enum / char
        if (IsNumeric(from) && IsNumeric(to)) return $"static_cast<{Names.Type(to)}>({x})";
        if (from.IsValueType && to.IsValueType && (from.TypeKind == TypeKind.Enum || to.TypeKind == TypeKind.Enum || IsNumeric(from) && IsNumeric(to)))
            return $"static_cast<{Names.Type(to)}>({x})";
        if (from.IsValueType && to.IsValueType) return $"{Names.Type(to)}({x})";   // user / external implicit conversions
        return x;
    }

    static bool IsNumeric(ITypeSymbol t) => t.SpecialType is >= SpecialType.System_Char and <= SpecialType.System_Double || t.TypeKind == TypeKind.Enum;

    // ---------------------------------------------------------------- operators
    string Binary(IBinaryOperation b)
    {
        var lt = b.LeftOperand.Type; var rt = b.RightOperand.Type;
        bool str = b.OperatorKind == BinaryOperatorKind.Add && (lt?.SpecialType == SpecialType.System_String || rt?.SpecialType == SpecialType.System_String);
        if (str) return $"::System::String::Concat({ToStr(b.LeftOperand)}, {ToStr(b.RightOperand)})";
        if ((b.OperatorKind is BinaryOperatorKind.Equals or BinaryOperatorKind.NotEquals) && lt?.SpecialType == SpecialType.System_String && rt?.SpecialType == SpecialType.System_String)
            return $"{(b.OperatorKind == BinaryOperatorKind.NotEquals ? "!" : "")}::System::String::op_Equality({Expr(b.LeftOperand)}, {Expr(b.RightOperand)})";
        if (b.IsLifted || (b.OperatorKind is BinaryOperatorKind.Equals or BinaryOperatorKind.NotEquals && (IsNullable(lt) || IsNullable(rt))))
        {
            var neg = b.OperatorKind == BinaryOperatorKind.NotEquals ? "!" : "";
            if (b.OperatorKind is BinaryOperatorKind.Equals or BinaryOperatorKind.NotEquals)
                return $"{neg}::System::nullable_eq({Expr(b.LeftOperand)}, {Expr(b.RightOperand)})";
        }
        var opm = b.OperatorMethod;
        bool ltrBin = b.OperatorKind is not (BinaryOperatorKind.ConditionalAnd or BinaryOperatorKind.ConditionalOr)
            && (HasMutatingOp(b.LeftOperand) || HasMutatingOp(b.RightOperand));
        string BuildBin(string l, string r)
        {
            if (opm != null && Names.IsGameSymbol(opm))
                return $"{Names.Class(opm.ContainingType)}::{Names.Method(opm)}({l}, {r})";
            // C#: float % float is allowed.
            bool fl = lt != null && (lt.SpecialType is SpecialType.System_Single or SpecialType.System_Double || rt?.SpecialType is SpecialType.System_Single or SpecialType.System_Double);
            if (b.OperatorKind == BinaryOperatorKind.Remainder && fl) return $"::System::fmod_({l}, {r})";
            // Reference equality between unrelated pointer types (class vs interface): compare as Object*.
            if ((b.OperatorKind is BinaryOperatorKind.Equals or BinaryOperatorKind.NotEquals) && lt != null && rt != null && Names.IsRef(lt) && Names.IsRef(rt)
                && !SymbolEqualityComparer.Default.Equals(lt, rt) && b.LeftOperand.ConstantValue is not { HasValue: true } && b.RightOperand.ConstantValue is not { HasValue: true })
                return $"(static_cast<::System::Object*>({l}) {(b.OperatorKind == BinaryOperatorKind.Equals ? "==" : "!=")} static_cast<::System::Object*>({r}))";
            var op = b.OperatorKind switch
            {
                BinaryOperatorKind.Add => "+", BinaryOperatorKind.Subtract => "-", BinaryOperatorKind.Multiply => "*",
                BinaryOperatorKind.Divide => "/", BinaryOperatorKind.Remainder => "%", BinaryOperatorKind.LeftShift => "<<",
                BinaryOperatorKind.RightShift => ">>", BinaryOperatorKind.And => "&", BinaryOperatorKind.Or => "|",
                BinaryOperatorKind.ExclusiveOr => "^", BinaryOperatorKind.ConditionalAnd => "&&", BinaryOperatorKind.ConditionalOr => "||",
                BinaryOperatorKind.Equals => "==", BinaryOperatorKind.NotEquals => "!=", BinaryOperatorKind.LessThan => "<",
                BinaryOperatorKind.LessThanOrEqual => "<=", BinaryOperatorKind.GreaterThan => ">", BinaryOperatorKind.GreaterThanOrEqual => ">=",
                BinaryOperatorKind.UnsignedRightShift => ">>",
                _ => "/*?op*/"
            };
            // Integer arithmetic on small types promotes to int in both languages; bool & | ^ stay bool.
            if (b.Type?.SpecialType == SpecialType.System_Boolean && op is "&" or "|" or "^") return $"(bool)({l} {op} {r})";
            if (b.OperatorKind == BinaryOperatorKind.UnsignedRightShift) return $"(({Names.Type(b.Type)})((uint32_t)({l}) >> ({r})))";
            return $"({l} {op} {r})";
        }
        var lx = Expr(b.LeftOperand); var rx = Expr(b.RightOperand);
        if (!ltrBin) return BuildBin(lx, rx);
        var tl = Tmp(); var tr = Tmp();
        return $"([&]() {{ auto {tl} = {lx}; auto {tr} = {rx}; return {BuildBin(tl, tr)}; }}())";
    }

    string ToStr(IOperation op)
    {
        var o = op is IConversionOperation c && c.IsImplicit ? c.Operand : op;
        if (o.Type?.SpecialType == SpecialType.System_String) return Expr(o);
        if (o.ConstantValue.HasValue && o.ConstantValue.Value is string s) return Str(s);
        return $"::System::ToStr({Expr(o)})";
    }

    string Unary(IUnaryOperation u)
    {
        var x = Expr(u.Operand);
        if (u.OperatorMethod != null && Names.IsGameSymbol(u.OperatorMethod)) return $"{Names.Class(u.OperatorMethod.ContainingType)}::{Names.Method(u.OperatorMethod)}({x})";
        return u.OperatorKind switch
        {
            UnaryOperatorKind.Minus => $"(-{x})",
            UnaryOperatorKind.Plus => $"(+{x})",
            UnaryOperatorKind.Not => $"(!{x})",
            UnaryOperatorKind.BitwiseNegation => $"(~{x})",
            _ => $"/*?unary*/({x})"
        };
    }

    string Assign(ISimpleAssignmentOperation sa, bool discard)
    {
        var v = Expr(sa.Value, sa.Target.Type);
        if (sa.Target is IPropertyReferenceOperation p)
        {
            var set = PropertySet(p, discard ? v : "__v");
            if (discard) return set;
            return $"([&]() {{ auto __v = {v}; {set}; return __v; }}())";
        }
        if (sa.IsRef) return $"/*ref assign*/ {Expr(sa.Target)} = {v}";
        return $"({Expr(sa.Target)} = {v})";
    }

    string PropertySet(IPropertyReferenceOperation p, string value)
    {
        var prop = p.Property;
        var recv = Receiver(p.Instance, prop);
        var args = p.Arguments.Length > 0 ? string.Join(", ", p.Arguments.OrderBy(a => a.Parameter?.Ordinal ?? 0).Select(a => Expr(a.Value, a.Parameter?.Type))) + ", " : "";
        return $"{recv}set_{Names.Prop(prop)}({args}{value})";
    }

    string CompoundAssign(ICompoundAssignmentOperation ca, bool discard)
    {
        var target = ca.Target;
        var tt = target.Type;
        string Op() => ca.OperatorKind switch
        {
            BinaryOperatorKind.Add => "+", BinaryOperatorKind.Subtract => "-", BinaryOperatorKind.Multiply => "*",
            BinaryOperatorKind.Divide => "/", BinaryOperatorKind.Remainder => "%", BinaryOperatorKind.And => "&",
            BinaryOperatorKind.Or => "|", BinaryOperatorKind.ExclusiveOr => "^", BinaryOperatorKind.LeftShift => "<<",
            BinaryOperatorKind.RightShift => ">>", _ => "?"
        };
        string Combine(string cur)
        {
            if (Names.IsDelegate(tt))
                return $"::System::Delegate_{(ca.OperatorKind == BinaryOperatorKind.Add ? "Combine" : "Remove")}({cur}, {Expr(ca.Value, tt)})";
            if (tt.SpecialType == SpecialType.System_String) return $"::System::String::Concat({cur}, {ToStr(ca.Value)})";
            if (ca.OperatorMethod != null && Names.IsGameSymbol(ca.OperatorMethod))
                return $"{Names.Class(ca.OperatorMethod.ContainingType)}::{Names.Method(ca.OperatorMethod)}({cur}, {Expr(ca.Value)})";
            bool fl = tt.SpecialType is SpecialType.System_Single or SpecialType.System_Double || ca.Value.Type?.SpecialType is SpecialType.System_Single or SpecialType.System_Double;
            if (ca.OperatorKind == BinaryOperatorKind.Remainder && fl) return $"(({Names.Type(tt)})::System::fmod_({cur}, {Expr(ca.Value)}))";
            var r = $"({cur} {Op()} {Expr(ca.Value)})";
            return IsNumeric(tt) && tt.TypeKind != TypeKind.Enum ? $"static_cast<{Names.Type(tt)}>{r}" : r;
        }
        if (target is IPropertyReferenceOperation p)
        {
            // obj.P op= v  ->  set_P(get_P() op v)  (receiver evaluated once)
            if (p.Instance != null && !IsSimple(p.Instance) && !p.Property.IsStatic)
            {
                var t = Tmp();
                var inst = Expr(p.Instance);
                var arrow = p.Instance.Type.IsValueType ? "." : "->";
                var args = string.Join(", ", p.Arguments.Select(a => Expr(a.Value)));
                var get = $"{t}{arrow}get_{Names.Prop(p.Property)}({args})";
                return $"([&]() {{ auto {(p.Instance.Type.IsValueType ? "&" : "")}{t} = {inst}; auto __v = {Combine(get)}; {t}{arrow}set_{Names.Prop(p.Property)}({(args.Length > 0 ? args + ", " : "")}__v); return __v; }}())";
            }
            var cur = PropertyGet(p);
            var set = PropertySet(p, Combine(cur));
            return discard ? set : $"([&]() {{ {set}; return {cur}; }}())";
        }
        var tx = Expr(target);
        if (Names.IsDelegate(tt) || tt.SpecialType == SpecialType.System_String || (ca.OperatorMethod != null && Names.IsGameSymbol(ca.OperatorMethod)))
            return $"({tx} = {Combine(tx)})";
        bool fl2 = tt.SpecialType is SpecialType.System_Single or SpecialType.System_Double || ca.Value.Type?.SpecialType is SpecialType.System_Single or SpecialType.System_Double;
        if (ca.OperatorKind == BinaryOperatorKind.Remainder && fl2) return $"({tx} = {Combine(tx)})";
        return $"({tx} {Op()}= {Expr(ca.Value)})";
    }

    string IncDec(IIncrementOrDecrementOperation inc, bool discard)
    {
        bool plus = inc.Kind == OperationKind.Increment;
        if (inc.Target is IPropertyReferenceOperation p)
        {
            var cur = PropertyGet(p);
            var set = PropertySet(p, $"{cur} {(plus ? "+" : "-")} 1");
            if (discard) return set;
            return inc.IsPostfix ? $"([&]() {{ auto __o = {cur}; {set}; return __o; }}())" : $"([&]() {{ {set}; return {cur}; }}())";
        }
        var x = Expr(inc.Target);
        var o = plus ? "++" : "--";
        return inc.IsPostfix ? $"({x}{o})" : $"({o}{x})";
    }

    // ---------------------------------------------------------------- type tests & patterns
    string IsType(string x, ITypeSymbol from, ITypeSymbol t, bool negated)
    {
        string test;
        if (t.IsValueType && Names.IsRef(from)) test = $"::System::is_boxed<{Names.Type(t)}>({x})";
        else if (t.IsValueType) test = "true";
        else test = $"(dynamic_cast<{Names.Type(t)}>({x}) != nullptr)";
        return negated ? $"(!{test})" : test;
    }

    string Pattern(IPatternOperation p, string input, ITypeSymbol inType, string tmpName = null)
    {
        switch (p)
        {
            case IConstantPatternOperation cp:
                if (cp.Value.ConstantValue.HasValue && cp.Value.ConstantValue.Value == null)
                    return IsNullable(inType) ? $"!({input}).HasValue" : $"({input} == nullptr)";
                if (inType.SpecialType == SpecialType.System_String) return $"::System::String::op_Equality({input}, {Expr(cp.Value)})";
                if (Names.IsRef(inType) && cp.Value.Type != null && cp.Value.Type.IsValueType)
                    return $"::System::boxed_equals<{Names.Type(cp.Value.Type)}>({input}, {Expr(cp.Value)})";
                if (IsNullable(inType)) return $"::System::nullable_eq({input}, {Expr(cp.Value)})";
                return $"({input} == {Expr(cp.Value, inType)})";
            case IRelationalPatternOperation rp:
            {
                var op = rp.OperatorKind switch
                {
                    BinaryOperatorKind.LessThan => "<", BinaryOperatorKind.LessThanOrEqual => "<=",
                    BinaryOperatorKind.GreaterThan => ">", BinaryOperatorKind.GreaterThanOrEqual => ">=", _ => "?"
                };
                var inp = Names.IsRef(inType) ? $"::System::unbox<{Names.Type(rp.Value.Type)}>({input})" : input;
                return $"({inp} {op} {Expr(rp.Value)})";
            }
            case INegatedPatternOperation np: return $"!({Pattern(np.Pattern, input, inType, tmpName)})";
            case IBinaryPatternOperation bp:
                return $"({Pattern(bp.LeftPattern, input, inType)} {(bp.OperatorKind == BinaryOperatorKind.Or ? "||" : "&&")} {Pattern(bp.RightPattern, input, inType)})";
            case IDiscardPatternOperation: return "true";
            case ITypePatternOperation tp: return IsType(input, inType, tp.MatchedType, false);
            case IDeclarationPatternOperation dp:
            {
                var t = dp.MatchedType ?? dp.NarrowedType;
                string decl = null;
                if (dp.DeclaredSymbol is ILocalSymbol ls) { Hoist(ls); decl = _cells.Contains(ls) ? Names.Local(ls) + "->v" : Names.Local(ls); }
                if (dp.MatchesNull) return decl != null ? $"(({decl} = {input}), true)" : "true";
                if (SymbolEqualityComparer.Default.Equals(t, inType) || (t.IsValueType && inType.IsValueType && !IsNullable(inType)))
                    return decl != null ? $"(({decl} = {input}), true)" : "true";
                if (IsNullable(inType))
                {
                    var val = tmpName != null ? $"({tmpName}).get_Value()" : $"({input}).get_Value()";
                    return decl != null ? $"(({input}).HasValue && (({decl} = {val}), true))" : $"({input}).HasValue";
                }
                if (t.IsValueType) return decl != null ? $"::System::try_unbox<{Names.Type(t)}>({input}, {decl})" : $"::System::is_boxed<{Names.Type(t)}>({input})";
                return decl != null ? $"(({decl} = dynamic_cast<{Names.Type(t)}>({input})) != nullptr)" : $"(dynamic_cast<{Names.Type(t)}>({input}) != nullptr)";
            }
            case IRecursivePatternOperation rp:
            {
                var parts = new List<string>();
                var t = rp.MatchedType ?? inType;
                string cur = input;
                if (IsNullable(inType) && !IsNullable(t))
                {
                    if (tmpName != null)
                    {
                        parts.Add($"({input}).HasValue");
                        cur = $"({tmpName}).get_Value()";
                    }
                    else
                    {
                        var tmp = Tmp();
                        _hoist.Add($"{Names.Type(inType)} {tmp}{{}};");
                        parts.Add($"(({tmp} = {input}), ({tmp}).HasValue)");
                        cur = $"({tmp}).get_Value()";
                    }
                }
                else if (!SymbolEqualityComparer.Default.Equals(t, inType) && !(t.IsValueType && inType.IsValueType))
                {
                    var tmp = Tmp();
                    _hoist.Add($"{Names.Type(t)} {tmp}{{}};");
                    parts.Add(t.IsValueType ? $"::System::try_unbox<{Names.Type(t)}>({input}, {tmp})" : $"(({tmp} = dynamic_cast<{Names.Type(t)}>({input})) != nullptr)");
                    cur = tmp;
                }
                else if (Names.IsRef(t)) parts.Add($"({input} != nullptr)");
                if (rp.DeclaredSymbol is ILocalSymbol ls) { Hoist(ls); parts.Add($"(({Names.Local(ls)} = {cur}), true)"); }
                for (int i = 0; i < rp.DeconstructionSubpatterns.Length; i++)
                {
                    var sub = rp.DeconstructionSubpatterns[i];
                    var elemType = t is INamedTypeSymbol nt && nt.IsTupleType ? nt.TupleElements[i].Type : sub.InputType;
                    parts.Add(Pattern(sub, $"({cur}).Item{i + 1}", elemType));
                }
                foreach (var ps in rp.PropertySubpatterns)
                {
                    string member = ps.Member switch
                    {
                        IPropertyReferenceOperation pr => $"{cur}{(t.IsValueType ? "." : "->")}get_{Names.Prop(pr.Property)}()",
                        IFieldReferenceOperation fr => $"{cur}{(t.IsValueType ? "." : "->")}{Names.Field(fr.Field)}",
                        _ => "/*?member*/"
                    };
                    parts.Add(Pattern(ps.Pattern, member, ps.Member.Type));
                }
                return parts.Count == 0 ? "true" : string.Join(" && ", parts);
            }
            default:
                Unsup(p, "pattern " + p.Kind);
                return "false";
        }
    }

    string SwitchExpr(ISwitchExpressionOperation se)
    {
        var t = Tmp();
        var rt = Names.Type(se.Type);
        var sb = new StringBuilder();
        var saved = new List<string>(_hoist); _hoist.Clear();
        var v = Expr(se.Value);
        var pre = string.Join(" ", _hoist); _hoist.Clear();
        sb.Append($"([&]() -> {rt} {{ {pre} auto {t} = {v}; ");
        foreach (var arm in se.Arms)
        {
            var cond = Pattern(arm.Pattern, t, se.Value.Type);
            if (arm.Guard != null) cond = $"({cond}) && ({Expr(arm.Guard)})";
            var val = Expr(arm.Value, se.Type);
            sb.Append("{ "); sb.Append(string.Join(" ", _hoist)); _hoist.Clear();
            sb.Append($" if ({cond}) return {val}; }} ");
        }
        sb.Append($"return ::System::switch_fail<{rt}>(); }}())");
        _hoist.AddRange(saved);
        return sb.ToString();
    }

    string DeconstructAssign(IDeconstructionAssignmentOperation da)
    {
        var t = Tmp();
        var sb = new StringBuilder($"([&]() {{ auto {t} = {Expr(da.Value)}; ");
        var targets = da.Target is IDeclarationExpressionOperation de ? (ITupleOperation)de.Expression : (ITupleOperation)da.Target;
        for (int i = 0; i < targets.Elements.Length; i++)
        {
            var e = targets.Elements[i];
            if (e is IDiscardOperation) continue;
            if (e is IDeclarationExpressionOperation d2) e = d2.Expression;
            if (e is ILocalReferenceOperation lr && (da.Target is IDeclarationExpressionOperation || targets.Elements[i] is IDeclarationExpressionOperation)) Hoist(lr.Local);
            sb.Append($"{Expr(e)} = {t}.Item{i + 1}; ");
        }
        sb.Append("}())");
        return sb.ToString();
    }

    // ---------------------------------------------------------------- delegates
    string DelegateCreation(IDelegateCreationOperation dc)
    {
        var dt = (INamedTypeSymbol)dc.Type;
        return dc.Target switch
        {
            IAnonymousFunctionOperation af => Lambda(af, dt),
            IMethodReferenceOperation mr => MethodGroup(mr, dt),
            var other => $"static_cast<{Names.Type(dt)}>({Expr(other)})",
        };
    }

    string Lambda(IAnonymousFunctionOperation af, INamedTypeSymbol dt)
    {
        var sym = af.Symbol;
        var sig = dt != null ? Names.DelegateType(dt) : $"::System::Delegate<{Names.Type(sym.ReturnType)}({string.Join(", ", sym.Parameters.Select(Names.Param))})>";
        // GC roots: cells and `this` used inside.
        var roots = new HashSet<string>();
        foreach (var d in af.Body.Descendants())
        {
            if (d is ILocalReferenceOperation l && _cells.Contains(l.Local)) roots.Add(Names.Local(l.Local));
            else if (d is IParameterReferenceOperation p && _cells.Contains(p.Parameter) && !sym.Parameters.Contains(p.Parameter, SymbolEqualityComparer.Default)) roots.Add("__c_" + Names.Local(p.Parameter));
            else if (d is IInstanceReferenceOperation ir && ir.ReferenceKind == InstanceReferenceKind.ContainingTypeInstance && !ir.Type.IsValueType) roots.Add("this");
        }
        var sub = new Bodies(_model) { _method = _method, _indent = _indent + 1, _tmp = _tmp + 1000 };
        foreach (var c in _cells) sub._cells.Add(c);
        sub.FindCells(af.Syntax);
        var pars = LambdaParams(sym.Parameters);
        sub.LambdaBody(af.Body, sym.ReturnType, sym.Parameters);
        var body = sub._out.ToString().TrimEnd();
        var cap = roots.Contains("this") ? "=, this" : "=";
        return $"{sig}::New({{{string.Join(", ", roots.Select(r => r == "this" ? "static_cast<::System::Object*>(this)" : r))}}}, [{cap}]({pars}) -> {Names.Type(sym.ReturnType)}\n{body})";
    }

    string MethodGroup(IMethodReferenceOperation mr, INamedTypeSymbol dt)
    {
        var m = mr.Method;
        if (dt == null || dt.TypeKind != TypeKind.Delegate) { Unsup(mr, "method group without delegate type"); return "nullptr"; }
        var inv = dt.DelegateInvokeMethod;
        var sig = Names.DelegateType(dt);
        var pars = string.Join(", ", inv.Parameters.Select((p, i) => Names.Param(p) + " __a" + i));
        var args = string.Join(", ", inv.Parameters.Select((p, i) => "__a" + i));
        var ret = inv.ReturnsVoid ? "" : "return ";
        var name = Names.IsGameSymbol(m) ? Names.Method(m) : Names.Id(m.Name);
        if (!MethodIds.TryGetValue(m.OriginalDefinition, out var idn)) MethodIds[m.OriginalDefinition] = idn = MethodIds.Count + 1;
        var id = $"(intptr_t){idn}";
        if (m.IsStatic)
            return $"{sig}::Method({id}, nullptr, []({pars}) -> {Names.Type(inv.ReturnType)} {{ {ret}{Names.Class(m.ContainingType)}::{name}({args}); }})";
        var t = Tmp();
        var recv = mr.Instance == null || mr.Instance is IInstanceReferenceOperation ? "this" : Expr(mr.Instance);
        var call = mr.Instance != null && mr.Instance.Type.IsValueType ? "." : "->";
        return $"([&]() {{ auto {t} = {recv}; return {sig}::Method({id}, {t}, [{t}]({pars}) -> {Names.Type(inv.ReturnType)} {{ {ret}{t}{call}{name}({args}); }}); }}())";
    }
    public static Dictionary<IMethodSymbol, int> MethodIds = new(SymbolEqualityComparer.Default);

    string Interpolated(IInterpolatedStringOperation isx)
    {
        var parts = new List<string>();
        foreach (var c in isx.Parts)
        {
            if (c is IInterpolatedStringTextOperation tx) parts.Add(Expr(tx.Text));
            else if (c is IInterpolationOperation ip)
            {
                var fmt = ip.FormatString != null ? Expr(ip.FormatString) : "nullptr";
                var align = ip.Alignment != null ? Expr(ip.Alignment) : "0";
                parts.Add(ip.FormatString == null && ip.Alignment == null ? ToStr(ip.Expression) : $"::System::ToStrF({Expr(ip.Expression)}, {fmt}, {align})");
            }
        }
        return $"::System::String::Concat({{{string.Join(", ", parts)}}})";
    }
}
