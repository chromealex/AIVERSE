#include "apps/client/MatchFiles.h"
#include "tests/AlwaysCheck.h"
#include <chrono>

int main() {
    using namespace nemi;
    using namespace nemi::client;
    namespace fs = std::filesystem;
    const auto root = fs::current_path() /
        ("pulse-match-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    NEMI_TEST_CHECK(fs::create_directory(root));
    struct Cleanup {
        fs::path root;
        ~Cleanup() { std::error_code ec; fs::remove_all(root, ec); }
    } cleanup{root};
    MatchFile match, loaded;
    match.replay.module = "game";
    match.replay.seed = match.seed = 7;
    match.replay.mapPath = match.map = "maps/valley.json";
    match.replay.endTick = 42;
    match.setup = "{}";
    const auto native = root / "match.rpl";
    const auto slot = root / "match.avreplay";
    std::string error;
    NEMI_TEST_CHECK(match.replay.save(native.string()));
    const auto bytes = match.replay.encode();
    const auto digest = pack::sha256(bytes.data(), bytes.size());
    const auto pin = pack::toHex(digest.data(), digest.size());
    match.replay.endTick = 43;
    NEMI_TEST_CHECK(MatchFiles::write(root, "match", true, match, error));
    NEMI_TEST_CHECK(MatchFiles::readLocalReplay(native, pin.c_str(), loaded, error));
    NEMI_TEST_CHECK(loaded.nativeReplay && loaded.replay.playableHere() && loaded.replay.endTick == 42);
    NEMI_TEST_CHECK(!MatchFiles::readLocalReplay(slot, pin.c_str(), loaded, error));
    NEMI_TEST_CHECK(MatchFiles::readLocalReplay(slot, nullptr, loaded, error));
    NEMI_TEST_CHECK(!loaded.nativeReplay && loaded.replay.endTick == 43);
    NEMI_TEST_CHECK(MatchFiles::read(root, "match", true, loaded, error) && !loaded.nativeReplay);
    NEMI_TEST_CHECK(MatchFiles::read(root, "match.rpl", true, loaded, error) && loaded.nativeReplay);
    fs::copy_file(slot, root / "match.rpl.avreplay");
    NEMI_TEST_CHECK(!MatchFiles::readLocalReplay(root / "match.rpl.avreplay", nullptr, loaded, error));
    NEMI_TEST_CHECK(!MatchFiles::readLocalReplay(native.filename(), nullptr, loaded, error));
    std::error_code ec;
    fs::create_symlink(native, root / "alias.rpl", ec);
    if (!ec) NEMI_TEST_CHECK(!MatchFiles::readLocalReplay(root / "alias.rpl", nullptr, loaded, error));
    std::ofstream(native, std::ios::binary | std::ios::app) << "extra";
    NEMI_TEST_CHECK(!MatchFiles::readLocalReplay(native, pin.c_str(), loaded, error));
    match.simulation = "RTSV";
    match.simulation.resize(32);
    match.simulation[4] = 17;
    NEMI_TEST_CHECK(MatchFiles::write(root, "legacy", false, match, error));
    NEMI_TEST_CHECK(!MatchFiles::read(root, "legacy", false, loaded, error));
    NEMI_TEST_CHECK(error.find("4.x") != std::string::npos && loaded.nativeReplay);
    match.replay.version = 2;
    NEMI_TEST_CHECK(MatchFiles::write(root, "legacy", true, match, error));
    NEMI_TEST_CHECK(!MatchFiles::read(root, "legacy", true, loaded, error));
    NEMI_TEST_CHECK(error.find("4.x") != std::string::npos && loaded.nativeReplay);
    return 0;
}
