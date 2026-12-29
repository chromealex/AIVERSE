#pragma once
// What the loader of a game asked its documents for, and what follows from it: keys that nobody reads, the keys of the format, values that
// are the usual ones anyway. The code is Fledge (heard_keys.fdg).
#include "engine/data/Json.h"
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace nemi::fledge {

class HeardKeys {
public:
    // `documents` are the ones that the loader had in its hands while `log` was written, which stays as long as this.
    HeardKeys(const std::vector<const Json*>& documents, const JsonAccessLog& log);

    struct Issue { std::string path, problem, suggest; }; // suggest: the key that was probably meant, or nothing
    std::vector<Issue> unread() const; // the documents are the rules and a map; at most 200

    // Path of a block ("types.*.weapons[]") and a key that is asked for there; names that the rules give, which are no keys.
    struct Blocks { std::set<std::pair<std::string, std::string>> keys; std::set<std::string> ids; };
    void addTo(Blocks& all) const; // the documents are the rules and a map

    // Takes the values out of `raw` that a missing key means anyway. The document is what the loader made of `raw`; `designs`: with units that it
    // made from their designs. `same`: whether a value is the one of JsonAccessLog::Default.
    struct Dropped { std::string path; Json value; };
    std::vector<Dropped> dropUsual(Json& raw, const JsonAccessLog& log, bool (*same)(const Json& value, const std::string& usual), bool designs) const;

private:
    JsonRows rows_;
    std::unordered_map<const Json*, int32_t> places_; // rows of the objects
    std::unordered_map<std::string_view, int32_t> numbers_;
    std::vector<std::string_view> names_;
    std::vector<int32_t> asked_, walked_;
};

// The keys of the format that count, and those of them that its text does not have.
struct FormatKeys { std::vector<std::pair<std::string, std::string>> keys; std::vector<std::string> unnamed; };
FormatKeys formatKeys(const HeardKeys::Blocks& all, std::string_view prefix, std::string_view text);

} // namespace nemi::fledge
