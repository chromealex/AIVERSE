#include "Hpack.h"
#include "engine/fledge/Call.h"

namespace nemi::grpc::hpack {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T &x) { return {&x, 1, sizeof(T)}; }
Items bytesOf(std::string &s, size_t from) { return {s.data() + from, s.size() - from, 1}; }
} // namespace

bool huffmanDecode(std::string_view in, std::string &out) {
    bool good = false;
    const SmallMemory memory;
    out += text(nemi_fdg_hpack_plain(given(in), one(good)));
    return good;
}

size_t huffmanLength(std::string_view in) { return size_t(nemi_fdg_hpack_size(given(in))); }

void huffmanEncode(std::string_view in, std::string &out) {
    const size_t from = out.size();
    out.resize(from + huffmanLength(in));
    nemi_fdg_hpack_code(given(in), bytesOf(out, from));
}

Decoder::Decoder(uint32_t maxTableSize) : kept_(maxTableSize / 32 * 2 + 1), bytes_(size_t(maxTableSize) * 2) {
    table_.allowed = table_.most = int32_t(maxTableSize);
}

bool Decoder::decode(std::string_view block, HeaderList &out, size_t maxListBytes) {
    const SmallMemory memory;
    const auto list = nemi_fdg_hpack_read(one(table_), items(std::span(kept_)), items(std::span(bytes_)), given(block),
                                          int32_t(std::min(maxListBytes, kMost)));
    out.reserve(out.size() + size_t(list.len / 2));
    for (int64_t i = 0; i + 1 < list.len; i += 2)
        out.emplace_back(text(list.ptr[i]), text(list.ptr[i + 1]));
    return !table_.broken;
}

void Encoder::encode(const HeaderList &headers, std::string &out) const {
    std::vector<fl_str> list;
    list.reserve(headers.size() * 2);
    size_t room = 0;
    for (const auto &[name, value] : headers) {
        list.push_back(given(name));
        list.push_back(given(value));
        room += name.size() + value.size() + 11;
    }
    const size_t from = out.size();
    out.resize(from + room);
    const int n = nemi_fdg_hpack_write({list.data(), int64_t(list.size())}, bytesOf(out, from));
    out.resize(from + size_t(n));
}

} // namespace nemi::grpc::hpack
