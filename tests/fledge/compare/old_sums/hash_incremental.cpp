// Reference for tests/fledge/modules/hash_incremental_test.fdg.
#include "engine/core/Hash.h"
#include <iostream>

using namespace nemi;
static void run(Hasher& h) {
    h.label("prefix");
    h.i32(-3);
    h.u32(0x80000000u);
    std::cout << h.sectioning() << ' ' << h.value() << '\n';
    h.section("body",~uint64_t(0),0);
    h.label("speed");
    h.fx(Fixed::fromRaw(-3));
    h.fx(FloatReal::fromDouble(-0.0));
    h.section("ignore",0,301);
    h.v3(Vec3{Real::fromInt(1),Real::fromInt(-2),Real::fromRatio(3,2)});
    h.str(std::string_view("a\0z",3));
    const uint8_t bytes[]={1,0,254};
    h.bytes(bytes,3);
    std::cout << h.value() << ' ';
    h.finishSections();
    h.finishSections();
    std::cout << h.value() << '\n';
    h.bytes(bytes,0);
    h.section("empty",0,300);
    h.section("last",8);
    h.u64(~uint64_t(0));
    h.label("speed");
    h.i64(INT64_MIN);
    h.finishSections();
    h.label("prefix");
    h.u32(4);
    h.finishSections();
    std::cout << h.value() << '\n';
}
int main() {
    Hasher ordinary;
    run(ordinary);
    HashSections s;
    s.captureValues=true;
    s.detail=300;
    Hasher h(s);
    run(h);
    for(const auto& part:s.entries) {
        std::cout << part.name << ' ' << int(part.level) << ' ' << part.hash << ' ' << part.values.size() << '\n';
        for(const auto& v:part.values)
            std::cout << v.kind << ' ' << v.label << ' ' << v.bits << ' ' << std::bit_cast<uint64_t>(v.num) << '\n';
    }
    HashSections full;
    full.captureValues=true;
    full.labels.resize(65535);
    full.labels[42]="existing";
    Hasher limited(full);
    limited.label("existing");
    limited.label("overflow");
    limited.i32(1);
    limited.finishSections();
    std::cout << full.labels.size() << ' ' << full.entries[0].values[0].label << '\n';
}
