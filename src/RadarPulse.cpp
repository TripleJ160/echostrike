#include "RadarPulse.h"
#include <chrono>

RadarPulse::RadarPulse(Vector2D origin, double frequency, double power,
                      std::chrono::steady_clock::time_point timestamp)
    : m_origin{origin}
    , m_frequency{frequency}
    , m_power{power}
    , m_timestamp{timestamp}
{
}

Vector2D RadarPulse::getOrigin() const noexcept {
    return m_origin;
}

double RadarPulse::getFrequency() const noexcept {
    return m_frequency;
}

double RadarPulse::getPower() const noexcept {
    return m_power;
}

std::chrono::steady_clock::time_point RadarPulse::getTimestamp() const noexcept {
    return m_timestamp;
}

double RadarPulse::getDistanceTraveled(std::chrono::steady_clock::time_point currentTime) const noexcept {
    // Speed of light in m/s
    constexpr double speedOfLight = 299792458.0;

    // Calculate time elapsed in seconds
    auto elapsed = currentTime - m_timestamp;
    auto elapsedSeconds = std::chrono::duration<double>(elapsed).count();

    // Distance = speed × time (round trip, so divide by 2 for one way)
    return (speedOfLight * elapsedSeconds) / 2.0;
}