#pragma once
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::gameplay {
enum class InputPhase { Press,Release,Repeat,Axis };
struct InputEvent { std::int64_t code=0,modifiers=0,context=0,value=0; InputPhase phase=InputPhase::Press; };
struct Binding { std::int64_t id=0,action=0,code=0,modifiers=0,context=0,priority=0; InputPhase phase=InputPhase::Press; bool enabled=true; };
// The rules are in engine/fledge/picks.fdg.
std::optional<std::int64_t> resolveInput(std::span<const Binding> bindings,const InputEvent& e);
std::int64_t deadzone(std::int64_t value,std::int64_t threshold);
enum class SelectionMode { Replace,Add,Toggle };
void updateSelection(std::vector<std::int64_t>& selected,std::span<const std::int64_t> incoming,SelectionMode mode);
class ControlGroups {
public:
    explicit ControlGroups(std::size_t count=10):groups_(std::min<std::size_t>(count,100)){}
    bool assign(std::size_t group,std::span<const std::int64_t> ids){if(group>=groups_.size())return false;updateSelection(groups_[group],ids,SelectionMode::Replace);return true;}
    template<class Alive> std::vector<std::int64_t> recall(std::size_t group,Alive alive)const {
        std::vector<std::int64_t> result;if(group<groups_.size())for(auto id:groups_[group])if(alive(id))result.push_back(id);return result;
    }
private:std::vector<std::vector<std::int64_t>> groups_;
};
struct DragGesture {
    std::int32_t startX=0,startY=0;bool active=false;
    void begin(std::int32_t x,std::int32_t y){startX=x;startY=y;active=true;}
    void cancel(){active=false;}
    bool isDrag(std::int32_t x,std::int32_t y,std::int64_t threshold)const;
};
}
