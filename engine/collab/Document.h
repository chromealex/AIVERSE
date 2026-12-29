// COLLAB documents (docs/collab.md): the operations that several people do to one authored JSON document at the same time.
//
// An operation is JSON, as it goes over the wire: {"k":"set","p":"/entities/#e12/x","v":5}. The path "" is the whole document; a step is the
// member of an object, or "#id" for the item with this "id" of a list. In a step "~" is "~0", "/" is "~1", and a member whose name begins
// with "#" is written "~2...". engine/fledge/collab_document.fdg says what each of them does.
// GPU-TWIN: exempt: control and I/O, no bulk numeric work.
#pragma once
#include <string>
#include "engine/data/Json.h"

namespace nemi::collab {

struct Op {
    static Json set(const std::string& path, Json value);   // creates objects that are missing on the way, but no items
    static Json erase(const std::string& path);
    static Json insert(const std::string& list, Json item, const std::string& after = {});   // "" = first, one that is gone = last
    static Json remove(const std::string& list, const std::string& id);
    static Json move(const std::string& list, const std::string& id, const std::string& after);
};
Json operations(std::initializer_list<Json> list);

// Does the operations one after the other and gives those that take them back, in the order in which they are to be done. One that changes
// nothing is left out: what it is about is gone, or the id is there already. Throws JsonError for what is no operation.
Json apply(Json& document, const Json& operations);
// What makes `b` out of `a`: objects member by member, lists whose items have ids item by item, any other value as a whole.
Json diff(const Json& a, const Json& b);
// The order of the members of an object does not count.
bool equivalent(const Json& a, const Json& b);

} // namespace nemi::collab
