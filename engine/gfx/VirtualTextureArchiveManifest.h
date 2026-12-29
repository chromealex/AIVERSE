// Safe, optional import of immutable page archives produced by
// tools/virtual_texture_pack.py or VirtualTexturePageArchiveWriter, in Fledge: engine/fledge/page_store.fdg.
// Filesystem validation is CPU-only. Never mutate a live streamer's archive.
#pragma once
#include "VirtualTexturePageArchiveWriter.h"
#include "../data/Json.h"
#include <string_view>

namespace nemi::gfx {

// On failure: out is empty, error is nonempty, no existing GPU session is
// changed. 'directory' is caller-selected; paths from JSON are never used.
// This verifies required page files and their exact sizes (not cryptographic
// authenticity). Use only trusted immutable archive roots; do not race writes.
// maxArchiveBytes limits I/O and guards arithmetic before filesystem access.
// `manifest` is the text of a manifest.
bool importVirtualTextureArchiveManifest(
    std::string_view manifest, const std::filesystem::path& directory,
    VirtualTextureArchiveVersion& out, std::string& error,
    size_t maxArchiveBytes = size_t(512) << 20,
    size_t maxPages = 262144, uint64_t importedRevision = 0);
inline bool importVirtualTextureArchiveManifest(
    const Json& manifest, const std::filesystem::path& directory,
    VirtualTextureArchiveVersion& out, std::string& error,
    size_t maxArchiveBytes = size_t(512) << 20,
    size_t maxPages = 262144, uint64_t importedRevision = 0) {
    return importVirtualTextureArchiveManifest(std::string_view(manifest.dump(0)), directory, out, error, maxArchiveBytes, maxPages, importedRevision);
}

// Reads directory/manifest.json too.
bool loadVirtualTextureArchiveManifest(
    const std::filesystem::path& directory,
    VirtualTextureArchiveVersion& out, std::string& error,
    size_t maxArchiveBytes = size_t(512) << 20,
    size_t maxPages = 262144, uint64_t importedRevision = 0);
} // namespace nemi::gfx
