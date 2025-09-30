#pragma once

#include "Vector2D.h"
#include <chrono>
#include <cstdint>

/**
 * @brief Radar pulse class for radar emissions
 *
 * Phase 1: Basic stub implementation for compilation
 * Phase 2: Full implementation with radar characteristics
 */
class RadarPulse {
public:
    /**
     * @brief Constructor for radar pulse
     * @param origin Origin position of the pulse
     * @param frequency Radar frequency in Hz
     * @param power Transmission power in watts
     * @param timestamp When the pulse was emitted
     */
    RadarPulse(Vector2D origin, double frequency, double power,
               std::chrono::steady_clock::time_point timestamp = std::chrono::steady_clock::now());

    /**
     * @brief Get the origin position of the pulse
     */
    Vector2D getOrigin() const noexcept;

    /**
     * @brief Get the radar frequency
     */
    double getFrequency() const noexcept;

    /**
     * @brief Get the transmission power
     */
    double getPower() const noexcept;

    /**
     * @brief Get the emission timestamp
     */
    std::chrono::steady_clock::time_point getTimestamp() const noexcept;

    /**
     * @brief Calculate distance traveled since emission
     * @param currentTime Current time for calculation
     */
    double getDistanceTraveled(std::chrono::steady_clock::time_point currentTime) const noexcept;

private:
    Vector2D m_origin;
    double m_frequency;
    double m_power;
    std::chrono::steady_clock::time_point m_timestamp;
};