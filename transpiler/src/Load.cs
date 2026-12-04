using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;

static class Load
{
    public static readonly string Src = Environment.GetEnvironmentVariable("LADXHD_SRC")
        ?? Path.Combine(Environment.GetEnvironmentVariable("HOME") ?? ".", "Downloads/ladx-3ds/ref/ladxhd/ladxhd_game_source_code/ProjectZ.Core");

    public static CSharpCompilation Compile(string overrides = null)
    {
        var home = Environment.GetEnvironmentVariable("HOME");
        var refs = new List<MetadataReference>();
        foreach (var f in Directory.GetFiles("/usr/share/dotnet/packs/Microsoft.NETCore.App.Ref/9.0.22/ref/net9.0", "*.dll"))
            refs.Add(MetadataReference.CreateFromFile(f));
        foreach (var f in new[] {
            home + "/.nuget/packages/monogame.framework.native/3.8.5.1/lib/netstandard2.1/MonoGame.Framework.dll",
            home + "/.nuget/packages/monogame.extended/6.1.1/lib/net8.0/MonoGame.Extended.dll",
            home + "/.nuget/packages/nvorbis/0.10.5/lib/netstandard2.0/NVorbis.dll" })
            if (File.Exists(f)) refs.Add(MetadataReference.CreateFromFile(f));
            else Console.Error.WriteLine("missing " + f);
        var opts = new CSharpParseOptions(LanguageVersion.Latest);
        // Files in the overrides directory replace the original with the same relative path
        // (or are added): platform glue for the 3DS.
        var files = Directory.GetFiles(Src, "*.cs", SearchOption.AllDirectories)
            .Where(f => !f.Contains("/obj/") && !f.Contains("/bin/"))
            .ToDictionary(f => Path.GetRelativePath(Src, f));
        if (overrides != null && Directory.Exists(overrides))
            foreach (var f in Directory.GetFiles(overrides, "*.cs", SearchOption.AllDirectories))
                files[Path.GetRelativePath(overrides, f)] = f;
        var trees = files.Values.OrderBy(f => f)
            .Select(f => CSharpSyntaxTree.ParseText(File.ReadAllText(f), opts, f)).ToList();
        return CSharpCompilation.Create("ProjectZ.Core", trees, refs,
            new CSharpCompilationOptions(OutputKind.DynamicallyLinkedLibrary, allowUnsafe: true));
    }
}
