// A game on a device speaks with the bridge to an agent: pairing, a sent frame, a signed change with its module, the result, refusals.
#ifndef NEMI_MARKUP_RELEASE
#define NEMI_MARKUP_RELEASE 1
#endif
#define NEMI_BRIDGE_ORIGIN "https://bridge.local:8443"
#define NEMI_BRIDGE_BUILD "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
#define NEMI_BRIDGE_PROJECT "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
#include "engine/agent_bridge/DeviceClient.h"
#include "tests/TestCheck.h"
#include <cstdio>

using namespace nemi;

static pack::HttpCall asked;
static std::function<void(pack::HttpReply)> waiting;
namespace nemi::pack {
bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    asked = call;
    waiting = std::move(done);
    return true;
}
}

namespace {
const std::string kSession(32, 'c'), kToken(64, 'd'), kPatch(32, '2'), kModule(64, 'e');
constexpr uint64_t kTick = 42;

markup::FrameKey frame() {
    markup::FrameKey key;
    key.epoch = 3, key.serial = 5, key.width = 640, key.height = 360;
    return key;
}

struct Device {
    agent_bridge::DeviceClient client;
    std::string staged;
    Device() {
        client.setCodeSink([this](const std::string& id, const std::string&, const std::string& bytes, std::string*) {
            staged = id + ":" + bytes;
            return true;
        });
    }
    void answer(const std::string& body, int status = 200) {
        pack::HttpReply reply;
        reply.status = status;
        reply.body = body;
        waiting(std::move(reply));
        client.update(frame(), kTick);
    }
    bool asks(const std::string& route) const { return client.busy() && asked.url == NEMI_BRIDGE_ORIGIN + route; }
    // Pairs, sends a frame and is told that a proposal waits.
    void untilProposal() {
        NEMI_TEST_CHECK(client.pair("abcd-2345") && asks("/v1/pair") && asked.headers.size() == 1);
        NEMI_TEST_CHECK(asked.body == "{\"code\":\"ABCD2345\",\"build\":\"" NEMI_BRIDGE_BUILD "\",\"project\":\"" NEMI_BRIDGE_PROJECT "\"}");
        answer("{\"session\":\"" + kSession + "\",\"device_token\":\"" + kToken + "\",\"build\":\"" NEMI_BRIDGE_BUILD "\",\"project\":\"" NEMI_BRIDGE_PROJECT "\",\"expires\":9}");
        NEMI_TEST_CHECK(client.paired() && client.expires() == 9);
        NEMI_TEST_CHECK(client.send(frame(), kTick, "fix \"this\"", {1, 2}, {3}) && asks("/v1/feedback") && asked.headers[1].second == "Bearer " + kToken);
        const auto id = Json::parse(asked.body).getStr("feedback_id");
        answer("{\"feedback_id\":\"" + id + "\"}");
        NEMI_TEST_CHECK(client.lastFeedback() == id && asks("/v1/patches"));
        answer("[{\"feedback\":\"" + id + "\",\"status\":\"queued\",\"id\":\"" + kPatch + "\"}]");
        NEMI_TEST_CHECK(client.queued() == 1 && client.fetchProposal(frame(), kTick) && asks("/v1/patch"));
    }
    std::string proposal(std::string_view target) const {
        const std::string payload = "{\"code\":\"" + kModule + "\"}";
        agent_bridge::AuthenticatedProposal p;
        p.envelope.scope = client.scope(3);
        p.envelope.patchId = kPatch;
        p.envelope.tick = kTick;
        p.envelope.kind = livepatch::Kind::Logic;
        p.envelope.target = "code:door";
        p.feedback = client.lastFeedback();
        p.expires = uint64_t(std::time(nullptr)) + 60;
        p.payload.assign(payload.begin(), payload.end());
        p.options = {"preview", "relaunch"};
        const auto digest = pack::sha256(payload.data(), payload.size());
        p.envelope.payloadSha256 = pack::toHex(digest.data(), digest.size());
        const auto mac = meta::enc::hmacSha256(kToken, agent_bridge::proposalAuthMessage(p));
        return "{\"feedback_id\":\"" + p.feedback + "\",\"status\":\"proposal_only\",\"requires_local_approval\":true,\"envelope\":{\"scope\":{\"buildSha\":\"" NEMI_BRIDGE_BUILD
               "\",\"projectHash\":\"" NEMI_BRIDGE_PROJECT "\",\"sessionId\":\"" + kSession + "\",\"runtimeEpoch\":3},\"tick\":42,\"baseRevision\":0,\"patchId\":\"" + kPatch +
               "\",\"kind\":\"Logic\",\"target\":\"" + std::string(target) + "\",\"payloadSha256\":\"" + p.envelope.payloadSha256 + "\"},\"payload\":\"" + meta::enc::base64(payload) +
               "\",\"mac\":\"" + pack::toHex(mac.data(), mac.size()) + "\",\"expires\":" + std::to_string(p.expires) + ",\"options\":[\"preview\",\"relaunch\"],\"note\":\"a\\tdoor\"}";
    }
};
} // namespace

int main() {
    Device right;
    right.untilProposal();
    right.answer(right.proposal("code:door"));
    NEMI_TEST_CHECK(!right.client.proposalReady() && right.asks("/v1/module"));
    right.answer("{\"patch_id\":\"" + kPatch + "\",\"sha256\":\"" + kModule + "\",\"module\":\"QUI=\"}");
    NEMI_TEST_CHECK(right.staged == "door:AB" && right.client.proposalReady() && right.client.offers("relaunch") && right.client.proposalNote() == "a door");
    right.client.finishProposal(kPatch, "accepted", "preview");
    right.client.update(frame(), kTick);
    NEMI_TEST_CHECK(right.asks("/v1/receipt") && Json::parse(asked.body).getStr("option") == "preview");
    right.answer("{\"patch_id\":\"" + kPatch + "\",\"status\":\"accepted\"}");
    NEMI_TEST_CHECK(!right.client.receiptPending());

    Device other; // the target is not the one that was signed
    other.untilProposal();
    other.answer(other.proposal("code:window"));
    NEMI_TEST_CHECK(!other.client.proposalReady() && !other.client.busy() && other.staged.empty());
    NEMI_TEST_CHECK(other.client.fetchProposal(frame(), kTick));
    other.answer("{}", 401);
    NEMI_TEST_CHECK(other.client.takeAuthRejected() && !other.client.takeAuthRejected() && !other.client.hint().empty());
    NEMI_TEST_CHECK(!agent_bridge::DeviceClient::validOrigin("http://bridge.local") && !agent_bridge::DeviceClient::pairingCode("ABCD-2341"));
    std::puts("agent link: OK");
}
