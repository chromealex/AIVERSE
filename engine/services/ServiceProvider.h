// What the services share: which plugin answers for them, and the texts that go to it and come back (engine/fledge/service_text.fdg).
#pragma once
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

namespace nemi::services {

// The plugins built into this app of those that game.json "<section>": {"providers": [...]} names (values for each platform allowed), or of
// the usual ones, whose names have a space between them.
std::vector<std::string> availableProviders(const std::string& section, const char* usual);
std::string firstProvider(const std::string& section, const char* usual); // "" if there is none

// An object of JSON from names and values, one after the other; for the signs before the names see `message` there.
std::string message(const std::vector<std::string>& rows);
// The values of these names in a reply, or in each item of a list; signs as in `heard` there. A flag that is on is "1", else "".
std::vector<std::string> heard(const std::string& reply, std::initializer_list<const char*> names, bool list = false);

// Functions of the game that hear something. One may remove itself while it is called.
template <class Function> struct Hearers {
    int next = 1;
    std::map<int, Function> list;

    int add(Function f) {
        list[next] = std::move(f);
        return next++;
    }
    template <class... Given> void tell(const Given&... given) const {
        const auto now = list;
        for (auto& [id, f] : now) f(given...);
    }
};

} // namespace nemi::services
