// Steps back and forth of an editor of people: whole states, the oldest goes when there are too many.
#pragma once
#include <cstddef>
#include <utility>
#include <vector>

namespace nemi::vivid {
template<class State,std::size_t kMost=32>
class EditHistory {
public:
    bool canUndo() const noexcept {return !undo_.empty();}
    bool canRedo() const noexcept {return !redo_.empty();}
    void clear() {undo_.clear();redo_.clear();}
    // Something new was done to what was `before`.
    void push(State before) {
        keep(undo_,std::move(before));
        redo_.clear();
    }
    bool undo(State& now) {return step(now,undo_,redo_);}
    bool redo(State& now) {return step(now,redo_,undo_);}
private:
    static void keep(std::vector<State>& list,State state) {
        if(list.size()>=kMost)list.erase(list.begin());
        list.push_back(std::move(state));
    }
    static bool step(State& now,std::vector<State>& from,std::vector<State>& to) {
        if(from.empty())return false;
        keep(to,std::move(now));
        now=std::move(from.back());
        from.pop_back();
        return true;
    }
    std::vector<State> undo_,redo_;
};
} // namespace nemi::vivid
