#pragma once

#include "Vector2D.h"
#include "RadarPulse.h"
#include "RadarEcho.h"
#include "ThreadSafeQueue.h"
#include <memory>
#include <vector>
#include <chrono>
#include <cstdint>
#include <thread>
#include <atomic>

/**
 * @brief Radar system class for detecting and processing radar targets
 *
 * This is the "brain" of the radar system - it emits pulses, receives echoes,
 * and calculates target positions. In a real radar system, this would be the
 * antenna, transmitter, and signal processor combined.
 *
 * This class demonstrates:
 * - Radar pulse emission (transmitting radio energy)
 * - Echo processing and range calculation (determining target distance/speed)
 * - Integration with the simulation framework (working with other components)
 * - Multithreading (Phase 4) for concurrent echo processing
 *
 * Phase 2: Core radar functionality
 * Phase 4: Advanced multithreading for echo processing
 *
 * Why we need this:
 * - Simulates real radar behavior (emit pulse, wait for echoes, calculate ranges)
 * - Demonstrates electronic warfare detection and analysis
 * - Shows how radar distinguishes real targets from jamming
 * - Provides the "opposing force" to aircraft jamming capabilities
 */
class Radar {
public:
    /**
     * @brief Constructor for Radar system
     * @param position Radar position in simulation coordinates
     * @param frequency Radar operating frequency in Hz
     * @param power Transmission power in watts
     * @param maxRange Maximum detection range in meters
     */
    explicit Radar(Vector2D position,
                   double frequency = 10e9,  // 10 GHz default (X-band)
                   double power = 10000,     // 10 kW default
                   double maxRange = 200000); // 200 km default

    /**
     * @brief Emit a radar pulse
     * @return Unique pointer to the emitted radar pulse
     *
     * This simulates a radar antenna transmitting a high-power radio signal.
     * In reality, this would:
     * 1. Generate a specific frequency radio wave (e.g., 10 GHz)
     * 2. Amplify it to high power (thousands of watts)
     * 3. Beam it in a specific direction through an antenna
     *
     * In our simulation:
     * - Creates a RadarPulse object with radar's position, frequency, power
     * - Records timestamp for travel time calculations
     * - Increments pulse counter for statistics
     *
     * Returns std::unique_ptr for automatic memory management.
     */
    std::unique_ptr<RadarPulse> emitPulse();

    /**
     * @brief Process a received radar echo
     * @param echo The radar echo to process
     * @return Calculated range in meters
     *
     * This is where the radar "makes sense" of the returned signal.
     * The key insight: **delayed echoes appear farther away**
     *
     * Process:
     * 1. Calculate time delay since pulse was sent
     * 2. Distance = (speed_of_light × time_delay) / 2 (round trip)
     * 3. If delay is artificial (jamming), target appears farther than reality
     * 4. Display "JAMMING DETECTED" if false target is identified
     *
     * This demonstrates the core electronic warfare principle!
     */
    double processEcho(const RadarEcho& echo) const noexcept;

    /**
     * @brief Process multiple radar echoes (synchronous version)
     * @param echoes Vector of radar echoes to process
     * @return Vector of calculated ranges in meters
     */
    std::vector<double> processEchoes(const std::vector<std::unique_ptr<RadarEcho>>& echoes) const;

    /**
     * @brief Queue echoes for asynchronous processing (Phase 4)
     * @param echoes Vector of radar echoes to queue
     */
    void queueEchoes(std::vector<std::unique_ptr<RadarEcho>> echoes);

    /**
     * @brief Start the radar processing thread (Phase 4)
     */
    void startProcessingThread();

    /**
     * @brief Stop the radar processing thread (Phase 4)
     */
    void stopProcessingThread();

    /**
     * @brief Check if processing thread is running (Phase 4)
     */
    bool isProcessingThreadRunning() const noexcept;

    /**
     * @brief Get number of echoes processed by background thread (Phase 4)
     */
    uint64_t getProcessedEchoCount() const noexcept;

    /**
     * @brief Get the current radar position
     */
    Vector2D getPosition() const noexcept;

    /**
     * @brief Set the radar position
     * @param position New radar position
     */
    void setPosition(Vector2D position) noexcept;

    /**
     * @brief Get the radar operating frequency
     */
    double getFrequency() const noexcept;

    /**
     * @brief Get the radar transmission power
     */
    double getPower() const noexcept;

    /**
     * @brief Get the maximum detection range
     */
    double getMaxRange() const noexcept;

    /**
     * @brief Set the maximum detection range
     * @param maxRange New maximum range in meters
     */
    void setMaxRange(double maxRange) noexcept;

    /**
     * @brief Check if a target is within detection range
     * @param targetPosition Position of the target
     * @return true if target is within range
     */
    bool isTargetInRange(Vector2D targetPosition) const noexcept;

    /**
     * @brief Get the number of pulses emitted by this radar
     */
    uint64_t getPulseCount() const noexcept;

    /**
     * @brief Reset the pulse counter
     */
    void resetPulseCount() noexcept;

    /**
     * @brief Destructor (Phase 4)
     */
    ~Radar();

private:
    Vector2D m_position;
    double m_frequency;
    double m_power;
    double m_maxRange;

    uint64_t m_pulseCount{0};
    std::chrono::steady_clock::time_point m_lastPulseTime;

    // Phase 4: Multithreading support
    ThreadSafeQueue<std::unique_ptr<RadarEcho>> m_echoQueue;
    std::thread m_processingThread;
    std::atomic<bool> m_threadRunning{false};
    uint64_t m_processedEchoCount{0};

    /**
     * @brief Main processing loop for background thread (Phase 4)
     */
    void processingLoop();
};