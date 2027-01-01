#pragma once
// Edits of the fields of a world from an editor to a server, and the journal of the server: field_edits.fdg. The link, the world, the
// texts and the file are the caller's (engine/net/physis). The structs are laid out as there.
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge::edits {

// Text of a fault or an answer by its number in field_edits.fdg.
std::string words(int number);

struct Packet {
    uint64_t editor = 0, request = 0, revision = 0, planned = 0;
    int32_t kind = 0, result = 0;
    int32_t at = 0, size = 0;   // the command, or the text of an answer
    int32_t fault = 0;
    bool late = false;          // the fault counts only after the command was read
};
inline constexpr size_t kHead = 40;   // the most bytes of a packet in front of the command or the text
int write(const Packet& packet, std::span<uint8_t, kHead> out);   // how many of them, or -fault
Packet read(std::span<const uint8_t> bytes);

// The editor's side.
struct Desk {
    uint64_t editor = 0, next = 1, request = 0, probe = 0, sendAt = 0, probeAt = 0, revision = 0, found = 0, planned = 0;
    int32_t result = 0, status = 0, tries = 0, probes = 0;
    bool known = false, linked = false, sent = false, asks = false, checks = false, asked = false, held = false, settle = false;
};
enum class Text : int32_t { Stays, Take, None, Missing };   // what becomes of the text of the last answer
enum Send : int32_t { kProbe = 1, kQuery = 2, kEdit = 4 };
inline constexpr int kMissing = 33, kUnwritable = 34;
bool ask(Desk& desk);
int mayBegin(const Desk& desk, int player, int kind);       // 0 or the number of a fault
void begin(Desk& desk, uint64_t request, bool sent);
void link(Desk& desk, bool up);
void retry(Desk& desk);
Text heard(Desk& desk, const Packet& packet, std::string_view text, uint64_t nowMs);
int due(Desk& desk, uint64_t nowMs);                         // Send bits
void unsent(Desk& desk);

// The server's side.
struct Entry {
    uint64_t expected = 0, revision = 0, touched = 0, planned = 0, seen = 0;
    int32_t result = 0, text = 0;
};
Entry observe(const Entry& entry, bool has, uint64_t revision, uint64_t tick, bool same);
enum Fact : int32_t { kReads = 1, kRules = 2, kAsks = 4, kKnown = 8, kFits = 16, kWrites = 32, kSame = 64, kBusy = 128, kHealthy = 256 };
enum class Step : int32_t { Say, Stored, Requeue, Admit };
struct Answer {
    Step step = Step::Say;
    int32_t result = 0, text = 0;
};
Answer answer(int facts, int stored);
int room(std::span<const Entry> entries, uint64_t nowMs);    // the one to drop, or -1
int refused(std::string_view why);                           // the result of an edit that the world did not take

// The journal. Places are in the bytes that go with the rows.
struct Record {
    uint64_t editor = 0, request = 0, revision = 0, expected = 0, touched = 0, planned = 0, seen = 0;
    int32_t who = 0, whoSize = 0, frame = 0, frameSize = 0, text = 0, textSize = 0, fields = 0, many = 0, result = 0, fault = 0;
};
struct Field {
    int32_t id = 0, idSize = 0, print = 0, printSize = 0, kind = 0;
};
int journal(std::span<const Record> rows, std::span<const Field> fields, std::span<const uint8_t> texts, std::vector<uint8_t>& out);   // 0 or a fault
std::vector<Record> records(std::span<const uint8_t> bytes);   // the last one may be only a fault
std::vector<Field> fields(std::span<const uint8_t> bytes, int at, int many);

} // namespace nemi::fledge::edits
