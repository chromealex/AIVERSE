// The ZIP of the pages that give files (zip_store.fdg) is the one that C++ wrote, byte for byte.
#include "engine/fledge/Call.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <random>

using namespace nemi::fledge::detail;

namespace {
uint32_t sum(const std::string& s) { // CRC-32 bit by bit
    uint32_t c = ~0u;
    for (const char one : s) {
        c ^= uint8_t(one);
        for (int i = 0; i < 8; ++i) c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0);
    }
    return ~c;
}
void put(std::string& to, uint32_t n, int size) {
    for (int i = 0; i < size; ++i) to.push_back(char(n >> 8 * i));
}
std::string made(const std::vector<std::string>& names, const std::vector<std::string>& files) {
    std::string zip, directory;
    for (size_t i = 0; i < names.size(); ++i) {
        const auto place = uint32_t(zip.size());
        put(zip, 0x04034b50, 4);
        put(directory, 0x02014b50, 4);
        put(directory, 20, 2);
        for (auto* to : {&zip, &directory}) {
            put(*to, 20, 2), put(*to, 0, 6), put(*to, 33, 2), put(*to, sum(files[i]), 4);
            put(*to, uint32_t(files[i].size()), 4), put(*to, uint32_t(files[i].size()), 4), put(*to, uint32_t(names[i].size()), 2), put(*to, 0, 2);
        }
        zip += names[i] + files[i];
        directory.append(10, '\0');
        put(directory, place, 4);
        directory += names[i];
    }
    const auto place = uint32_t(zip.size());
    zip += directory;
    put(zip, 0x06054b50, 4), put(zip, 0, 4), put(zip, uint32_t(names.size()), 2), put(zip, uint32_t(names.size()), 2);
    put(zip, uint32_t(directory.size()), 4), put(zip, place, 4), put(zip, 0, 2);
    return zip;
}
} // namespace

int main(int argc, char** argv) {
    std::mt19937 dice(9);
    std::string last;
    for (int round = 0; round < 300; ++round) {
        std::vector<std::string> names, files;
        std::string data;
        std::vector<int32_t> sizes;
        for (int i = int(dice() % 6); i >= 0; --i) {
            names.push_back("part-" + std::to_string(i) + ".png");
            std::string file(dice() % 900, 0);
            for (auto& c : file) c = char(dice());
            data += file;
            sizes.push_back(int32_t(file.size()));
            files.push_back(std::move(file));
        }
        const ThreadMemory memory;
        const auto zip = nemi_fdg_zip_pack(GivenTexts(names), items(std::span(reinterpret_cast<const uint8_t*>(data.data()), data.size())), items(std::span(sizes)));
        last.assign(reinterpret_cast<const char*>(zip.ptr), size_t(zip.len));
        NEMI_TEST_CHECK(last == made(names, files));
    }
    if (argc > 1) { // for another program that reads it
        std::FILE* out = std::fopen(argv[1], "wb");
        NEMI_TEST_CHECK(out && std::fwrite(last.data(), 1, last.size(), out) == last.size());
        std::fclose(out);
    }
    std::puts("ok");
}
