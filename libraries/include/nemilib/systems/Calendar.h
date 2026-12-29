#pragma once
#include "engine/fledge/Calendar.h"

namespace nemi::lib::systems {
using fledge::CalendarConfig;
using fledge::CalendarTime;
using fledge::DailyErrand;
using fledge::DailyErrandConfig;
using fledge::DailyErrands;
using fledge::DayRhythm;
using fledge::WorkShift;
using fledge::awakeMinutesLeft;
using fledge::calendarAbsoluteMinute;
using fledge::calendarAt;
using fledge::calendarTickOf;
using fledge::calendarWeekday;
using fledge::dueErrands;
using fledge::kMinutesPerDay;
using fledge::markSkipped;
using fledge::markStarted;
using fledge::minutesUntilShift;
using fledge::mostUrgent;
using fledge::needUrgency;
using fledge::onShift;
using fledge::overnight;
using fledge::planDailyErrands;
using fledge::shiftDay;
using fledge::shiftLength;
using fledge::workDay;
} // namespace nemi::lib::systems
