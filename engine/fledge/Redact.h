#pragma once
// What MARKUP takes out of a text and a picture before they leave the device. The code is Fledge (redact.fdg).
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// Puts [path], [email] and [redacted] in place of absolute paths of the machine, addresses and the words `terms`.
std::string redactText(std::string_view text, std::span<const std::string> terms);
// Words between commas; no result if one has less than 2 or more than 128 bytes, or there are more than 16.
std::optional<std::vector<std::string>> redactTerms(std::string_view list);
// Makes every pixel black that a rectangle touches. rects: two opposite corners x, y, x, y of each, from 0 to 1.
void redactPixels(std::span<uint8_t> rgba, int width, int height, std::span<const float> rects);

} // namespace nemi::fledge
