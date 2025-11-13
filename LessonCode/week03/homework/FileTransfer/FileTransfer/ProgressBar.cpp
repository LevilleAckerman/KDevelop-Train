#include "ProgressBar.h"
#include <iostream>
#include <iomanip>

ProgressBar::ProgressBar(const std::string& taskName)
    : m_taskName(taskName), m_lastPercentage(-1) {
    m_startTime = std::chrono::steady_clock::now();
}

void ProgressBar::update(uint64_t current, uint64_t total) {
    if (total == 0) return;

    int percentage = static_cast<int>((current * 100) / total);
    if (percentage == m_lastPercentage) return;

    m_lastPercentage = percentage;

    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - m_startTime).count();

    if (elapsed > 0) {
        double speed = static_cast<double>(current) / elapsed;
        uint64_t remaining = (total - current) / speed;

        std::cout << "\r" << m_taskName << " [";
        int pos = 50 * percentage / 100;
        for (int i = 0; i < 50; ++i) {
            if (i < pos) std::cout << "=";
            else if (i == pos) std::cout << ">";
            else std::cout << " ";
        }
        std::cout << "] " << percentage << "% "
            << "(" << (current / (1024 * 1024)) << "MB/" << (total / (1024 * 1024)) << "MB) "
            << formatSpeed(speed) << " ETA: " << formatTime(remaining);
        std::cout.flush();
    }
}

void ProgressBar::finish() {
    std::cout << std::endl;
}

std::string ProgressBar::formatSpeed(double bytesPerSecond) {
    if (bytesPerSecond >= 1024 * 1024) {
        return std::to_string(static_cast<int>(bytesPerSecond / (1024 * 1024))) + "MB/s";
    }
    else {
        return std::to_string(static_cast<int>(bytesPerSecond / 1024)) + "KB/s";
    }
}

std::string ProgressBar::formatTime(uint64_t seconds) {
    uint64_t hours = seconds / 3600;
    uint64_t minutes = (seconds % 3600) / 60;
    uint64_t secs = seconds % 60;

    if (hours > 0) {
        return std::to_string(hours) + "h" + std::to_string(minutes) + "m" + std::to_string(secs) + "s";
    }
    else if (minutes > 0) {
        return std::to_string(minutes) + "m" + std::to_string(secs) + "s";
    }
    else {
        return std::to_string(secs) + "s";
    }
}