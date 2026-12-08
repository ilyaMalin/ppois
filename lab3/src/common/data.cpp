#include "data.hpp"

using namespace std::chrono;

data::data()
{
    updateCurrentTime();
}

void data::updateCurrentTime()
{
    auto now = current_zone()->to_local(system_clock::now());
    auto daysPart = floor<days>(now);
    year_month_day ymd{daysPart};
    date = ymd.month() / ymd.day();
    timeOfDay = hh_mm_ss<minutes>{floor<minutes>(now - daysPart)};
}

month_day data::getCurrentDate() const
{
    return date;
}

hh_mm_ss<minutes> data::getCurrentTime() const
{
    return timeOfDay;
}

void data::startTimer()
{
    updateCurrentTime();
    timeInFlying = steady_clock::now();
}

seconds data::endTimer()
{
    auto timerEnd = steady_clock::now();
    lastFlightDuration = duration_cast<seconds>(timerEnd - timeInFlying);
    return lastFlightDuration;
}

hh_mm_ss<seconds> data::getTimeInFlying() const
{
    auto now = steady_clock::now();
    auto elapsed = duration_cast<seconds>(now - timeInFlying);
    return hh_mm_ss<seconds>{elapsed};
}

std::ostream &operator<<(std::ostream &os, const data &time)
{
    os << time.date << ' ' << time.timeOfDay;
    return os;
}