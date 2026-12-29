#pragma once
// What the stages of the generator share to call engine/fledge/map_join.fdg and map_fill.fdg.
#include "GenInternal.h"
#include "engine/fledge/Call.h"

namespace nemi::gen {

::MapFold foldOf(const Ctx& c);
::MapFooting footingOf(const Ctx& c);
std::vector<uint8_t> diggableLetters(const Ctx& c);
::PlanetRelief reliefOf(const Ctx& c);
::PlanetAir airOf(const Ctx& c);

// What map_fill.fdg says about the things it puts.
enum class Fill : int32_t { Put, NoRoom, Few, Count, Field, Shut };

// Lists of one byte an item (letters, levels) go as bytes.
template <class List> fledge::detail::Items listOf(const List& list) { return {const_cast<void*>(static_cast<const void*>(list.data())), list.size(), sizeof(*list.data())}; }

} // namespace nemi::gen
