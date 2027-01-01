#include "TimeSeries.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::string timeSeriesPreview(std::string_view recording) {
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_time_series_preview(given(recording), &out));
    return text(out);
}

} // namespace nemi::fledge
