#pragma once
#include <string>
#include <chrono>

class ProgressBar {
public:
    ProgressBar(const std::string& taskName = "");
    void update(uint64_t current, uint64_t total);
    void finish();

private:
    std::string m_taskName;
    std::chrono::steady_clock::time_point m_startTime;
    int m_lastPercentage;

    std::string formatSpeed(double bytesPerSecond);
    std::string formatTime(uint64_t seconds);
};