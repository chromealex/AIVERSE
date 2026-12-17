#pragma once
#include "engine/net/replica/EcsFields.h"
#include "engine/net/replica/EcsReplica.h"

namespace aiverse::net::replica {

// GPU-TWIN: exempt — network object lifecycle and reliable message routing.
// The caller owns the World and its entities. Retiring a network binding
// never destroys the gameplay entity or its native transform.
class EcsEntities {
    struct Record {
        Entity entity;
        std::string name, ownerId, personal;
        uint64_t publishedLease = 0;
        bool initial = true;
    };
    World& world_;
    EcsReplica& bridge_;
    ClassId cls_;
    std::map<ObjectId, Record> records_;
    std::map<std::string, ObjectId> names_;
public:
    enum { Name, Fields };
    static ClassId define(Schema& schema) {
        return schema.add({"entity.v1", {{"name",FieldKind::String},{"fields",FieldKind::String}}, 1,0,true,-1});
    }
    EcsEntities(World& world, EcsReplica& bridge, ClassId cls) : world_(world), bridge_(bridge), cls_(cls) {}
    Entity entity(ObjectId id) const {
        auto it = records_.find(id);
        return it != records_.end() && bridge_.object(it->second.entity) == id ? it->second.entity : kNullEntity;
    }
    ObjectId find(const std::string& name) const {
        auto it = names_.find(name);
        return it == names_.end() || entity(it->second) == kNullEntity ? kNoObject : it->second;
    }
    ObjectId bind(Entity e, const std::string& name, EcsFields policy, const std::string& ownerId = {}) {
        if (!world_.alive(e) || name.empty() || name.size() > 64 || names_.contains(name) ||
            world_.has<EcsFields>(e) || policy.empty() || !policy.sync(world_,e)) return kNoObject;
        auto id = bridge_.bind(e,cls_);
        if (!id) return kNoObject;
        world_.add<EcsFields>(e) = std::move(policy);
        records_.emplace(id,Record{e,name,ownerId,{}});
        names_.emplace(name,id);
        FieldUpdate field{Name,{}};
        field.value.s = name;
        bridge_.publish(e,{&field,1});
        return id;
    }
    bool unbind(ObjectId id) {
        auto it = records_.find(id);
        if (it == records_.end()) return false;
        Entity e = it->second.entity;
        bridge_.unbind(e);
        if (world_.alive(e) && world_.has<EcsFields>(e)) world_.remove<EcsFields>(e);
        names_.erase(it->second.name);
        records_.erase(it);
        return true;
    }
    bool setOwner(ObjectId id, uint8_t slot) {
        auto e = entity(id);
        if (e == kNullEntity || !bridge_.setOwner(e,slot)) return false;
        records_.at(id).ownerId.clear(); // explicit override ends automatic reassignment
        return true;
    }
    void joined(const std::string& player, uint8_t slot) {
        if (player.empty()) return;
        for (auto& [id,r] : records_) if (r.ownerId == player) bridge_.setOwner(r.entity,slot);
    }
    std::optional<Json> value(ObjectId id, const std::string& key) const {
        auto e = entity(id);
        const auto* fields = e == kNullEntity ? nullptr : world_.tryGetConst<EcsFields>(e);
        return fields ? fields->value(key) : std::nullopt;
    }
    bool set(ObjectId id, const std::string& key, const Json& value) {
        auto e = entity(id);
        auto* f = e == kNullEntity ? nullptr : world_.tryGet<EcsFields>(e);
        return f && f->write(key,value,EcsFields::Origin::Server,&world_,e);
    }
    bool request(ObjectId id, uint8_t slot, uint64_t lease, const std::string& key, const Json& value) {
        auto e = entity(id);
        if (e == kNullEntity || !bridge_.accepts(e,slot,lease)) return false;
        auto* f = world_.tryGet<EcsFields>(e);
        return f && f->write(key,value,EcsFields::Origin::VerifiedOwner,&world_,e);
    }
    void flush() {
        for (auto it = records_.begin(); it != records_.end();) {
            auto& [id,r] = *it++;
            auto* f = entity(id) == kNullEntity ? nullptr : world_.tryGet<EcsFields>(r.entity);
            if (!f || !f->sync(world_,r.entity)) { unbind(id); continue; }
            std::string shared, owner;
            if (f->project(shared,owner,r.initial)) {
                r.initial = false;
                if (!shared.empty()) {
                    FieldUpdate field{Fields,{}};
                    field.value.s = std::move(shared);
                    bridge_.publish(r.entity,{&field,1});
                }
                if (owner != r.personal) { r.personal = std::move(owner); r.publishedLease = 0; }
            }
            const auto lease = bridge_.lease(r.entity);
            if (!lease || lease == r.publishedLease) continue;
            Bytes payload{0}; // reserved header byte, as on Place's owner channel
            payload.insert(payload.end(),r.personal.begin(),r.personal.end());
            if (bridge_.publishOwner(r.entity,payload)) r.publishedLease = lease;
        }
    }
};
} // namespace aiverse::net::replica
