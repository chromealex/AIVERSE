#pragma once
// Leaves, sprigs, grass and their pictures, written in Fledge: leaf.fdg, sprig.fdg, sprig_picture.fdg, grass_*.fdg, plant_macro.fdg,
// plant_far.fdg. The headers engine/world/TerraWeave{LeafForm,LeafSprig,SprigAtlas,GrassTuft,PlantMacro,PlantImpostor}.h are what other
// code uses; their types are the ones that Fledge reads and writes.
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace nemi::terraweave {
struct ArborMesh;
struct GrassTuftForm;
struct GrassTuftTier;
struct LeafForm;
struct LeafSprig;
struct PlantImpostor;
struct SprigAtlas;
struct SprigCell;
} // namespace nemi::terraweave

namespace nemi::fledge {
terraweave::LeafForm leafForm(std::string_view species);
float sprigSize(const terraweave::LeafSprig& sprig);
void paintSprig(terraweave::SprigAtlas& atlas, const terraweave::LeafSprig& sprig, const terraweave::SprigCell& cell, float widthCm, int samples);
void bleedSprigs(terraweave::SprigAtlas& atlas);

terraweave::ArborMesh sprigMesh(const terraweave::LeafSprig& sprig);
void paintLeafSheet(terraweave::SprigAtlas& out, const terraweave::LeafSprig& sprig, int firstRow, int lastRow);
void paintLeafMicro(terraweave::SprigAtlas& out, bool blade);
void paintBarkMicro(terraweave::SprigAtlas& out, float rough, uint64_t seed);
void paintPalmBark(terraweave::SprigAtlas& out, float sizeCm, int rings, uint64_t seed);
void colourBark(std::span<const uint8_t> tile, std::span<const float, 3> wood, std::span<uint8_t> colour, std::span<uint8_t> surface);

void photographPlant(terraweave::PlantImpostor& out, const terraweave::ArborMesh& mesh, const terraweave::SprigAtlas& sprigs, float bark, float cutoff, int samples, int firstRow, int lastRow);
void plantDirection(int i, int j, int n, std::span<float, 3> out);
void plantRight(std::span<const float, 3> direction, std::span<float, 3> out);

std::vector<terraweave::GrassTuftForm> grassTufts();
terraweave::GrassTuftTier grassTuftTier(int level);
terraweave::ArborMesh grassTuft(const terraweave::GrassTuftForm& form, uint64_t seed, const terraweave::GrassTuftTier& tier);
void paintGrass(terraweave::SprigAtlas& atlas, std::string_view broadLeaf, uint64_t seed, int samples, int firstRow, int lastRow);
} // namespace nemi::fledge
