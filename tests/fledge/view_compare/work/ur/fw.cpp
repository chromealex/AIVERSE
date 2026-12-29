#include "old/UiScreenReader.h"
#include "engine/ui/UiScreenReader.h"
namespace oldn::ui{std::string collapse(std::string_view t){return nemi::ui::collapse(t);}std::string describeNode(const UiNodeInfo&a,std::string_view l){return nemi::ui::describeNode({a.role,a.name,a.value,a.description,a.checkable,a.checked,a.disabled,a.password,a.level},l);}}
