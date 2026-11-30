#include "data.hpp"

data::data()
{
    updateCurrentTime();
}

void data::updateCurrentTime()
{
    using namespace std::chrono;

    auto now = current_zone()->to_local(system_clock::now());
    auto daysPart = floor<days>(now);

    year_month_day ymd{daysPart};
    date = ymd.month() / ymd.day();

    timeOfDay = hh_mm_ss{floor<minutes>(now - daysPart)};
}

std::chrono::month_day data::getCorrentTime() const
{
    return this->date;
}

std::chrono::hh_mm_ss<std::chrono::minutes> data::getCurrentTime() const
{
    return this->timeOfDay;
}

void data::startTimer()
{
    updateCurrentTime();
    timeInFlying = std::chrono::steady_clock::now();
}

void data::endTimer()
{
    auto timerEnd = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(timerEnd - timeInFlying);
}

std::chrono::hh_mm_ss<std::chrono::seconds> data::getTimeInFlying() const
{
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - timeInFlying);
    return std::chrono::hh_mm_ss<std::chrono::seconds>{elapsed};
}

std::ostream &operator<<(std::ostream &os, const data &time)
{
    os << time.date << ' ' << time.timeOfDay;
    return os;
}