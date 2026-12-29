#pragma once
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>
extern long g_ticks;
namespace std::chrono{struct fake_clock{using duration=std::chrono::nanoseconds;using rep=duration::rep;using period=duration::period;using time_point=std::chrono::time_point<fake_clock>;static constexpr bool is_steady=true;static time_point now(){return time_point(duration(g_ticks*15625000L));}};}
#define steady_clock fake_clock
