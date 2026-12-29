#include "UiControls.h"
#include "apps/editor/fledge/UiKit.h"
#include <stdexcept>

// Bounded offline authoring of individual UI assets: apps/editor/fledge/ui_controls.fdg.
namespace nemi::art2d::controls {
namespace {
branding::Image image(fledge::UiPicture&& from) {
    branding::Image out;
    out.width = from.w;
    out.height = from.h;
    out.rgba = std::move(from.px);
    return out;
}
fledge::Paint paint(branding::Color c) { return {c.r, c.g, c.b, c.a}; }
fledge::Pixels pixels(const branding::Image& p) { return {p.rgba, p.width, p.height}; }
} // namespace

void compose(UiSheet& sheet, const Sources& from, const Json& options, int scale) {
    JsonRows asked;
    asked.add(options);
    fledge::UiComponent made;
    try {
        made = fledge::uiComponent(asked, {pixels(from.frame), pixels(from.button), paint(from.accent), paint(from.base), paint(from.trim),
                                           from.illustrated, from.flat}, scale);
    } catch (const std::runtime_error& e) {
        throw std::invalid_argument(e.what());
    }
    const Json document = Json::parse(made.document);
    if (document["parts"].size() < made.parts.size()) {
        sheet.patch = image(std::move(made.parts.back()));
        made.parts.pop_back();
        sheet.manifest.set("patch", Json::string("patch.png"));
    }
    sheet.image = image(std::move(made.image));
    for (auto& part : made.parts) sheet.parts.push_back(image(std::move(part)));
    sheet.rcss = std::move(made.styles);
    sheet.manifest.set("component", options);
    sheet.manifest.set("width", Json::number(int64_t(sheet.image.width)));
    sheet.manifest.set("height", Json::number(int64_t(sheet.image.height)));
    for (const char* key : {"sprites", "parts"}) sheet.manifest.set(key, document[key]);
}
} // namespace nemi::art2d::controls
