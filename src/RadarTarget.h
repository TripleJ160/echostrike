#pragma once

#include "Vector2D.h"
#include "RadarEcho.h"
#include "RadarPulse.h"
#include <memory>
#include <string>
#include <vector>

/**
 * @brief Forward declarations for classes used in RadarTarget
 */
class RadarPulse;
class RadarEcho;

/**
 * @brief Unique pointer type alias for RadarEcho
 */
using RadarEchoPtr = std::unique_ptr<RadarEcho>;
using RadarEchoVector = std::vector<RadarEchoPtr>;

/**
 * @brief Abstract interface for all radar targets in the simulation
 *
 * This is the blueprint that defines how ANY object that can be detected by radar
 * should behave in our simulation. It's an "abstract base class" - you can't create
 * a RadarTarget directly, but you can create classes that inherit from it.
 *
 * This interface demonstrates:
 * - Polymorphism (virtual methods) - allows different object types to be treated uniformly
 * - RAII principles (smart pointers) - proper resource management
 * - Modern C++ interface design - clean separation of concerns
 *
 * All concrete target types (Aircraft, Missile, etc.) must implement this interface.
 *
 * Why we need this interface:
 * - Radar needs to detect different types of objects uniformly
 * - Simulation engine needs to update all objects consistently
 * - Future expansion: Add missiles, ships, ground vehicles that all work with radar
 * - Polymorphism: "Treat all radar targets the same way" regardless of specific type
 */
class RadarTarget {
public:
    // Virtual destructor for proper cleanup
    virtual ~RadarTarget() = default;

    // Disable copying, enable moving
    RadarTarget(const RadarTarget&) = delete;
    RadarTarget& operator=(const RadarTarget&) = delete;
    RadarTarget(RadarTarget&&) noexcept = default;
    RadarTarget& operator=(RadarTarget&&) noexcept = default;

    /**
     * @brief Get the current position of the target
     * @return Vector2D representing position in simulation coordinates
     *
     * Every radar target must be able to report where it is in the world.
     * This allows radar to calculate distance and direction to the target.
     * Pure virtual (= 0) means every subclass MUST implement this method.
     */
    virtual Vector2D getPosition() const noexcept = 0;

    /**
     * @brief Set the position of the target
     * @param position New position in simulation coordinates
     *
     * Allows external systems (like simulation engine) to move targets.
     * Used for: Teleportation, collision response, scripted movement.
     */
    virtual void setPosition(Vector2D position) noexcept = 0;

    /**
     * @brief Get the velocity vector of the target
     * @return Vector2D representing velocity (units per second)
     *
     * Velocity determines how the target moves each frame.
     * Example: (150, 0) means moving 150 units/second to the right (east).
     * Used for: Movement prediction, collision avoidance, realistic physics.
     */
    virtual Vector2D getVelocity() const noexcept = 0;

    /**
     * @brief Set the velocity of the target
     * @param velocity New velocity vector
     *
     * Allows changing how fast and in what direction the target moves.
     * Used for: Acceleration, turning, external forces (wind, etc.).
     */
    virtual void setVelocity(Vector2D velocity) noexcept = 0;

    /**
     * @brief Update the target's state for one simulation frame
     * @param deltaTime Time elapsed since last update (seconds)
     *
     * Called every frame to update the target's internal state.
     * This is where physics, AI, movement, and other time-based changes happen.
     * Example: position += velocity * deltaTime (move based on speed)
     */
    virtual void update(double deltaTime) noexcept = 0;

    /**
     * @brief Handle an incoming radar pulse (for jamming/responding)
     * @param pulse The incoming radar pulse
     * @return Vector of radar echoes generated in response
     *
     * THIS IS THE CORE OF ELECTRONIC WARFARE!
     *
     * When a radar pulse hits this target, this method decides how to respond:
     * - Normal targets: Generate 1 real echo showing actual position
     * - Jamming targets: Generate 1 real echo + multiple false echoes at fake positions
     * - Advanced targets: Could modify the pulse, create sophisticated decoys, etc.
     *
     * This is where DRFM (Digital Radio Frequency Memory) jamming happens:
     * 1. Capture the incoming radar pulse
     * 2. Store it digitally (simulated)
     * 3. Generate delayed copies that appear to come from different locations
     * 4. Return multiple echoes that confuse the radar operator
     */
    virtual std::vector<std::unique_ptr<RadarEcho>> handleIncomingPulse(
        const RadarPulse& pulse) = 0;

    /**
     * @brief Get a human-readable identifier for this target
     * @return String identifier (e.g., "Aircraft-001", "Missile-005")
     */
    virtual std::string getIdentifier() const noexcept = 0;

    /**
     * @brief Get the target's radar cross-section (RCS) in square meters
     * @return RCS value (larger values = more reflective)
     */
    virtual double getRadarCrossSection() const noexcept = 0;

    /**
     * @brief Check if the target is still active in the simulation
     * @return true if target should be removed from simulation
     */
    virtual bool isDestroyed() const noexcept = 0;

protected:
    // Protected constructor to prevent direct instantiation
    RadarTarget() = default;
};