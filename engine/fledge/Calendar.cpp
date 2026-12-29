#include "Calendar.h"
#include "RandomCall.h"
#include <limits>

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(DailyErrand) == sizeof(DayErrand) && offsetof(DailyErrand, started) == offsetof(DayErrand, started));

namespace {

DayClock clock(const CalendarConfig& c) {
    DayClock out{};
    out.ticks = c.dayTicks;
    out.start = c.startMinute;
    out.first = c.startWeekday;
    out.days = c.workDays;
    return out;
}

DayShift shift(const WorkShift& s) {
    DayShift out{};
    out.from = s.from;
    out.to = s.to;
    return out;
}

ShowerRules rules(const WeatherTimelineConfig& c) {
    ShowerRules out{};
    out.slot = c.slot;
    out.rain_from = c.rainOffset;
    out.rain_spread = c.rainJitter;
    out.rain_time = c.rainDuration;
    out.rain_more = c.rainDurationJitter;
    out.fade_in = c.fadeIn;
    out.fade_out = c.fadeOut;
    out.gust_from = c.gustOffset;
    out.gust_spread = c.gustJitter;
    out.gust_time = c.gustDuration;
    out.gust_more = c.gustDurationJitter;
    out.soak = c.wetRise;
    out.fill = c.puddleRise;
    out.dry = c.wetDry;
    out.drain = c.puddleDry;
    out.seed = c.seed;
    out.wind = c.windFromRain;
    out.chance = c.rainChance;
    out.wet = c.openWet;
    return out;
}

} // namespace

int calendarWeekday(std::int64_t day, int startWeekday) { return nemi_fdg_day_weekday(day, startWeekday); }

std::int64_t calendarAbsoluteMinute(std::uint64_t tick, const CalendarConfig& c) { return nemi_fdg_day_minutes(tick, clock(c)); }

CalendarTime calendarAt(std::uint64_t tick, const CalendarConfig& c) {
    int64_t out[3]{};
    nemi_fdg_day_at(tick, clock(c), items(std::span(out)));
    return {out[0], int(out[1]), int(out[2])};
}

std::uint64_t calendarTickOf(std::int64_t absoluteMinute, const CalendarConfig& c) {
    return nemi_fdg_day_tick_of(absoluteMinute, clock(c));
}

bool overnight(const WorkShift& s) { return nemi_fdg_day_overnight(shift(s)); }
int shiftLength(const WorkShift& s) { return nemi_fdg_day_length(shift(s)); }

std::int64_t shiftDay(std::int64_t day, int minute, const WorkShift& s) { return nemi_fdg_day_of_shift(day, minute, shift(s)); }

bool workDay(std::int64_t day, std::int64_t person, bool rotating, const CalendarConfig& c) {
    return nemi_fdg_day_works(day, person, rotating, clock(c));
}

bool onShift(std::int64_t day, int minute, const WorkShift& s, std::int64_t person, bool rotating, const CalendarConfig& c) {
    return nemi_fdg_day_on_shift(day, minute, shift(s), person, rotating, clock(c));
}

std::int64_t minutesUntilShift(std::int64_t day, int minute, const WorkShift& s, std::int64_t person, bool rotating,
                               const CalendarConfig& c, int horizonDays) {
    return nemi_fdg_day_until_shift(day, minute, shift(s), person, rotating, clock(c), horizonDays);
}

int awakeMinutesLeft(int minute, const WorkShift& s, const DayRhythm& r) {
    return nemi_fdg_day_awake(minute, shift(s), r.wake, r.sleep, r.restAfterNight);
}

int needUrgency(std::int64_t nowMinute, std::int64_t satisfiedMinute, std::int64_t periodMinutes, int cap) {
    return nemi_fdg_day_need(nowMinute, satisfiedMinute, periodMinutes, cap);
}

int mostUrgent(std::span<const int> urgency, int threshold) { return nemi_fdg_day_most(items(urgency), threshold); }

void planDailyErrands(DailyErrands& d, std::int64_t day, int minute, std::size_t population, const DailyErrandConfig& c, Random& rng) {
    if (d.day == day) return;
    const ThreadMemory memory;
    Stream chance(rng);
    d.day = day;
    d.startedToday = 0;
    d.pending = copiedAs<DailyErrand>(nemi_fdg_day_draw(Items(chance), minute, int64_t(population), c.oneIn, c.from, c.to));
}

std::vector<std::size_t> dueErrands(const DailyErrands& d, int minute, int active, const DailyErrandConfig& c) {
    const ThreadMemory memory;
    const auto out = nemi_fdg_day_ready(items(std::span(d.pending)), minute, active, d.startedToday, c.maxPerDay, c.maxActive);
    return {out.ptr, out.ptr + out.len};
}

void markStarted(DailyErrands& d, std::size_t index) {
    if (index >= d.pending.size() || d.pending[index].started) return;
    d.pending[index].started = true;
    ++d.startedToday;
}

void markSkipped(DailyErrands& d, std::size_t index) {
    if (index < d.pending.size()) d.pending[index].started = true;
}

bool weatherShowerIn(std::int64_t slot, const WeatherTimelineConfig& c) { return nemi_fdg_shower_rains(slot, rules(c)); }
double weatherShowerStart(std::int64_t slot, const WeatherTimelineConfig& c) { return nemi_fdg_shower_begins(slot, rules(c)); }
double weatherShowerDuration(std::int64_t slot, const WeatherTimelineConfig& c) { return nemi_fdg_shower_lasts(slot, rules(c)); }

WeatherSample weatherAt(double seconds, const WeatherTimelineConfig& c) {
    const ShowerNow now = nemi_fdg_shower_at(seconds, rules(c));
    return {now.rain, now.wind, now.wet, now.puddles};
}

double weatherDayPhase(std::uint64_t tick, std::uint32_t dayTicks, int startMinute) {
    return nemi_fdg_shower_phase(tick, dayTicks, startMinute);
}

} // namespace nemi::fledge
