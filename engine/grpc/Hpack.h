// HPACK (RFC 7541) header compression for the HTTP/2 transport and the in-process test server. The code is Fledge
// (engine/fledge/hpack.fdg).
// Decoder: full (static + dynamic table, Huffman, size updates). Encoder: static-table indexing
// plus literals without indexing, so it never depends on the peer's table state.
#pragma once
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::grpc::hpack {

using Header = std::pair<std::string, std::string>;
using HeaderList = std::vector<Header>;

class Decoder {
  public:
    // Limit announced in our SETTINGS_HEADER_TABLE_SIZE.
    explicit Decoder(uint32_t maxTableSize = 4096);
    // Decodes one complete header block. False = COMPRESSION_ERROR (connection must be closed).
    bool decode(std::string_view block, HeaderList &out, size_t maxListBytes = 256 * 1024);

  private:
    // Laid out as in hpack.fdg, which changes them in place.
    struct Table {
        int32_t allowed = 0, most = 0, size = 0, first = 0, last = 0;
        bool broken = false;
    };
    struct Kept {
        int32_t at = 0, name = 0, value = 0;
    };
    Table table_;
    std::vector<Kept> kept_;
    std::vector<uint8_t> bytes_;
};

class Encoder {
  public:
    void encode(const HeaderList &headers, std::string &out) const;
};

// Exposed for tests.
bool huffmanDecode(std::string_view in, std::string &out);
void huffmanEncode(std::string_view in, std::string &out);
size_t huffmanLength(std::string_view in);

} // namespace nemi::grpc::hpack
