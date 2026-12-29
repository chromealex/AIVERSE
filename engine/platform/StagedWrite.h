#pragma once
// Crash-safe document publishing. With the POSIX *at() calls it works relative to the opened folder (openat / renameat), so nobody can put
// another folder in its place meanwhile; on Windows it is the same contract with std::filesystem and the CRT: the folder must not be a symlink / junction, the staging file is created
// exclusively (an existing file or link fails, nothing is followed or truncated), its bytes are flushed to disk,
// and only then is it renamed over the live file. On failure the staging file is removed; the live file is untouched.
#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <fcntl.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

namespace nemi::platform {

// A real directory, not a symlink or junction.
inline bool plainDirectory(const std::filesystem::path& dir) {
    std::error_code ec;
    const auto status = std::filesystem::symlink_status(dir, ec);
    return !ec && std::filesystem::is_directory(status) && !std::filesystem::is_symlink(status);
}

// Creates `file` exclusively, writes `bytes` and flushes them to disk. Throws runtime_error mentioning `what`.
inline void writeNewFileDurably(const std::filesystem::path& file, const std::string& bytes, const std::string& what) {
#ifdef _WIN32
    const int fd = ::_wopen(file.c_str(), _O_WRONLY | _O_CREAT | _O_EXCL | _O_BINARY | _O_NOINHERIT, _S_IREAD | _S_IWRITE);
#else
    const int fd = ::open(file.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
#endif
    if (fd < 0) throw std::runtime_error("Cannot create exclusive " + what + " staging file");
    std::size_t offset = 0;
    bool ok = true;
    while (ok && offset < bytes.size()) {
        const std::size_t chunk = std::min<std::size_t>(bytes.size() - offset, 1u << 30);
#ifdef _WIN32
        const int n = ::_write(fd, bytes.data() + offset, unsigned(chunk));
#else
        const auto n = ::write(fd, bytes.data() + offset, chunk);
#endif
        if (n <= 0) ok = false;
        else offset += std::size_t(n);
    }
#ifdef _WIN32
    const bool flushed = ok && ::_commit(fd) == 0; // FlushFileBuffers
    const bool closed = ::_close(fd) == 0;
#else
    const bool flushed = ok && ::fsync(fd) == 0;
    const bool closed = ::close(fd) == 0;
#endif
    if (!ok || !flushed || !closed) {
        std::error_code ec;
        std::filesystem::remove(file, ec);
        throw std::runtime_error(!ok ? "Failed writing " + what + " staging file" : "Failed flushing " + what + " staging file");
    }
}

// Publishes `bytes` as dir/filename through dir/pendingName (see the header comment).
inline void stagedWrite(const std::filesystem::path& dir, const std::string& filename, const std::string& pendingName,
                        const std::string& bytes, const std::string& what) {
#ifndef _WIN32
    const int folder = ::open(dir.c_str(), O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC);
    if (folder < 0) throw std::runtime_error("Cannot open " + what + " folder");
    const int fd = ::openat(folder, pendingName.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
    const char* wrong = fd < 0 ? "Cannot create exclusive " : nullptr;
    const char* where = " staging file";
    for (std::size_t offset = 0; !wrong && offset < bytes.size();) {
        const auto n = ::write(fd, bytes.data() + offset, bytes.size() - offset);
        if (n <= 0) wrong = "Failed writing ";
        else offset += std::size_t(n);
    }
    if (!wrong && ::fsync(fd) != 0) wrong = "Failed flushing ";
    if (fd >= 0 && ::close(fd) != 0 && !wrong) wrong = "Failed flushing ";
    if (!wrong && ::renameat(folder, pendingName.c_str(), folder, filename.c_str()) != 0) {
        wrong = "Cannot publish ";
        where = " file";
    }
    // A staging file of somebody else is not ours to remove.
    if (wrong && fd >= 0) (void)::unlinkat(folder, pendingName.c_str(), 0);
    if (!wrong) (void)::fsync(folder);
    (void)::close(folder);
    if (wrong) throw std::runtime_error(wrong + what + where);
#else
    if (!plainDirectory(dir)) throw std::runtime_error("Cannot open " + what + " folder");
    const std::filesystem::path pending = dir / pendingName;
    writeNewFileDurably(pending, bytes, what);
    std::error_code ec;
    std::filesystem::rename(pending, dir / filename, ec); // MoveFileEx(REPLACE_EXISTING) on Windows
    if (ec) {
        std::error_code ignore;
        std::filesystem::remove(pending, ignore);
        throw std::runtime_error("Cannot publish " + what + " file");
    }
#endif
}

} // namespace nemi::platform
