#include <cstdint>
#include <cstddef>
#include <array>
namespace nemi::data{uint32_t crc32(const uint8_t* p,size_t n){static const auto t=[]{std::array<uint32_t,256> a{};for(uint32_t i=0;i<256;++i){uint32_t c=i;for(int k=0;k<8;++k)c=(c>>1)^((c&1)?0xedb88320u:0);a[i]=c;}return a;}();uint32_t c=~0u;for(size_t i=0;i<n;++i)c=t[(c^p[i])&255]^(c>>8);return ~c;}}
