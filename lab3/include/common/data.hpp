#ifndef DATA_HPP

#define DATA_HPP
#include <chrono>

class data
{
private:
    std::chrono::month_day date{};
    std::chrono::hh_mm_ss<std::chrono::minutes> timeOfDay{};
    std::chrono::steady_clock::time_point timeInFlying{};

public:
    data();
    std::chrono::month_day getCorrentTime() const;
    std::chrono::hh_mm_ss<std::chrono::minutes> getCurrentTime() const;
    void updateCurrentTime();
    std::chrono::hh_mm_ss<std::chrono::seconds> getTimeInFlying() const;
    void startTimer();
    void endTimer();
    friend std::ostream &operator<<(std::ostream &, const data &);
};

#endif