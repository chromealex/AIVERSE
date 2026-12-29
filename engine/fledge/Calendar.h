#pragma once
// The clock of a world (days, weekdays, shifts of work, needs, errands) and the weather for its look. All of it follows from the tick or the time and from what the caller saved, so a pause, going back, saving and
// a replay give the same answers. The code is Fledge: daybook.fdg and showers.fdg.
//
// A day has 1440 minutes; `dayTicks` ticks of the simulation make one; tick 0 is `startMinute` of day 0, which is weekday `startWeekday` (0 is the first working day of the week). A shift with from > to runs over
// midnight and belongs to the day on which it begins.
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi {
class Random;
}

namespace nemi::fledge {

inline constexpr int kMinutesPerDay = 1440;

struct CalendarConfig {
    std::uint32_t dayTicks = 1440;   // simulation ticks per game day (>= 1)
    int startMinute = 8 * 60;        // minute of day 0 at tick 0
    int startWeekday = 0;            // weekday of day 0, 0..6
    int workDays = 5;                // working days at the start of each week, 0..7
};

struct CalendarTime {
    std::int64_t day = 0;     // game day since the start (can grow past a week)
    int minute = 0;           // 0..1439
    int weekday = 0;          // 0..6
    bool operator==(const CalendarTime&) const = default;
};

int calendarWeekday(std::int64_t day, int startWeekday = 0);
std::int64_t calendarAbsoluteMinute(std::uint64_t tick, const CalendarConfig& c); // since minute 0 of day 0
CalendarTime calendarAt(std::uint64_t tick, const CalendarConfig& c);
std::uint64_t calendarTickOf(std::int64_t absoluteMinute, const CalendarConfig& c); // the first tick at which the clock shows it

struct WorkShift {
    int from = 9 * 60, to = 17 * 60;   // minutes of day; from > to: over midnight
    bool operator==(const WorkShift&) const = default;
};
bool overnight(const WorkShift& s);
int shiftLength(const WorkShift& s);
// After midnight, before the end of a shift over midnight, it is still the shift of the day before.
std::int64_t shiftDay(std::int64_t day, int minute, const WorkShift& s);
// A fixed week works its first `workDays` days. With `rotating` the days off are different for each person, so that shops and services are open every day.
bool workDay(std::int64_t day, std::int64_t person, bool rotating, const CalendarConfig& c = {});
bool onShift(std::int64_t day, int minute, const WorkShift& s, std::int64_t person, bool rotating, const CalendarConfig& c = {});
// 0 on a shift, -1 if there is none within `horizonDays`.
std::int64_t minutesUntilShift(std::int64_t day, int minute, const WorkShift& s, std::int64_t person, bool rotating,
                               const CalendarConfig& c = {}, int horizonDays = 8);

// Waking hours. Day people are up from `wake` to `sleep`; after an overnight shift a person sleeps until
// `restAfterNight` minutes past its end, then stays up until `sleep`.
struct DayRhythm {
    int wake = 8 * 60, sleep = 22 * 60, restAfterNight = 6 * 60;
};
int awakeMinutesLeft(int minute, const WorkShift& s, const DayRhythm& r = {}); // 0 while asleep

// How urgent a need is, in thousandths of its period since it was met, up to `cap`. Only the minute when it was met has to be saved.
int needUrgency(std::int64_t nowMinute, std::int64_t satisfiedMinute, std::int64_t periodMinutes, int cap = 2000);
// The most urgent need, the first one of equal ones; -1 if all are below `threshold`.
int mostUrgent(std::span<const int> urgency, int threshold = 0);

// Daily errands: once a day, one in `oneIn` people is drawn with a due minute in [from, to]; past due minutes of
// today are skipped. `rng` is the simulation's (below(n), range(lo, hiInclusive)); the draw order is the
// population order, so the result depends only on the RNG state and the population size.
struct DailyErrand {
    std::int64_t person = 0;
    int due = 0;               // minute of the day
    bool started = false;
    bool operator==(const DailyErrand&) const = default;
};
struct DailyErrandConfig {
    int oneIn = 6;               // chance 1 / oneIn per person and day (>= 1)
    int from = 8 * 60, to = 19 * 60;
    int maxPerDay = 24;          // started errands per day
    int maxActive = 4;           // running at the same time
};
struct DailyErrands {   // save all of it (NativeState / components)
    std::int64_t day = -1;
    int startedToday = 0;
    std::vector<DailyErrand> pending;
    bool operator==(const DailyErrands&) const = default;
};
// Does nothing if the errands of this day are drawn already.
void planDailyErrands(DailyErrands& d, std::int64_t day, int minute, std::size_t population, const DailyErrandConfig& c, Random& rng);
// The errands that may start now. The caller tries each one (the person may be busy) and calls markStarted for those that began.
std::vector<std::size_t> dueErrands(const DailyErrands& d, int minute, int active, const DailyErrandConfig& c);
void markStarted(DailyErrands& d, std::size_t index);
void markSkipped(DailyErrands& d, std::size_t index); // given up: it does not come again today

// Weather for the look of a world only: never let the rules of a game depend on it.
struct WeatherTimelineConfig {
    std::uint32_t seed = 0;
    double slot = 3600;                                 // seconds per slot: at most one shower and one gust each
    double rainOffset = 600, rainJitter = 1200;         // shower start inside its slot: offset + [0, jitter)
    double rainDuration = 90, rainDurationJitter = 91;  // seconds: duration + [0, jitter)
    double fadeIn = 12, fadeOut = 18;                   // envelope of a shower or a gust
    double gustOffset = 2500, gustJitter = 400, gustDuration = 100, gustDurationJitter = 61;
    double wetRise = 45, puddleRise = 80;               // seconds of rain to soak the ground / fill puddles
    double wetDry = 720, puddleDry = 900;               // seconds to dry after the rain
    bool openWet = true;                                // the world starts just after a shower
    float windFromRain = 0.65f;                         // rain brings at least this much wind
    float rainChance = 1.0f;                            // share of slots with a shower (0..1)
};

struct WeatherSample {
    float rain = 0, wind = 0, wet = 0, puddles = 0;     // 0..1
};

bool weatherShowerIn(std::int64_t slot, const WeatherTimelineConfig& c = {});
double weatherShowerStart(std::int64_t slot, const WeatherTimelineConfig& c = {});
double weatherShowerDuration(std::int64_t slot, const WeatherTimelineConfig& c = {});
WeatherSample weatherAt(double seconds, const WeatherTimelineConfig& c = {});
// Where the day is, 0 to 1 from midnight, for the sun and the sky.
double weatherDayPhase(std::uint64_t tick, std::uint32_t dayTicks, int startMinute);

} // namespace nemi::fledge
