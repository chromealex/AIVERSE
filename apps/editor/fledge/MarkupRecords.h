#pragma once
// Bytes of the records in the MARKUP history: a comment with one picture, or with those before and after. The code is Fledge
// (markup_records.fdg).
#include <cstddef>
#include <string>
#include <string_view>

namespace nemi::fledge {

struct MarkupParts {
    bool game = false;            // else a scene
    std::string_view text, picture, second; // of the bytes that were given
};

// Both throw runtime_error for what is no right record.
std::string markupRecord(std::string_view surface, std::string_view text, std::string_view picture, std::string_view second);
MarkupParts markupParts(std::string_view record);
bool markupRecordId(std::string_view id);        // 64 small digits of a SHA-256
std::string markupSummary(std::string_view text); // for a list

} // namespace nemi::fledge
