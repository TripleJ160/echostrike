#pragma once

#include "RadarTarget.h"
#include "Vector2D.h"
#include <memory>
#include <vector>
#include <chrono>
#include <mutex>

/**
 * @brief Central simulation engine managing all radar targets
 *
 * This class demonstrates:
 * - RAII with smart pointers for target management
 * - Thread-safe operations with std::mutex
 * - Modern C++ design patterns
 *
 * Phase 1: Basic target container and update loop
 * Phase 3: Will add visualization and advanced timing
 * Phase 4: Will add multithreading support
 */
class SimulationEngine {
public:
    /**
     * @brief Constructor
     */
    SimulationEngine() = default;

    /**
     * @brief Destructor
     */
    ~SimulationEngine() = default;

    // Disable copying, enable moving
    SimulationEngine(const SimulationEngine&) = delete;
    SimulationEngine& operator=(const SimulationEngine&) = delete;
    SimulationEngine(SimulationEngine&&) noexcept = default;
    SimulationEngine& operator=(SimulationEngine&&) noexcept = default;

    /**
     * @brief Add a radar target to the simulation
     * @param target Unique pointer to the target to add
     * @return true if target was added successfully
     */
    bool addTarget(std::unique_ptr<RadarTarget> target);

    /**
     * @brief Remove a target by identifier
     * @param identifier Target identifier to remove
     * @return true if target was found and removed
     */
    bool removeTarget(const std::string& identifier);

    /**
     * @brief Get a target by identifier (read-only access)
     * @param identifier Target identifier to find
     * @return Const pointer to target, nullptr if not found
     */
    const RadarTarget* getTarget(const std::string& identifier) const;

    /**
     * @brief Get all targets (read-only access)
     * @return Const reference to vector of all targets
     */
    const std::vector<std::unique_ptr<RadarTarget>>& getAllTargets() const noexcept;

    /**
     * @brief Update all targets in the simulation
     * @param deltaTime Time elapsed since last update (seconds)
     */
    void update(double deltaTime);

    /**
     * @brief Remove all destroyed targets from simulation
     * @return Number of targets removed
     */
    size_t cleanupDestroyedTargets();

    /**
     * @brief Get the current simulation time
     * @return Simulation time in seconds since start
     */
    double getSimulationTime() const noexcept;

    /**
     * @brief Set the simulation time (for testing/loading)
     * @param time New simulation time in seconds
     */
    void setSimulationTime(double time) noexcept;

    /**
     * @brief Get the number of active targets
     * @return Number of non-destroyed targets
     */
    size_t getTargetCount() const noexcept;

    /**
     * @brief Check if simulation should continue running
     * @return false if simulation should terminate
     */
    bool shouldContinue() const noexcept;

    /**
     * @brief Set the maximum simulation duration
     * @param maxTime Maximum simulation time in seconds
     */
    void setMaxSimulationTime(double maxTime) noexcept;

private:
    /**
     * @brief Remove destroyed targets from internal storage
     * Thread-safe operation
     */
    void removeDestroyedTargetsUnsafe();

    std::vector<std::unique_ptr<RadarTarget>> m_targets;
    mutable std::mutex m_targetsMutex;  // Protects m_targets

    double m_simulationTime{0.0};
    double m_maxSimulationTime{300.0};  // 5 minutes default

    std::chrono::steady_clock::time_point m_startTime;
};