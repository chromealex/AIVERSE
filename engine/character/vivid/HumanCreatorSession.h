// Editor-facing VIVID DNA transaction/session. Pure C++20, undoable,
// versioned, no dependency on a particular UI toolkit or games.
#pragma once
#include "EditHistory.h"
#include "HumanDNA.h"
#include <functional>
#include <string>
#include <vector>

namespace nemi::vivid {
class HumanCreatorSession {
public:
    // Default DNA is built in the .cpp: a `HumanDNA dna=HumanDNA{}` default argument
    // crashed MSVC 19.38 (toolset 14.38) with C1001 at the default construction sites.
    HumanCreatorSession();
    explicit HumanCreatorSession(HumanDNA dna);
    const HumanDNA& dna() const noexcept {return dna_;}
    std::size_t revision() const noexcept {return revision_;}
    bool dirty() const noexcept {return dirty_;}
    bool canUndo() const noexcept {return history_.canUndo();}
    bool canRedo() const noexcept {return history_.canRedo();}
    // Returns false without changing the session on any invalid edit.
    bool edit(const std::function<void(HumanDNA&)>& change,std::string* error=nullptr);
    bool loadJson(const Json& document,std::string* error=nullptr);
    bool loadFile(const std::string& path,std::string* error=nullptr);
    bool saveFile(const std::string& path,std::string* error=nullptr);
    bool preset(const std::string& id,std::string* error=nullptr);
    bool undo();
    bool redo();
private:
    void commit(HumanDNA next);
    HumanDNA dna_;
    EditHistory<HumanDNA,128> history_;
    std::size_t revision_=0;
    bool dirty_=false;
};
} // namespace nemi::vivid
