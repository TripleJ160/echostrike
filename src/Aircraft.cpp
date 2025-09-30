#include "Aircraft.h"
#include "RadarEcho.h"
#include "RadarPulse.h"
#include "Vector2D.h"
#include <algorithm>
#include <cmath>

// Phase 1: Basic implementation - no radar/jamming logic yet

Aircraft::Aircraft(std::string identifier,
                  Vector2D position,
                  Vector2D velocity,
                  double rcs)
    : m_identifier{std::move(identifier)}
    , m_position{position}
    , m_velocity{velocity}
    , m_rcs{std::max(0.1, rcs)}  // Ensure minimum RCS
    , m_altitude{0.0}
    , m_heading{0.0}
    , m_destroyed{false}
    , m_jammingEnabled{false}
    , m_jammingPower{0.0}
{
    // Calculate heading from velocity vector
    if (m_velocity.magnitude() > 0.0) {
        m_heading = std::atan2(m_velocity.y(), m_velocity.x());
    }
}

Vector2D Aircraft::getPosition() const noexcept {
    return m_position;
}

void Aircraft::setPosition(Vector2D position) noexcept {
    m_position = position;
}

Vector2D Aircraft::getVelocity() const noexcept {
    return m_velocity;
}

void Aircraft::setVelocity(Vector2D velocity) noexcept {
    m_velocity = velocity;

    // Update heading based on new velocity
    if (m_velocity.magnitude() > 0.0) {
        m_heading = std::atan2(m_velocity.y(), m_velocity.x());
    }
}

void Aircraft::update(double deltaTime) noexcept {
    // Phase 1: Basic movement implementation
    if (!m_destroyed) {
        m_position += m_velocity * deltaTime;

        // Simple altitude change based on velocity (placeholder)
        if (m_velocity.magnitude() > 10.0) {
            m_altitude = std::min(10000.0, m_altitude + m_velocity.magnitude() * deltaTime);
        }
    }
}

std::vector<std::unique_ptr<RadarEcho>> Aircraft::handleIncomingPulse(
    const RadarPulse& pulse) {
    std::vector<std::unique_ptr<RadarEcho>> echoes;

    // Generate real echo (actual target response)
    auto realEcho = generateRealEcho(pulse);
    if (realEcho) {
        echoes.push_back(std::move(realEcho));
    }

    // Generate false echoes if jamming is enabled (DRFM simulation)
    if (m_jammingEnabled) {
        auto falseEchoes = generateFalseEchoes(pulse);
        for (auto& falseEcho : falseEchoes) {
            echoes.push_back(std::move(falseEcho));
        }
    }

    return echoes;
}

std::string Aircraft::getIdentifier() const noexcept {
    return m_identifier;
}

double Aircraft::getRadarCrossSection() const noexcept {
    return m_rcs;
}

bool Aircraft::isDestroyed() const noexcept {
    return m_destroyed;
}

double Aircraft::getAltitude() const noexcept {
    return m_altitude;
}

void Aircraft::setAltitude(double altitude) noexcept {
    m_altitude = std::max(0.0, altitude);
}

double Aircraft::getHeading() const noexcept {
    return m_heading;
}

void Aircraft::setHeading(double heading) noexcept {
    m_heading = heading;

    // Update velocity vector based on new heading and current speed
    double speed = m_velocity.magnitude();
    m_velocity = Vector2D::fromPolar(speed, heading);
}

void Aircraft::setJammingEnabled(bool enabled, double power) noexcept {
    m_jammingEnabled = enabled;
    m_jammingPower = std::max(0.0, power);

    if (enabled) {
        std::cout << getIdentifier() << " jamming enabled (Power: " << m_jammingPower << " W)" << std::endl;
    } else {
        std::cout << getIdentifier() << " jamming disabled" << std::endl;
    }
}

std::unique_ptr<RadarEcho> Aircraft::generateRealEcho(const RadarPulse& pulse) const {
    // Calculate echo power based on radar equation: P_echo = P_radar * RCS / (4πR⁴)
    Vector2D radarPos = pulse.getOrigin();
    Vector2D targetPos = m_position;
    double range = (targetPos - radarPos).magnitude();

    if (range <= 0.0) {
        return nullptr;  // Target not in valid position
    }

    // For demo purposes, assume pulse has traveled far enough to reach all targets
    // In a real simulation, this would check actual pulse travel time

    // Simplified radar equation for echo power
    double echoPower = pulse.getPower() * m_rcs / (4.0 * M_PI * std::pow(range, 4));

    // Create the real echo
    auto echo = std::make_unique<RadarEcho>(
        std::make_shared<const RadarPulse>(pulse),  // Copy the pulse for the echo
        targetPos,
        echoPower,
        std::chrono::nanoseconds{0}  // No artificial delay for real echo
    );

    return echo;
}

std::vector<std::unique_ptr<RadarEcho>> Aircraft::generateFalseEchoes(const RadarPulse& pulse) const {
    std::vector<std::unique_ptr<RadarEcho>> falseEchoes;

    // DRFM jamming: Generate multiple false targets at different ranges
    const int numFalseTargets = 3;

    for (int i = 0; i < numFalseTargets; ++i) {
        // Create artificial delay for false targets (10-50 microseconds)
        std::chrono::nanoseconds falseDelay{
            static_cast<long long>((10 + i * 15) * 1000)  // 10μs, 25μs, 40μs
        };

        // Calculate apparent position based on delay
        Vector2D radarPos = pulse.getOrigin();
        Vector2D targetPos = m_position;

        // For false targets, we'll use a slightly different position to simulate
        // the apparent position due to the delay
        Vector2D falseTargetPos = targetPos + Vector2D{
            static_cast<double>(i) * 1000.0,  // Offset each false target
            static_cast<double>(i) * 500.0
        };

        // Calculate echo power for false target (typically lower than real target)
        double range = (falseTargetPos - radarPos).magnitude();
        double echoPower = pulse.getPower() * (m_rcs * 0.3) / (4.0 * M_PI * std::pow(range, 4));

        // Create the false echo
        auto falseEcho = std::make_unique<RadarEcho>(
            std::make_shared<const RadarPulse>(pulse),  // Copy the pulse
            falseTargetPos,
            echoPower,
            falseDelay
        );

        falseEchoes.push_back(std::move(falseEcho));
    }

    return falseEchoes;
}