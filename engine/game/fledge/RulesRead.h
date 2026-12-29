// One call of a reader of rules in Fledge (rules_read.fdg): a document and numbers go there, a struct comes back.
#pragma once
#include "RulesFields.h"
#include "engine/fledge/RulesDoc.h"

namespace nemi::game {
// The variants of a reader for both kinds of numbers.
#define NEMI_RULES_READER(name) fledge::detail::pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

template <class... T> fledge::Packed rulesPacked(const T&... all) {
    fledge::Packed out;
    out(all...);
    return out;
}
// `more` are the arguments of the reader behind the document and `sent`.
template <class Out, class Fn, class... More> Out readRules(const Json& j, Fn&& reader, const fledge::Packed& sent, const More&... more) {
    const fledge::RulesDoc doc(j);
    const fledge::detail::ThreadMemory memory;
    fl_arr_long out{};
    doc.done(reader(doc.texts(), doc.spots(), doc.hears(), doc.tell(), fledge::detail::items(std::span(sent.n)), more..., &out));
    return fledge::Unpacked(out, [&](int64_t row) -> const Json& { return doc.at(row); }, &sent).template get<Out>();
}
} // namespace nemi::game
