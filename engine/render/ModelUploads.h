#pragma once
// Models and their pictures on their way to the graphics card. The code is engine/fledge/image_upload.fdg and model_upload.fdg;
// engine/render/fledge/Uploads.cpp calls it and keeps what belongs to the C++ objects.
#include "engine/render/Model.h"
#include <span>
#include <vector>

namespace nemi::render {

// Makes the texture of a picture, unless it has one: `img.tex` stays invalid if the card refuses.
void uploadImage(gfx::Device& dev, Image& img);

// Whether the moves of all faces are there, as many as the parts say, and shared only by parts with the same vertices.
bool modelFacesGood(const Model& m);
// The moves of all faces in one texture. False if they are too many or the card refuses: the model keeps them.
bool uploadFaces(gfx::Device& dev, Model& m);

struct ModelImageUse {
    uint8_t threshold = 0;   // alpha from which a pixel counts in smaller copies, 0 where it does not matter
    bool clicks = false;     // its pixels stay in memory for clicks
    bool holes = false;      // rays go through its holes
    bool heights = false;    // rays meet its heights
};
using ModelImageUses = std::vector<ModelImageUse>;
ModelImageUses modelImageUses(const Model& m, bool forClicks);

// How much of the heights of a model may stay in memory for rays.
class ModelHeightRoom {
public:
    explicit ModelHeightRoom(const Model& m);
    bool take(const Image& img);

private:
    int64_t bytes_ = 0;
    int pictures_ = 0;
};

// The place for a picture that comes later: a free one that nobody has taken, else behind the `count` ones and those that wait.
size_t modelImagePlace(size_t count, std::span<const int> free, std::span<const int> taken);
// How many pictures there are when those that wait have come; -1 if there would be a gap.
int modelImagesAfter(size_t count, std::span<const int> taken);

} // namespace nemi::render
