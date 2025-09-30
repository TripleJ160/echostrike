#pragma once

#include "Vector2D.h"
#include <chrono>
#include <cstdint>
#include <memory>

/**
 * @brief Forward declaration
 */
class RadarPulse;

/**
 * @brief Radar echo class for target responses
 *
 * Phase 1: Basic stub implementation for compilation
 * Phase 2: Full implementation with echo characteristics
 */
class RadarEcho {
public:
    /**
     * @brief Constructor for radar echo
     * @param originPulse The original radar pulse that caused this echo
     * @param targetPosition Position of the target that generated this echo
     * @param echoPower Power of the returned echo signal
     * @param delay Artificial delay for false echoes (jamming)
     */
    RadarEcho(std::shared_ptr<const RadarPulse> originPulse,
              Vector2D targetPosition,
              double echoPower,
              std::chrono::nanoseconds delay = std::chrono::nanoseconds{0});

    /**
     * @brief Get the original pulse that caused this echo
     */
    std::shared_ptr<const RadarPulse> getOriginPulse() const noexcept;

    /**
     * @brief Get the position of the target that generated this echo
     */
    Vector2D getTargetPosition() const noexcept;

    /**
     * @brief Get the power of the echo signal
     */
    double getEchoPower() const noexcept;

    /**
     * @brief Get the delay applied to this echo (for jamming)
     */
    std::chrono::nanoseconds getDelay() const noexcept;

    /**
     * @brief Calculate the apparent range based on delay
     * @param radarPosition Position of the receiving radar
     * @return Apparent range in meters
     */
    double calculateApparentRange(Vector2D radarPosition) const noexcept;

    /**
     * @brief Calculate the apparent position based on delay
     * @param radarPosition Position of the receiving radar
     * @return Apparent position in simulation coordinates
     */
    Vector2D calculateApparentPosition(Vector2D radarPosition) const noexcept;

private:
    std::shared_ptr<const RadarPulse> m_originPulse;
    Vector2D m_targetPosition;
    double m_echoPower;
    std::chrono::nanoseconds m_delay;
};