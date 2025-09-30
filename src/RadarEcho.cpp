#include "RadarEcho.h"
#include "RadarPulse.h"
#include <cmath>

RadarEcho::RadarEcho(std::shared_ptr<const RadarPulse> originPulse,
                     Vector2D targetPosition,
                     double echoPower,
                     std::chrono::nanoseconds delay)
    : m_originPulse{std::move(originPulse)}
    , m_targetPosition{targetPosition}
    , m_echoPower{echoPower}
    , m_delay{delay}
{
}

std::shared_ptr<const RadarPulse> RadarEcho::getOriginPulse() const noexcept {
    return m_originPulse;
}

Vector2D RadarEcho::getTargetPosition() const noexcept {
    return m_targetPosition;
}

double RadarEcho::getEchoPower() const noexcept {
    return m_echoPower;
}

std::chrono::nanoseconds RadarEcho::getDelay() const noexcept {
    return m_delay;
}

double RadarEcho::calculateApparentRange(Vector2D radarPosition) const noexcept {
    // Speed of light in m/s
    constexpr double speedOfLight = 299792458.0;

    // Calculate apparent distance based on total delay (outbound + return + artificial delay)
    double totalDelaySeconds = m_delay.count() / 1e9;  // Convert nanoseconds to seconds

    // For Phase 2, we'll use the actual target distance plus the delay effect
    double actualRange = (m_targetPosition - radarPosition).magnitude();
    double delayDistance = (speedOfLight * totalDelaySeconds) / 2.0;  // Round trip delay effect

    return actualRange + delayDistance;
}

Vector2D RadarEcho::calculateApparentPosition(Vector2D radarPosition) const noexcept {
    // For Phase 1, return the actual target position
    // Phase 2 will implement proper apparent position calculation with delay
    return m_targetPosition;
}