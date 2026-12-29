// How the descriptions of the view reach Fledge: a document as rows, and the texts that come back (exports/view_data.fdg).
#pragma once
#include "engine/data/Json.h"
#include "engine/fledge/Call.h"

#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::fledge::detail {

// The next document of the thread uses the same memory; one that grew above some megabytes gives it back.
class DocumentRows {
    static JsonRows& kept() {
        static thread_local JsonRows all;
        return all;
    }

public:
    JsonRows rows = std::move(kept());
    DocumentRows() { // to be filled by the caller
        rows.rows.clear();
        rows.texts.clear();
    }
    explicit DocumentRows(const Json& from) : DocumentRows() { rows.add(from); }
    ~DocumentRows() {
        if (rows.rows.capacity() < (1u << 18) && rows.texts.capacity() < (1u << 21)) kept() = std::move(rows);
    }
    DocumentRows(const DocumentRows&) = delete;
    DocumentRows& operator=(const DocumentRows&) = delete;
    Items texts() const { return items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size())); }
    Items spots() const { return items(std::span(rows.rows)); }
};

inline fl_fn_str__void textsInto(std::vector<std::string>& list) {
    return {[](void* to, fl_str line) { static_cast<std::vector<std::string>*>(to)->push_back(text(line)); }, &list};
}

// `status` of a function that ends with `!`.
inline void orThrow(int32_t status) {
    if (!status) return;
    const char* why = nemi_fdg_error();
    throw std::runtime_error(status == 1 && why ? why : "the description is damaged");
}

} // namespace nemi::fledge::detail
