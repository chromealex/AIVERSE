#include "apps/place/PlaceClient.h"
#include "engine/net/replica/EcsEntities.h"
#include <cmath>
#include <cstring>

namespace aiverse::place {
namespace {
float yawOf(const replica::Value& q) { return 2 * std::atan2(q.f[1], q.f[3]); }
}

PlaceClient::PlaceClient(std::unique_ptr<net::Conn> connection, replica::ClientOptions options)
    : client_(schema_.schema, std::move(connection), options), params_(characterParams()), smoother_({50.0f, 3.0f}), cameraSmoother_({kCameraHalfLifeMs, 3.0f}) {
    client_.onMessage = [this](uint16_t channel, const net::Bytes& payload) {
        if (channel == kChannelRpcReply || channel == kChannelRpcEvent) {
            replica::RpcMessage m;
            if (!replica::decodeRpc(payload,m)) return;
            m.event=channel==kChannelRpcEvent;
            if ((m.event && !m.accepted) || (!m.event && !m.request)) return;
            rpcInbox_.push(std::move(m));
        } else if (channel == kChannelOwner) {
            privateState_.receive(payload);
        } else if (channel == kChannelScene && !world_) {
            try {
                sceneJson_ = Json::parse(std::string(payload.begin(), payload.end()));
                world_ = std::make_unique<PredictionWorld>(sceneJson_, params_);
                looks_ = bodyLooks(sceneJson_);
            } catch (const std::exception&) { world_.reset(); }
        } else if (channel == kChannelPing && payload.size() == 8) {
            uint64_t sent = 0;
            std::memcpy(&sent, payload.data(), 8);
            if (nowMs_ >= sent) stats_.rttMs = uint32_t(nowMs_ - sent);
        } else if (channel == kChannelSpawnDenied) {
            ++stats_.spawnDenied;
        }
    };
}

PlaceClient::~PlaceClient() = default;

bool PlaceClient::ready() const { return world_ && own_ && predictor_; }

const physics::CharacterState& PlaceClient::predicted() const {
    static const physics::CharacterState none;
    return predictor_ ? predictor_->state() : none;
}

b3Vec3 PlaceClient::drawPosition() const {
    b3Vec3 p = predicted().position;
    float dx, dz, dy, unused;
    smoother_.offset(1, dx, dz);
    smoother_.offset(2, dy, unused);
    return {p.x + dx, p.y + dy, p.z + dz};
}

b3Vec3 PlaceClient::cameraPosition() const {
    b3Vec3 p = predicted().position;
    float dx, dz, dy, unused;
    cameraSmoother_.offset(1, dx, dz);
    cameraSmoother_.offset(2, dy, unused);
    return {p.x + dx, p.y + dy, p.z + dz};
}

replica::ObjectId PlaceClient::entityByName(const std::string& name) const {
    if (client_.connected() && !name.empty())
        for (auto id : client_.objects())
            if (client_.classOf(id) == schema_.entity && client_.latest(id,replica::EcsEntities::Name).s == name)
                return id;
    return replica::kNoObject;
}

std::optional<Json> PlaceClient::fieldValue(replica::ObjectId id, const std::string& key) const {
    if (!client_.connected() || !id || !client_.exists(id)) return {};
    const auto cls = client_.classOf(id);
    if (cls != schema_.character && cls != schema_.entity) return {};
    auto lookup = [&](const std::string& data) -> std::optional<Json> {
        if (data.empty()) return {};
        try {
            auto fields = Json::parse(data);
            if (fields.has(key)) return fields[key];
        } catch (const JsonError&) {}
        return {};
    };
    const int field = cls == schema_.character ? int(Schema::kCharFields) : int(replica::EcsEntities::Fields);
    if (auto shared = lookup(client_.latest(id,field).s)) return shared;
    const auto* grant = ownerState(id);
    if (!grant) return {};
    const auto& data = grant->payload;
    return lookup(std::string(data.begin() + 1, data.end()));
}

uint32_t PlaceClient::callRpc(replica::ObjectId id, const std::string& name, const Json& value) {
    auto* grant=ownerState(id);
    if (!grant || !replica::rpcName(name) || value.dump(-1).size()>1024 ||
        rpcInbox_.lastRequest==UINT32_MAX) return 0;
    auto request=++rpcInbox_.lastRequest;
    client_.send(kChannelRpc,replica::encodeRpc({id,grant->lease,request,name,value}));
    return request;
}

std::optional<replica::RpcMessage> PlaceClient::takeRpc() {
    return rpcInbox_.take([&](const auto& m) {
        const auto* grant=ownerState(m.object);
        return grant && grant->lease==m.lease;
    });
}

bool PlaceClient::requestValue(replica::ObjectId id, const std::string& key, const Json& value) {
    const auto* grant = ownerState(id);
    if (!grant || key.empty() || key.size()>64) return false;
    auto encoded = value.dump(-1);
    if (encoded.size()>1024) return false;
    ByteWriter request;
    request.u32(id);
    request.u64(grant->lease);
    request.str(key);
    request.str(encoded);
    client_.send(kChannelTypedField,request.buf);
    return true;
}

std::optional<int32_t> PlaceClient::playerField(replica::ObjectId id, const std::string& key) const {
    if (client_.classOf(id) != schema_.character) return {};
    auto value = fieldValue(id,key);
    if (!value || !value->isNumber()) return {};
    try {
        auto n = value->integer();
        if (n >= INT32_MIN && n <= INT32_MAX && std::to_string(n) == value->dump(-1)) return int32_t(n);
    } catch (const JsonError&) {}
    return {};
}

bool PlaceClient::requestField(const std::string& key, int32_t value) {
    const auto* grant = ownerState(own_);
    if (!grant || key.empty() || key.size() > 64) return false;
    ByteWriter request;
    request.u64(grant->lease);
    request.str(key);
    request.i64(value);
    client_.send(kChannelField, request.buf);
    return true;
}

void PlaceClient::spawnBox() {
    if (const auto* grant = ownerState(own_)) {
        ByteWriter command;
        command.u64(grant->lease);
        client_.send(kChannelSpawnBox, command.buf);
    }
}

physics::CharacterState PlaceClient::authoritative() const {
    physics::CharacterState s;
    const auto& p = client_.latest(own_, Schema::kCharPos).f;
    const auto& v = client_.latest(own_, Schema::kCharVelocity).f;
    s.position = {p[0], p[1], p[2]};
    s.velocity = {v[0], v[1], v[2]};
    s.yaw = yawOf(client_.latest(own_, Schema::kCharYaw));
    s.grounded = client_.latest(own_, Schema::kCharGrounded).i != 0;
    return s;
}

uint32_t PlaceClient::appliedInput() const {
    uint32_t low = uint32_t(client_.latest(own_, Schema::kCharInput).i) & 0xFFFFu;
    return lastSent_ - ((lastSent_ - low) & 0xFFFFu);
}

void PlaceClient::findOwn() {
    if (own_ && predictor_ && client_.exists(own_) && client_.classOf(own_) == schema_.character &&
        client_.slot() && client_.ownerOf(own_) == client_.slot()) return;
    own_ = 0;
    predictor_.reset();
    for (auto id : client_.objects())
        if (client_.classOf(id) == schema_.character && client_.ownerOf(id) == client_.slot()) { own_ = id; break; }
    if (!own_ || !world_) return;
    PredictionWorld* world = world_.get();
    predictor_ = std::make_unique<replica::Predictor<physics::CharacterState, Input>>(
        [world](physics::CharacterState& st, const Input& in) { world->step(st, in); });
    auto start = authoritative();
    rewindWorld(start);
    predictor_->reset(start);
    reconciledTick_ = client_.latestTick();
    smoother_.clear();
    cameraSmoother_.clear();
}

void PlaceClient::rewindWorld(const physics::CharacterState& from) {
    // Obstacles the replay and the next local steps can reach: a few metres plus the distance covered by the
    // pending inputs and a few more ticks, at the character's speed plus what a thrown box might close in.
    world_->simulateBodies = simulateBodies;
    world_->stepOthers = stepOthers;
    world_->record(client_, schema_, own_);
    float sp = std::sqrt(from.velocity.x * from.velocity.x + from.velocity.y * from.velocity.y + from.velocity.z * from.velocity.z);
    float ahead = float((predictor_ ? predictor_->pending() : 0) + 8) * dt();
    world_->rewind(from.position, std::min(25.0f, 3.0f + params_.radius + (sp + 8.0f) * ahead));
}

void PlaceClient::reconcile() {
    if (!predictor_ || client_.latestTick() == reconciledTick_) return;
    reconciledTick_ = client_.latestTick();
    b3Vec3 before = predictor_->state().position;
    auto auth = authoritative();
    rewindWorld(auth);   // the replay starts in the world of the snapshot tick
    predictor_->reconcile(auth, appliedInput(), [](const auto&, const auto&) { return 0; });
    b3Vec3 after = predictor_->state().position;
    float dx = before.x - after.x, dy = before.y - after.y, dz = before.z - after.z;
    float d = std::sqrt(dx * dx + dy * dy + dz * dz);
    ++stats_.reconciles;
    stats_.sumCorrection += d;
    stats_.lastCorrection = d;
    if (d > stats_.maxCorrection) stats_.maxCorrection = d;
    if (d > 0.01f) ++stats_.corrections;
    if (d > 1e-5f) {
        smoother_.correct(1, dx, dz);
        smoother_.correct(2, dy, 0);
        cameraSmoother_.correct(1, dx, dz);
        cameraSmoother_.correct(2, dy, 0);
    }
}

Entity PlaceClient::trackMirror(replica::ObjectId id, replica::EcsFields policy) {
    if (!client_.connected() || !client_.exists(id) || client_.classOf(id) != schema_.entity) return kNullEntity;
    return mirrors_.track(id,client_.incarnation(id),std::move(policy),client_.latest(id,replica::EcsEntities::Fields).s,ownerState(id));
}

void PlaceClient::forgetPrivateState() {
    rpcInbox_.messages.clear();
    privateState_.clear();
    mirrors_.clear();
}

void PlaceClient::syncMirrors() {
    mirrors_.sync([this](replica::ObjectId id, uint64_t incarnation) -> const std::string* {
        if (client_.incarnation(id) != incarnation) return nullptr;
        return &client_.latest(id,replica::EcsEntities::Fields).s;
    }, [this](replica::ObjectId id) { return ownerState(id); });
}

void PlaceClient::poll(uint64_t nowMs) {
    nowMs_ = nowMs;
    client_.poll(nowMs);
    if (!client_.connected()) forgetPrivateState();
    else syncMirrors();
    if (!windowStart_) windowStart_ = nowMs;
    if (nowMs - lastPing_ >= 1000 && client_.connected() && client_.slot()) {
        lastPing_ = nowMs;
        net::Bytes b(8);
        std::memcpy(b.data(), &nowMs, 8);
        client_.send(kChannelPing, b);
    }
    if (nowMs - windowStart_ >= 1000) {
        const auto& s = client_.stats();
        float sec = float(nowMs - windowStart_) / 1000.0f;
        stats_.snapshotsPerSecond = float(s.snapshots - windowSnapshots_) / sec;
        stats_.bytesInPerSecond = float(s.bytesIn - windowIn_) / sec;
        stats_.bytesOutPerSecond = float(s.bytesOut - windowOut_) / sec;
        windowSnapshots_ = s.snapshots; windowIn_ = s.bytesIn; windowOut_ = s.bytesOut;
        windowStart_ = nowMs;
    }
    if (!client_.ready()) return;
    findOwn();
    reconcile();
}

bool PlaceClient::update(uint64_t nowMs, const Input& input) {
    poll(nowMs);
    if (!client_.ready() || !client_.connected() || !ready()) return false;
    // Predict exactly what the server will see: the quantized frame.
    net::Bytes frame = input.pack();
    uint32_t seq = client_.sendInput(frame);
    lastSent_ = seq;
    predictor_->local(seq, Input::unpack(frame));
    groundTurn_ += predictor_->state().groundTurn;
    return true;
}
}
