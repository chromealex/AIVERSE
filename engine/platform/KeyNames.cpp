// The host side of engine/fledge/key_codes.fdg.
#include "KeyNames.h"
#include "EnhancedInputConfig.h"

#include "engine/fledge/Call.h"

#include <array>
#include <string>
#include <vector>

namespace nemi::platform {
using namespace fledge::detail;

const char* keyName(Key key) {
    static const std::vector<std::string> names = enhanced_config::detail::controlNames(enhanced_config::ei::Device::Keyboard);
    return names[size_t(key) < names.size() ? size_t(key) : 0].c_str();
}

Key keyFromName(std::string_view name) { return Key(nemi_fdg_key_named(given(name))); }

Key keyFromCode(KeyCodes system, unsigned long code) {
    using Table = std::array<uint8_t, 512>;
    static const std::array<Table, 5> tables = [] {
        const SmallMemory memory;
        std::array<Table, 5> out{};
        for (size_t s = 0; s < out.size(); ++s) {
            const fl_arr_int row = nemi_fdg_key_table(int32_t(s));
            for (size_t i = 0; i < out[s].size(); ++i) out[s][i] = uint8_t(row.ptr[i]);
        }
        return out;
    }();
    if (system == KeyCodes::X11 && code >= 256) code = (code >> 8) == 0xFF ? code - 0xFF00 + 256 : 512;
    return code < 512 ? Key(tables[size_t(system)][code]) : Key::Unknown;
}

Key keyFromBrowser(std::string_view code) { return Key(nemi_fdg_key_browser(given(code))); }

} // namespace nemi::platform
