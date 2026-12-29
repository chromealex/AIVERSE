#pragma once
// Things in stacks, bags and what is worn. The rules are in engine/fledge/bag_rules.fdg; `lookup(id)` gives the type of a thing as a pointer or an optional.
#include "engine/gameplay/Diagnostics.h"
#include <cstdint>
#include <span>
#include <vector>
namespace nemi::lib::gameplay {
struct ItemType { std::int64_t id=0,maxStack=1,weight=0;std::uint64_t slots=0; };
struct ItemStack { std::int64_t type=0,count=0; };
struct InventoryConfig { std::size_t slots=20;std::int64_t maxWeight=1000000; };
struct Equipment {std::uint32_t slot=0;std::int64_t type=0;};

using ItemTypes=std::vector<ItemType>; // all that the things of one step have
Decision checkInventory(std::span<const ItemStack> items,const InventoryConfig& c,const ItemTypes& types);
Decision addItem(std::vector<ItemStack>& items,const InventoryConfig& c,ItemStack item,const ItemTypes& types);
Decision removeItem(std::vector<ItemStack>& items,ItemStack item);
Decision transferItem(std::vector<ItemStack>& from,std::vector<ItemStack>& to,const InventoryConfig& targetConfig,ItemStack item,const ItemTypes& types);
Decision equipItem(std::vector<ItemStack>& bag,std::vector<Equipment>& equipped,std::int64_t item,std::uint32_t slot,const ItemTypes& types);
Decision unequipItem(std::vector<ItemStack>& bag,std::vector<Equipment>& equipped,const InventoryConfig& config,std::uint32_t slot,const ItemTypes& types);
Decision craftItems(std::vector<ItemStack>& bag,const InventoryConfig& config,std::span<const ItemStack> input,std::span<const ItemStack> output,const ItemTypes& types);
bool canEquip(const ItemType& type,std::uint32_t slot);

namespace detail {
template<class Lookup> void typeOf(ItemTypes& out,std::int64_t id,Lookup& lookup) {
    for(const auto& t:out)if(t.id==id)return;
    if(auto type=lookup(id)){out.push_back(*type);out.back().id=id;}
}
template<class Lookup,class... Lists> ItemTypes typesOf(Lookup& lookup,const Lists&... lists) {
    ItemTypes out;
    ([&]{for(const auto& s:lists)typeOf(out,s.type,lookup);}(),...);
    return out;
}
}
template<class Lookup> Decision checkInventory(const std::vector<ItemStack>& items,const InventoryConfig& c,Lookup lookup) {
    return checkInventory(std::span<const ItemStack>(items),c,detail::typesOf(lookup,items));
}
template<class Lookup> Decision addItem(std::vector<ItemStack>& items,const InventoryConfig& c,ItemStack item,Lookup lookup) {
    return addItem(items,c,item,detail::typesOf(lookup,items,std::span(&item,1)));
}
template<class Lookup> Decision transferItem(std::vector<ItemStack>& from,std::vector<ItemStack>& to,const InventoryConfig& targetConfig,ItemStack item,Lookup lookup) {
    return transferItem(from,to,targetConfig,item,detail::typesOf(lookup,to,std::span(&item,1)));
}
template<class Lookup> Decision equipItem(std::vector<ItemStack>& bag,std::vector<Equipment>& equipped,std::int64_t item,std::uint32_t slot,Lookup lookup) {
    const ItemStack one{item,1};
    return equipItem(bag,equipped,item,slot,detail::typesOf(lookup,std::span(&one,1)));
}
template<class Lookup> Decision unequipItem(std::vector<ItemStack>& bag,std::vector<Equipment>& equipped,const InventoryConfig& config,std::uint32_t slot,Lookup lookup) {
    return unequipItem(bag,equipped,config,slot,detail::typesOf(lookup,bag,equipped));
}
template<class Lookup> Decision craftItems(std::vector<ItemStack>& bag,const InventoryConfig& config,std::span<const ItemStack> input,std::span<const ItemStack> output,Lookup lookup) {
    return craftItems(bag,config,input,output,detail::typesOf(lookup,bag,input,output));
}
}
