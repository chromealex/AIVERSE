// Programs that read foreign archives (tools/nemibuild/Unpackers.h): manifests, the choice of one, its answers, and files that it must not bring in.
#include "tools/nemibuild/Unpackers.h"
#include "engine/pack/Pack.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
using namespace nemi::pack;
namespace fs = std::filesystem;

static int failed = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) std::printf("FAIL %s\n", what.c_str()), ++failed;
}
static void touch(const fs::path& p, const std::string& text) {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << text;
}
static bool says(const std::string& text, const char* part) { return text.find(part) != std::string::npos; }

int main() {
    const fs::path d = fs::temp_directory_path() / "nemi_unpackers_test it's";
    std::error_code ec;
    fs::remove_all(d, ec);
    const fs::path many = d / "manifests";
    touch(many / "a" / "unpacker.json", R"({"protocol":1,"name":"good","title":"Good","version":"2","license":"MIT","external":false,"extensions":["ABC","",".d"],
        "magic":[{"offset":-4,"ascii":"TAIL"},{"hex":"00 fF 41"}],"command":["tool","${dir}/x","near.txt","-3"],"command_windows":["tool","${dir}/x","near.txt","-3"]})");
    touch(many / "a" / "near.txt", "");
    const std::vector<std::pair<const char*, const char*>> bad = {
        {R"({"protocol":7,"name":"old","extensions":[".x"],"command":["t"]})", "unsupported protocol 7 (expected 1)"},
        {R"({"protocol":1,"extensions":[".x"],"command":["t"]})", "missing \"name\""},
        {R"({"protocol":1,"name":"a b","extensions":[".x"],"command":["t"]})", "name may contain only"},
        {R"({"protocol":1,"name":"rpak","extensions":[".x"],"command":["t"]})", "name 'rpak' is reserved"},
        {R"({"protocol":1,"name":"n","magic":[{"hex":"zz"}],"command":["t"]})", "bad hex"},
        {R"({"protocol":1,"name":"n","magic":[{"hex":"012"}],"command":["t"]})", "bad hex"},
        {R"({"protocol":1,"name":"n","magic":[{"offset":3}],"command":["t"]})", "empty \"magic\" entry"},
        {R"({"protocol":1,"name":"n","extensions":[".x"]})", "missing \"command\""},
        {R"({"protocol":1,"name":"n","command":["t"]})", "to be detectable"},
        {R"({"protocol":1, oops)", "unpacker.json: "},
    };
    for (size_t i = 0; i < bad.size(); ++i) touch(many / ("b" + std::to_string(i)) / "unpacker.json", bad[i].first);
    UnpackerRegistry reg;
    check(reg.all().size() == 1 && reg.all()[0].name == "rpak" && reg.all()[0].builtin && reg.all()[0].can("list"), "the format of our own");
    reg.addSearchDir(many.string());
    check(reg.errors().size() == bad.size(), "bad manifests");
    for (size_t i = 0; i < bad.size() && i < reg.errors().size(); ++i) check(says(reg.errors()[i], bad[i].second), "said: " + reg.errors()[i]);
    const UnpackerInfo* g = reg.byName("good");
    check(g && g->title == "Good" && g->version == "2" && g->license == "MIT" && !g->external && !g->builtin, "words of a manifest");
    check(g && g->extensions == std::vector<std::string>{".abc", ".d"} && g->capabilities == std::vector<std::string>{"list", "extract"}, "lists of a manifest");
    check(g && g->magic.size() == 2 && g->magic[0].offset == -4 && g->magic[1].bytes == std::string("\0\xff" "A", 3), "signatures");
    check(g && g->command.size() == 4 && fs::exists(g->command[2]) && g->command[1] == (fs::path(g->dir) / "x").generic_string() && g->command[3] == "-3", "its command");
    std::string err;
    check(!reg.loadManifest((many / "none.json").string(), &err) && says(err, "none.json") && reg.errors().size() == bad.size(), "no manifest");

    // Without `probe` a signature or an ending is enough.
    touch(d / "one.bin", "xxTAIL");
    touch(d / "two.bin", std::string("\0\xff" "Azz", 5));
    touch(d / "three.ABC", "");
    touch(d / "four.bin", "TAILx");
    for (const char* n : {"one.bin", "two.bin", "three.ABC"}) check(reg.detect((d / n).string(), &err) == g, n);
    check(!reg.detect((d / "four.bin").string(), &err) && says(err, "no unpacker knows this format"), "nobody reads it");
    check(!reg.detect((d / "gone.bin").string(), &err) && says(err, "file not found"), "no file");
    check(jsonEscape("a\"\\\n\x01 é") == "a\\\"\\\\\\n\\u0001 é", "a text in JSON: " + jsonEscape("a\"\\\n\x01 é"));

    // A pack of our own, and one that wants to write elsewhere.
    PackWriter w;
    w.addData("a/b..c.txt", "ok");
    w.addData("z.txt", std::string("\0z", 2));
    check(w.write((d / "good.rpak").string(), WriteOptions{}, nullptr, &err), "a pack");
    std::vector<ArchiveEntryInfo> list;
    check(reg.list(*reg.byName("rpak"), (d / "good.rpak").string(), list, &err) && list.size() == 2 && list[0].path == "a/b..c.txt" && list[1].size == 2, "its files");
    check(reg.extract(*reg.byName("rpak"), (d / "good.rpak").string(), (d / "out").string(), &err) && fs::exists(d / "out" / "a" / "b..c.txt"), "taken out");
    PackWriter evil;
    evil.addData("sub/../../escape.txt", "evil");
    evil.write((d / "evil.rpak").string(), WriteOptions{}, nullptr, &err);
    check(!reg.extract(*reg.byName("rpak"), (d / "evil.rpak").string(), (d / "out2").string(), &err) && says(err, "unsafe entry path") && !fs::exists(d / "escape.txt"), "a path out of the folder");

    // A folder: links, hidden files and what rules of packs leave out do not come.
    touch(d / "loose" / "b" / "two.txt", "2");
    touch(d / "loose" / "b.txt", "1");
    touch(d / "loose" / ".git" / "x.txt", "no");
    touch(d / "loose" / "b" / "old.tmp", "no");
    PackWriter in;
    ImportResult r;
    ImportOptions o;
    o.prefix = "p";
    check(importArchive(reg, (d / "loose").string(), o, in, &r, &err) && r.format == "dir" && r.files == 2 && !r.external && in.paths() == std::vector<std::string>{"p/b.txt", "p/b/two.txt"}, "a folder");
    PackWriter some;
    o.include = {"b/*"};
    o.external = true;
    check(importArchive(reg, (d / "loose").string(), o, some, nullptr, &err) && some.paths() == std::vector<std::string>{"p/b/two.txt"} && some.external(), "some of a folder");

    check(scaffoldUnpacker((d / "own").string(), "mine", NEMI_SOURCE_DIR, &err) && fs::exists(d / "own" / "mine" / "nemiunpack.py"), "a new plugin");
    check(!scaffoldUnpacker((d / "own").string(), "mine", "", &err) && says(err, "already exists"), "a plugin that is there");
#if !defined(_WIN32)
    if (std::system("python3 -c pass") == 0) {
        touch(d / "plug" / "evil" / "unpacker.json", R"({"protocol":1,"name":"evil","extensions":[".evil"],"capabilities":["probe","list","extract"],"command":["python3","p.py"]})");
        touch(d / "plug" / "evil" / "p.py", R"(import json, os, sys
m = sys.argv[1]
req = json.load(open(sys.argv[2]))
print('noise')
if m == 'info': print(json.dumps({'protocol': 1, 'name': 'evil'}))
elif m == 'probe': print(json.dumps({'match': 'not' not in os.path.basename(req['archive'])}))
elif m == 'list': print(json.dumps({'entries': [{'path': 'ä.txt', 'size': 5000000000}, {'path': 'b'}]}))
elif m == 'extract':
    out = req['out']; os.makedirs(out, exist_ok=True)
    open(os.path.join(out, 'ok.txt'), 'w').write('ok')
    os.symlink('/etc/hosts', os.path.join(out, 'link.txt'))
    os.symlink('/etc', os.path.join(out, 'linkdir'))
    print(json.dumps({'files': 3}))
)");
        touch(d / "plug" / "broken" / "unpacker.json", R"({"protocol":1,"name":"broken","extensions":[".broken"],"command":["python3","p.py"]})");
        touch(d / "plug" / "broken" / "p.py", R"(import json, sys
name = json.load(open(sys.argv[2]))['archive']
if 'silent' in name: sys.exit(3)
if 'code' in name: print('{}'); sys.exit(4)
if 'words' in name: print('hello')
elif 'short' in name: print('{"error": "just so"}')
else: print('{"error": {"message": "bad header"}}'); sys.exit(1)
)");
        UnpackerRegistry plug;
        plug.addSearchDir((d / "own").string());
        plug.addSearchDir((d / "plug").string());
        check(plug.errors().empty() && plug.byName("mine") && plug.handshake(*plug.byName("mine"), &err), "the new plugin answers: " + err);
        for (const char* n : {"a.evil", "not.evil", "a.broken", "silent.broken", "code.broken", "words.broken", "short.broken"}) touch(d / n, "x");
        const UnpackerInfo* e = plug.byName("evil");
        check(plug.handshake(*e, &err) && plug.detect((d / "a.evil").string(), &err) == e && !plug.detect((d / "not.evil").string(), &err), "it chooses");
        check(plug.list(*e, (d / "a.evil").string(), list, &err) && list.size() == 2 && list[0].path == "ä.txt" && list[0].size == 5000000000 && list[1].size == 0, "it lists");
        PackWriter got;
        ImportOptions io;
        io.tempDir = (d / "temp").string();
        r = {};
        check(importArchive(plug, (d / "a.evil").string(), io, got, &r, &err) && r.files == 1 && r.external && got.paths() == std::vector<std::string>{"ok.txt"}, "links stay out");
        check(fs::is_empty(d / "temp", ec), "nothing is left");
        const UnpackerInfo* b = plug.byName("broken");
        for (const auto& [n, part] : std::vector<std::pair<const char*, const char*>>{{"a.broken", "bad header"}, {"silent.broken", "no response (exit code 3)"},
                 {"code.broken", "exit code 4"}, {"words.broken", "response is not JSON"}, {"short.broken", "just so"}})
            check(!plug.extract(*b, (d / n).string(), (d / "o").string(), &err) && says(err, part), std::string(n) + ": " + err);
        UnpackerInfo gone = *b;
        gone.command = {"no-such-program-of-nemi"};
        check(!plug.extract(gone, (d / "a.broken").string(), (d / "o").string(), &err), "no program");
    }
#endif
    fs::remove_all(d, ec);
    std::printf(failed ? "%d failed\n" : "unpackers: ok\n", failed);
    return failed != 0;
}
