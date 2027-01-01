#include "FieldEdits.h"
#include "Call.h"

namespace nemi::fledge::edits {
using namespace detail;

static_assert(sizeof(Packet) == sizeof(EditPacket) && offsetof(Packet, late) == offsetof(EditPacket, late));
static_assert(sizeof(Desk) == sizeof(EditDesk) && offsetof(Desk, planned) == offsetof(EditDesk, planned) && offsetof(Desk, settle) == offsetof(EditDesk, settle));
static_assert(sizeof(Entry) == sizeof(EditEntry) && offsetof(Entry, text) == offsetof(EditEntry, text));
static_assert(sizeof(Record) == sizeof(EditRecord) && offsetof(Record, fault) == offsetof(EditRecord, fault));
static_assert(sizeof(Field) == sizeof(EditField) && offsetof(Field, kind) == offsetof(EditField, kind));

namespace {
Items one(Desk& desk) { return items(std::span(&desk, 1)); }
} // namespace

std::string words(int number) {
    const ThreadMemory memory;
    return text(nemi_fdg_edit_words(number));
}

int write(const Packet& packet, std::span<uint8_t, kHead> out) { return nemi_fdg_edit_packet_write(value(packet), items(out)); }

Packet read(std::span<const uint8_t> bytes) {
    const EditPacket p = nemi_fdg_edit_packet_read(items(bytes));
    return value(p);
}

bool ask(Desk& desk) { return nemi_fdg_edit_ask(one(desk)); }
int mayBegin(const Desk& desk, int player, int kind) { return nemi_fdg_edit_may_begin(value(desk), player, kind); }
void begin(Desk& desk, uint64_t request, bool sent) { nemi_fdg_edit_begin(one(desk), request, sent); }
void link(Desk& desk, bool up) { nemi_fdg_edit_link(one(desk), up); }
void retry(Desk& desk) { nemi_fdg_edit_retry(one(desk)); }
Text heard(Desk& desk, const Packet& packet, std::string_view text, uint64_t nowMs) {
    const SmallMemory memory;
    return Text(nemi_fdg_edit_heard(one(desk), value(packet), given(text), nowMs));
}
int due(Desk& desk, uint64_t nowMs) { return nemi_fdg_edit_due(one(desk), nowMs); }
void unsent(Desk& desk) { nemi_fdg_edit_unsent(one(desk)); }

Entry observe(const Entry& entry, bool has, uint64_t revision, uint64_t tick, bool same) {
    const EditEntry e = nemi_fdg_edit_observe(value(entry), has, revision, tick, same);
    return value(e);
}
Answer answer(int facts, int stored) {
    const EditAnswer a = nemi_fdg_edit_answer(facts, stored);
    return {Step(a.step), a.result, a.text};
}
int room(std::span<const Entry> entries, uint64_t nowMs) { return nemi_fdg_edit_room(items(entries), nowMs); }
int refused(std::string_view why) {
    const SmallMemory memory;
    return nemi_fdg_edit_refused(given(why));
}

int journal(std::span<const Record> rows, std::span<const Field> fields, std::span<const uint8_t> texts, std::vector<uint8_t>& out) {
    const ThreadMemory memory;
    const auto bytes = nemi_fdg_edit_journal(items(rows), items(fields), items(texts));
    if (bytes.len == 1) return bytes.ptr[0];
    out.assign(bytes.ptr, bytes.ptr + bytes.len);
    return 0;
}

std::vector<Record> records(std::span<const uint8_t> bytes) {
    const ThreadMemory memory;
    return copiedAs<Record>(nemi_fdg_edit_records(items(bytes)));
}

std::vector<Field> fields(std::span<const uint8_t> bytes, int at, int many) {
    const ThreadMemory memory;
    return copiedAs<Field>(nemi_fdg_edit_fields(items(bytes), at, many));
}

} // namespace nemi::fledge::edits
