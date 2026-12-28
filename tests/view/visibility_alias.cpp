#include "engine/view/VisibilityField.h"
#include "engine/view/game/GameFog.h"
#include <type_traits>
#include <span>
#include <utility>
#include "../AlwaysCheck.h"
int main() {
    static_assert(std::is_same_v<nemi::view::VisibilityField,
                  nemi::game::FogOfWar>);
    static_assert(std::is_same_v<nemi::view::VisibilityLook,
                  nemi::game::FogLook>);
    using Field=nemi::view::VisibilityField;
    static_assert(std::is_same_v<
        decltype(std::declval<Field&>().update(
            std::declval<std::span<const uint8_t>>(),1,1,0.0)),bool>);
    nemi::view::VisibilityLook look;
    NEMI_TEST_CHECK(look.show);
}
