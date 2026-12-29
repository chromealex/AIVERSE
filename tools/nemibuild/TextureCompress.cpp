#include "TextureCompress.h"
#include "apps/editor/fledge/Call.h"
#include "apps/editor/fledge/GameFiles.h"
#include <array>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <filesystem>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/wait.h>
#include <spawn.h>
#include <fcntl.h>
#include <signal.h>
#include <cerrno>
extern char **environ;
#endif

namespace nemi::build {
namespace fs = std::filesystem;
using namespace fledge::detail;

namespace {
// No shell: project paths are arguments, not commands. Bound explicit codec
// invocations to two minutes per process and terminate on timeout.
int runCodec(const std::string& encoder,const std::vector<std::string>& args){
    std::error_code ec;const auto executable=fs::absolute(fs::path(encoder),ec);
    if(ec||!fs::is_regular_file(executable,ec)||ec)return -1;
#if defined(_WIN32)
    auto quote=[](const std::wstring& value){
        std::wstring out=L"\"";size_t slashes=0;
        for(wchar_t c:value){
            if(c==L'\\'){++slashes;continue;}
            if(c==L'"'){out.append(slashes*2+1,L'\\');out+=c;}
            else {out.append(slashes,L'\\');out+=c;}
            slashes=0;
        }
        out.append(slashes*2,L'\\');out+=L'"';return out;
    };
    std::wstring command=quote(executable.wstring());
    for(const auto& arg:args){command+=L' ';command+=quote(fs::path(arg).wstring());}
    STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};
    if(!CreateProcessW(executable.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi))return -1;
    CloseHandle(pi.hThread);
    DWORD code=1;
    if(WaitForSingleObject(pi.hProcess,120000)==WAIT_OBJECT_0)GetExitCodeProcess(pi.hProcess,&code);
    else {TerminateProcess(pi.hProcess,124);WaitForSingleObject(pi.hProcess,5000);code=124;}
    CloseHandle(pi.hProcess);return int(code);
#else
    std::vector<std::string> values;values.push_back(executable.string());values.insert(values.end(),args.begin(),args.end());
    std::vector<char*> argv;for(auto& value:values)argv.push_back(value.data());argv.push_back(nullptr);
    posix_spawn_file_actions_t actions;if(posix_spawn_file_actions_init(&actions)!=0)return -1;
    posix_spawn_file_actions_addopen(&actions,1,"/dev/null",O_WRONLY,0);
    posix_spawn_file_actions_addopen(&actions,2,"/dev/null",O_WRONLY,0);
    pid_t pid{};const int launched=posix_spawn(&pid,executable.c_str(),&actions,nullptr,argv.data(),environ);
    posix_spawn_file_actions_destroy(&actions);
    if(launched!=0)return -1;
    const auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(120);
    int status=0;
    while(std::chrono::steady_clock::now()<deadline){
        const auto result=waitpid(pid,&status,WNOHANG);
        if(result==pid)return WIFEXITED(status)?WEXITSTATUS(status):-1;
        if(result<0&&errno!=EINTR)return -1;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    kill(pid,SIGKILL);while(waitpid(pid,&status,0)<0&&errno==EINTR){}return 124;
#endif
}

fl_fn_str__int tool(const std::string& encoder) {
    return {[](void* path, fl_str line) { return int32_t(runEncoder(*static_cast<const std::string*>(path), text(line))); }, const_cast<std::string*>(&encoder)};
}

std::string environment(const char* name) {
    const char* value = std::getenv(name);
    return value ? value : "";
}

template <class Make> bool made(std::string& to, std::string& err, Make make) {
    const EditorMemory memory;
    fl_str file{};
    if (make(&file)) {
        err = nemi_editor_fdg_error();
        return false;
    }
    to = text(file);
    return true;
}
} // namespace

int runEncoder(const std::string& encoder, const std::string& line) {
    std::vector<std::string> args{{}};
    for (const char c : line) if (c) args.back() += c; else args.emplace_back();
    return runCodec(encoder, args);
}

std::string findAstcenc() {
#if defined(_WIN32)
    constexpr bool windows = true;
#else
    constexpr bool windows = false;
#endif
    const std::string said = environment("NEMI_ASTCENC"), home = environment(windows ? "USERPROFILE" : "HOME"), path = environment("PATH");
    const EditorMemory memory;
    return text(nemi_editor_fdg_astc_encoder(given(said), given(home), given(path), windows));
}

bool readAstcFile(const std::string& bytes, int& bx, int& by, int& w, int& h, std::string& blocks) {
    fledge::AstcFile file;
    if (!fledge::openAstc(bytes, file)) return false;
    bx = file.blockW; by = file.blockH; w = file.w; h = file.h;
    blocks = file.blocks;
    return true;
}

std::string makeAstcKtx2(int block, bool srgb, int width, int height, const std::vector<std::string>& levels) {
    return fledge::astcKtx2(block, srgb, width, height, levels);
}

bool encodeAstcKtx2(const unsigned char* rgba, int width, int height, const AstcOptions& opt, const std::string& encoder,
                    const std::string& tmpDir, std::string& ktx2, std::string& err) {
    const std::span px(rgba, width > 0 && height > 0 ? size_t(width) * size_t(height) * 4 : 0);
    std::array<int32_t, 5> yes{opt.srgb, opt.mipmaps, opt.alpha, opt.semanticMips, opt.normal};
    return made(ktx2, err, [&](fl_str* out) {
        return nemi_editor_fdg_astc_file(given(encoder), tool(encoder), items(px), width, height, opt.block, items(std::span(yes)), given(opt.quality), given(tmpDir), out);
    });
}

std::string findCompressonator() {
    const std::string said = environment("NEMI_COMPRESSONATOR");
    std::error_code ec;
    return fs::path(said).is_absolute() && fs::is_regular_file(said, ec) ? said : std::string();
}

bool encodeCompressonatorDds(const std::string& input, const std::string& extension, int width, int height, const std::string& format, bool mipmaps,
                             const std::string& encoder, const std::string& tmpDir, std::string& dds, std::string& err) {
    return made(dds, err, [&](fl_str* out) {
        return nemi_editor_fdg_bc_file(given(encoder), tool(encoder), given(input), given(extension), width, height, given(format), mipmaps, given(tmpDir), out);
    });
}

} // namespace nemi::build
