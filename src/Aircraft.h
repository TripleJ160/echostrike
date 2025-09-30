#pragma once

#include "RadarTarget.h"
#include "Vector2D.h"
#include <string>
#include <memory>

/**
 * @brief Forward declarations
 */
class RadarPulse;
class RadarEcho;

/**
 * @brief Aircraft class implementing RadarTarget interface
 *
 * This is the concrete implementation of a radar-detectable aircraft. It inherits from
 * RadarTarget (interface) and provides actual aircraft behavior including movement,
 * radar response, and electronic warfare capabilities.
 *
 * This class demonstrates:
 * - Polymorphism (implements RadarTarget) - can be used anywhere RadarTarget is expected
 * - RAII (uses smart pointers) - proper resource management
 * - Encapsulation and information hiding - private data members with public interface
 *
 * Phase 1: Basic shell implementation for compilation
 * Phase 2: Full radar and jamming implementation
 * Phase 3: Enhanced movement and visualization
 * Phase 4: Thread-safe operations for multithreading
 *
 * Why we need Aircraft class:
 * - Represents real-world aircraft with position, velocity, and radar characteristics
 * - Handles radar pulse responses (normal echoes vs jamming)
 * - Provides aircraft-specific properties (altitude, heading)
 * - Demonstrates inheritance and polymorphism in action
 */
class Aircraft : public RadarTarget {
public:
    /**
     * @brief Constructor for Aircraft
     * @param identifier Unique identifier for this aircraft
     * @param position Initial position
     * @param velocity Initial velocity
     * @param rcs Radar cross-section in square meters
     */
    explicit Aircraft(std::string identifier,
                     Vector2D position = Vector2D{0.0, 0.0},
                     Vector2D velocity = Vector2D{0.0, 0.0},
                     double rcs = 1.0);

    /**
     * @brief Destructor
     */
    ~Aircraft() override = default;

    // Implement RadarTarget interface
    Vector2D getPosition() const noexcept override;
    void setPosition(Vector2D position) noexcept override;
    Vector2D getVelocity() const noexcept override;
    void setVelocity(Vector2D velocity) noexcept override;
    void update(double deltaTime) noexcept override;

    std::vector<std::unique_ptr<RadarEcho>> handleIncomingPulse(
        const RadarPulse& pulse) override;

    std::string getIdentifier() const noexcept override;
    double getRadarCrossSection() const noexcept override;
    bool isDestroyed() const noexcept override;

    /**
     * @brief Get aircraft-specific information
     */
    double getAltitude() const noexcept;
    void setAltitude(double altitude) noexcept;
    double getHeading() const noexcept;  // In radians
    void setHeading(double heading) noexcept;

    /**
     * @brief Enable or disable jamming capabilities
     * @param enabled Whether jamming should be active
     * @param power Jamming power in watts
     */
    void setJammingEnabled(bool enabled, double power = 1000.0) noexcept;

private:
    /**
     * @brief Generate a real radar echo for this aircraft
     * @param pulse The incoming radar pulse
     * @return Unique pointer to the generated echo
     */
    std::unique_ptr<RadarEcho> generateRealEcho(const RadarPulse& pulse) const;

    /**
     * @brief Generate false radar echoes using DRFM jamming techniques
     * @param pulse The incoming radar pulse to jam
     * @return Vector of false echoes at different ranges
     */
    std::vector<std::unique_ptr<RadarEcho>> generateFalseEchoes(const RadarPulse& pulse) const;

private:
    std::string m_identifier;
    Vector2D m_position;
    Vector2D m_velocity;
    double m_rcs;  // Radar cross-section
    double m_altitude{0.0};  // Altitude in meters
    double m_heading{0.0};   // Heading in radians
    bool m_destroyed{false};

    // Phase 2: Jamming capabilities
    bool m_jammingEnabled{false};
    double m_jammingPower{0.0};  // Jamming power in watts
};