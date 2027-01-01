#include "engine/core/UserData.h"
#include "FileAssoc.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

#include "engine/data/Json.h"
#include "apps/editor/fledge/FileTypes.h"
#include "tools/branding/ProjectIcon.h"

#if defined(_WIN32)
#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600   // RegGetValueW (Vista+); older MinGW headers default lower
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>
#elif defined(__APPLE__)
#include <CoreServices/CoreServices.h>
#endif

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {

fs::path home() {
    if (const char* h = std::getenv("HOME"); h && *h) return h;
    if (const char* h = std::getenv("USERPROFILE"); h && *h) return h;
    return {};
}

[[maybe_unused]] std::string readText(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

[[maybe_unused]] bool writeText(const fs::path& p, const std::string& s) {
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    std::ofstream f(p, std::ios::binary);
    f << s;
    return bool(f);
}

[[maybe_unused]] std::string shellQuote(const std::string& s) {
#if defined(_WIN32)
    return "\"" + s + "\"";
#else
    std::string o = "'";
    for (char c : s) { if (c == '\'') o += "'\\''"; else o += c; }
    return o + "'";
#endif
}

[[maybe_unused]] bool inPath(const std::string& tool) {
    const char* path = std::getenv("PATH");
    if (!path) return false;
    std::stringstream ss(path);
    for (std::string dir; std::getline(ss, dir, ':');) {
        std::error_code ec;
        if (!dir.empty() && fs::exists(fs::path(dir) / tool, ec)) return true;
    }
    return false;
}

[[maybe_unused]] int run(const std::string& cmd) {
#if defined(_WIN32)
    return std::system((cmd + " >NUL 2>&1").c_str());
#else
    return std::system((cmd + " >/dev/null 2>&1").c_str());
#endif
}

bool automated() {
    if (const char* v = std::getenv("NEMI_FILE_ASSOC"); v && (std::string(v) == "off" || std::string(v) == "0")) return true;
    return std::getenv("NEMI_SCREENSHOT") || std::getenv("NEMI_EXIT_AFTER_FRAMES");
}

[[maybe_unused]] fs::path iconsDir() { return userData(home(), "icons"); }

std::string& logoPath() { static std::string p; return p; }

// ------------------------------------------------------------------------------------- Linux
#if !defined(_WIN32) && !defined(__APPLE__)
const char* kIconName = "application-x-nemi-project";
const char* kAppIconName = "nemi-editor";
const char* kMimeXml = "nemi-project.xml";

fs::path desktopFile() { return fs::path(xdgDataHome()) / "applications" / kEditorDesktopId; }
fs::path mimeXmlFile() { return fs::path(xdgDataHome()) / "mime" / "packages" / kMimeXml; }
fs::path mimeAppsList() { return fs::path(xdgConfigHome()) / "mimeapps.list"; }

const fledge::FileKind& fileKind() {
    static const fledge::FileKind kind{kProjectMimeType, kIconName, kEditorDesktopId, kAppIconName};
    return kind;
}

AssocStatus statusLinux(const std::string& exe) {
    AssocStatus s;
    s.supported = !home().empty() && !exe.empty();
    if (!s.supported) { s.detail = "нет домашней папки (HOME)"; return s; }
    std::error_code ec;
    const fs::path mime = fs::path(xdgDataHome()) / "mime";
    const auto state = fledge::fileTypeState(fileKind(), exe, {readText(desktopFile()), readText(mimeXmlFile()), readText(mime / "globs2"),
                                                               readText(mimeAppsList()), desktopFile().string(), fs::exists(desktopFile(), ec)});
    s.registered = state.registered;
    s.otherDefault = state.other;
    s.detail = state.detail;
    return s;
}

bool registerLinux(const std::string& exe, std::string* msg) {
    const fs::path data = xdgDataHome();
    branding::Image logo;
    const branding::Image* lp = !logoPath().empty() && branding::loadImageFile(logoPath(), logo) ? &logo : nullptr;
    // icons: hicolor theme sizes for the mime type and the launcher
    for (int px : {16, 24, 32, 48, 64, 128, 256}) {
        const fs::path dir = data / "icons" / "hicolor" / (std::to_string(px) + "x" + std::to_string(px));
        std::string err;
        if (!branding::writePng((dir / "mimetypes" / (std::string(kIconName) + ".png")).string(), branding::projectDocumentIcon(px, lp), &err) ||
            !branding::writePng((dir / "apps" / (std::string(kAppIconName) + ".png")).string(), branding::editorAppIcon(px, lp), &err)) {
            if (msg) *msg = err;
            return false;
        }
    }
    if (!writeText(mimeXmlFile(), fledge::fileTypeXml(fileKind())) || !writeText(desktopFile(), fledge::desktopEntry(fileKind(), exe))) {
        if (msg) *msg = "не удалось записать файлы в " + data.string();
        return false;
    }
    std::vector<std::string> notes;
    if (inPath("update-mime-database")) run("update-mime-database " + shellQuote((data / "mime").string()));
    else notes.push_back("нет update-mime-database (shared-mime-info)");
    if (inPath("update-desktop-database")) run("update-desktop-database " + shellQuote((data / "applications").string()));
    if (inPath("gtk-update-icon-cache") && fs::exists(data / "icons" / "hicolor" / "index.theme"))
        run("gtk-update-icon-cache -q -t " + shellQuote((data / "icons" / "hicolor").string()));
    if (inPath("xdg-mime")) run(std::string("xdg-mime default ") + kEditorDesktopId + " " + kProjectMimeType);
    const std::string list = readText(mimeAppsList());
    if (fledge::typeOpener(fileKind(), list) != kEditorDesktopId && !writeText(mimeAppsList(), fledge::withOpener(fileKind(), list))) {
        if (msg) *msg = "не удалось записать " + mimeAppsList().string();
        return false;
    }
    if (msg) {
        *msg = "Файлы .nemi, .aiverse и .rtsproj открываются этим редактором (" + desktopFile().string() + ")";
        for (auto& n : notes) *msg += "; " + n;
    }
    return true;
}
#endif

// ------------------------------------------------------------------------------------- Windows
#if defined(_WIN32)
std::wstring utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), int(s.size()), w.data(), n);
    return w;
}
std::string wideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}
std::wstring selfExe() {
    std::wstring buf(32768, L'\0');
    DWORD n = GetModuleFileNameW(nullptr, buf.data(), DWORD(buf.size()));
    buf.resize(n);
    return buf;
}
bool regSet(const std::wstring& sub, const wchar_t* name, const std::wstring& val) {
    HKEY k;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, sub.c_str(), 0, nullptr, 0, KEY_SET_VALUE, nullptr, &k, nullptr) != ERROR_SUCCESS) return false;
    const LONG r = RegSetValueExW(k, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(val.c_str()), DWORD((val.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(k);
    return r == ERROR_SUCCESS;
}
std::wstring regGet(const std::wstring& sub, const wchar_t* name) {
    DWORD size = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, sub.c_str(), name, RRF_RT_REG_SZ, nullptr, nullptr, &size) != ERROR_SUCCESS || size == 0) return {};
    std::wstring v(size / sizeof(wchar_t) + 1, L'\0');
    if (RegGetValueW(HKEY_CURRENT_USER, sub.c_str(), name, RRF_RT_REG_SZ, nullptr, v.data(), &size) != ERROR_SUCCESS) return {};
    v.resize(size / sizeof(wchar_t));
    while (!v.empty() && v.back() == L'\0') v.pop_back();
    return v;
}
const std::wstring kClasses = L"Software\\Classes\\";
const wchar_t* const kExts[] = {L".nemi", L".aiverse", L".rtsproj"};   // current + legacy project files, one ProgID
std::wstring progId() { return utf8ToWide(kProjectProgId); }
const wchar_t* const kTypeName = L"Nemi Project";   // as the Linux MIME comment and the macOS CFBundleTypeName
std::wstring openCommand() { return L"\"" + selfExe() + L"\" \"%1\""; }

AssocStatus statusWindows() {
    AssocStatus s;
    s.supported = true;
    const std::wstring cmd = regGet(kClasses + progId() + L"\\shell\\open\\command", nullptr);
    bool extOk = true;
    std::wstring choice;
    for (const wchar_t* e : kExts) {
        extOk = extOk && regGet(kClasses + e, nullptr) == progId();
        const std::wstring c = regGet(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\FileExts\\" + std::wstring(e) + L"\\UserChoice", L"ProgId");
        if (!c.empty() && c != progId() && choice.empty()) choice = c;
    }
    if (!choice.empty()) {
        s.otherDefault = true;
        s.detail = "в Windows выбрана другая программа: " + wideToUtf8(choice);
    }
    else if (!extOk || cmd.empty()) s.detail = "тип .nemi не зарегистрирован";
    else if (_wcsicmp(cmd.c_str(), openCommand().c_str()) != 0) s.detail = ".nemi открывает другой редактор: " + wideToUtf8(cmd);
    // our own older registration (Russian type name) counts as missing, so it is written again
    else if (regGet(kClasses + progId(), L"FriendlyTypeName") != kTypeName) s.detail = "тип .nemi не зарегистрирован";
    else { s.registered = true; s.detail = ".nemi открывается этим редактором"; }
    return s;
}

bool registerWindows(std::string* msg) {
    const fs::path icons = iconsDir();
    std::string err;
    if (branding::writeEditorIcons(icons.string(), logoPath(), &err).empty()) { if (msg) *msg = err; return false; }
    const std::wstring pid = progId(), ico = (icons / "rtsproj.ico").wstring();
    bool ok = true;
    for (const wchar_t* e : kExts)
        ok = ok && regSet(kClasses + e, nullptr, pid) &&
             regSet(kClasses + e, L"Content Type", utf8ToWide(kProjectMimeType)) &&
             regSet(kClasses + e + L"\\OpenWithProgids", pid.c_str(), L"");
    // FriendlyAppName names the registering app, as the Linux desktop entry does.
    const bool studio = _wcsicmp(fs::path(selfExe()).stem().c_str(), L"NemiStudio") == 0;
    ok = ok && regSet(kClasses + pid, nullptr, kTypeName) &&
              regSet(kClasses + pid, L"FriendlyTypeName", kTypeName) &&
              regSet(kClasses + pid + L"\\DefaultIcon", nullptr, L"\"" + ico + L"\",0") &&
              regSet(kClasses + pid + L"\\shell\\open", L"FriendlyAppName", studio ? L"Nemi Studio" : L"Nemi Editor") &&
              regSet(kClasses + pid + L"\\shell\\open\\command", nullptr, openCommand());
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, nullptr, nullptr);
    if (msg) *msg = ok ? "Файлы .nemi, .aiverse и .rtsproj открываются этим редактором (HKCU\\Software\\Classes)" : "не удалось записать реестр HKCU\\Software\\Classes";
    return ok;
}
#endif

// ------------------------------------------------------------------------------------- macOS
#if defined(__APPLE__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"   // LS*RoleHandler*: still the only C API for the default handler
std::string bundleOf(const std::string& exe) {
    const size_t at = exe.find(".app/Contents/MacOS/");
    return at == std::string::npos ? std::string() : exe.substr(0, at + 4);
}
fs::path stateFile() { return userData(home(), "fileassoc.json"); }
// "types": 2 = the bundle was registered with .nemi in its Info.plist (1 / missing: .rtsproj only,
// LaunchServices has to read the plist again).
constexpr int kMacTypesVersion = 2;
std::string registeredBundle() {
    try {
        Json j = Json::parseFile(stateFile().string());
        return j.getInt("types", 1) >= kMacTypesVersion ? j.getStr("macos") : std::string();
    } catch (...) { return {}; }
}
std::string cf(CFStringRef s) {
    if (!s) return {};
    char buf[1024];
    return CFStringGetCString(s, buf, sizeof buf, kCFStringEncodingUTF8) ? std::string(buf) : std::string();
}
std::string ownBundleId() {
    CFBundleRef b = CFBundleGetMainBundle();
    std::string id = b ? cf(CFBundleGetIdentifier(b)) : std::string();
    return id.empty() ? "software.nemi.editor" : id;
}
std::string defaultHandlerMac() {
    CFStringRef uti = CFStringCreateWithCString(nullptr, kProjectUti, kCFStringEncodingUTF8);
    CFStringRef h = LSCopyDefaultRoleHandlerForContentType(uti, kLSRolesAll);
    std::string r = cf(h);
    if (h) CFRelease(h);
    CFRelease(uti);
    return r;
}

AssocStatus statusMac(const std::string& exe) {
    AssocStatus s;
    const std::string bundle = bundleOf(exe);
    s.supported = !bundle.empty();
    if (!s.supported) { s.detail = "редактор запущен не из NemiEditor.app: тип .nemi объявляет Info.plist бандла"; return s; }
    const std::string h = defaultHandlerMac();
    s.otherDefault = !h.empty() && h != ownBundleId();
    if (s.otherDefault) s.detail = "по умолчанию .nemi открывает " + h;
    else if (registeredBundle() != bundle) s.detail = "бандл " + bundle + " ещё не зарегистрирован в LaunchServices";
    else if (h.empty()) s.detail = "у .nemi нет программы по умолчанию";
    else { s.registered = true; s.detail = ".nemi открывается этим редактором"; }
    return s;
}

bool registerMac(const std::string& exe, std::string* msg) {
    const std::string bundle = bundleOf(exe);
    if (bundle.empty()) { if (msg) *msg = "запустите редактор из NemiEditor.app"; return false; }
    const char* ls = "/System/Library/Frameworks/CoreServices.framework/Frameworks/LaunchServices.framework/Support/lsregister";
    std::error_code ec;
    if (fs::exists(ls, ec)) run(shellQuote(ls) + " -f " + shellQuote(bundle));
    else if (CFURLRef url = CFURLCreateFromFileSystemRepresentation(nullptr, reinterpret_cast<const UInt8*>(bundle.c_str()), CFIndex(bundle.size()), true)) {
        LSRegisterURL(url, true);
        CFRelease(url);
    }
    CFStringRef uti = CFStringCreateWithCString(nullptr, kProjectUti, kCFStringEncodingUTF8);
    CFStringRef id = CFStringCreateWithCString(nullptr, ownBundleId().c_str(), kCFStringEncodingUTF8);
    const OSStatus st = LSSetDefaultRoleHandlerForContentType(uti, kLSRolesAll, id);
    CFRelease(id);
    CFRelease(uti);
    Json j = Json::object();
    j.set("macos", Json::string(bundle));
    j.set("types", Json::number(int64_t(kMacTypesVersion)));
    writeText(stateFile(), j.dump(2) + "\n");
    if (msg) *msg = st == noErr ? "Файлы .nemi, .aiverse и .rtsproj открываются " + bundle : "бандл зарегистрирован, но LaunchServices не принял программу по умолчанию (" + std::to_string(int(st)) + ")";
    return st == noErr;
}
#pragma clang diagnostic pop
#endif

} // namespace

void setFileAssocLogo(const std::string& pngPath) { logoPath() = pngPath; }

std::string xdgDataHome() {
    if (const char* v = std::getenv("XDG_DATA_HOME"); v && *v == '/') return v;
    return (home() / ".local" / "share").string();
}

std::string xdgConfigHome() {
    if (const char* v = std::getenv("XDG_CONFIG_HOME"); v && *v == '/') return v;
    return (home() / ".config").string();
}

std::string desktopExec(const std::string& exe) { return fledge::desktopCommand(exe); }

AssocStatus fileAssociationStatus(const std::string& editorExe) {
#if defined(_WIN32)
    (void)editorExe;
    return statusWindows();
#elif defined(__APPLE__)
    return statusMac(editorExe);
#else
    return statusLinux(editorExe);
#endif
}

bool registerFileAssociation(const std::string& editorExe, std::string* message) {
#if defined(_WIN32)
    (void)editorExe;
    return registerWindows(message);
#elif defined(__APPLE__)
    return registerMac(editorExe, message);
#else
    return registerLinux(editorExe, message);
#endif
}

std::string ensureFileAssociation(const std::string& editorExe) {
    if (automated()) return {};
    const AssocStatus s = fileAssociationStatus(editorExe);
    if (!s.supported || s.registered || s.otherDefault) return {};
    std::string msg;
    registerFileAssociation(editorExe, &msg);
    return msg;
}

} // namespace nemi::editor
