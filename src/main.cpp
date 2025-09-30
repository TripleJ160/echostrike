#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <vector>
#include <atomic>
#include <csignal>
#include "Vector2D.h"
#include "RadarTarget.h"
#include "Aircraft.h"
#include "SimulationEngine.h"
#include "Radar.h"
#include "RadarPulse.h"
#include "RadarEcho.h"
#include "Display.h"
#include "ThreadSafeQueue.h"

/**
 * @brief EchoStrike - Electronic Warfare Simulation
 *
 * This is the main entry point that ties together all components of our electronic
 * warfare simulation. It demonstrates how to coordinate multiple complex systems
 * working together in real-time.
 *
 * This program demonstrates:
 * - Radar systems emitting pulses and detecting targets
 * - Aircraft with movement, radar responses, and electronic jamming
 * - Real-time visualization of the electronic warfare engagement
 * - Multithreaded processing for realistic performance
 * - Modern C++ principles (OOP, RAII, Multithreading, Smart Pointers)
 *
 * System Architecture:
 * 1. Main thread: Handles simulation timing, user interface, display updates
 * 2. Radar thread: Processes echoes, calculates ranges, intensive computations
 * 3. Display system: Renders the battlefield in console (120x30 grid)
 * 4. Physics engine: Updates aircraft positions based on velocity
 *
 * Phase 4: Complete multithreaded electronic warfare simulation
 *
 * How it works:
 * - Radar emits pulse every 5 frames (simulating scan rate)
 * - Aircraft respond with real echoes and/or jamming false echoes
 * - Background thread processes echoes while main thread continues simulation
 * - Display shows aircraft movement and radar detection in real-time
 */

/**
 * @brief Main simulation function - orchestrates the entire electronic warfare simulation
 *
 * This function demonstrates how to coordinate multiple complex systems:
 * 1. Display system for real-time visualization
 * 2. Radar system for pulse emission and echo processing
 * 3. Aircraft with movement and electronic warfare capabilities
 * 4. Multithreading for concurrent processing
 * 5. Real-time frame-based animation loop
 *
 * The simulation runs at ~6-7 frames per second with:
 * - Radar pulse emission every 5 frames
 * - Real-time aircraft movement
 * - Background echo processing
 * - Live display updates
 */
int main() {
    std::cout << "=== EchoStrike ===" << std::endl;
    std::cout << "Electronic Warfare Simulation" << std::endl;
    std::cout << "Phase 4: Advanced Concurrency" << std::endl;
    std::cout << "Multithreaded radar processing demonstration" << std::endl;

    // Signal handler for graceful exit
    static std::atomic<bool> running{true};

    // Simple signal handler function
    auto signalHandler = [](int signal) {
        std::cout << "\nSimulation interrupted by user." << std::endl;
        running = false;
    };
    std::signal(SIGINT, signalHandler);

    // Create display system (120x30 grid, 1km per character scale)
    Display display(120, 30, 1000.0);

    // Create radar system at center of display
    Vector2D radarPos = display.screenToWorld(Vector2D{display.getWidth()/2, display.getHeight()/2});
    Radar radar(radarPos, 10e9, 10000, 150000);  // 10 GHz, 10 kW, 150 km range

    // Phase 4: Start multithreaded radar processing
    radar.startProcessingThread();

    // Create simulation engine
    SimulationEngine engine;

    // Create moving aircraft with different characteristics
    std::cout << "\nCreating aircraft..." << std::endl;

    // Stealth fighter with jamming (F-35)
    auto stealthFighter = std::make_unique<Aircraft>(
        "F-35_Lightning_II",
        Vector2D{80000.0, 6000.0},  // Start position (10km east, 15km north)
        Vector2D{150.0, 0.0},        // Moving east at 150 m/s
        0.1                          // Very small RCS (stealth)
    );
    stealthFighter->setJammingEnabled(true, 2000.0);  // Enable jamming
    engine.addTarget(std::move(stealthFighter));

    // Large bomber (B-52)
    auto bomber = std::make_unique<Aircraft>(
        "B-52_Stratofortress",
        Vector2D{60000.0, 20000.0},  // Start position (80km east, 25km north)
        Vector2D{-120.0, 10.0},      // Moving west at 120 m/s, slight north
        50.0                         // Large RCS
    );
    engine.addTarget(std::move(bomber));

    // Commercial airliner (Boeing 777)
    auto airliner = std::make_unique<Aircraft>(
        "Boeing_777",
        Vector2D{5000.0, 6000.0},  // Start position (20km east, 70km north)
        Vector2D{180.0, -15.0},      // Moving east at 180 m/s, slight south
        25.0                         // Medium RCS
    );
    engine.addTarget(std::move(airliner));

    // Additional fighter escort
    auto fighterEscort = std::make_unique<Aircraft>(
        "F-16_Falcon",
        Vector2D{30000.0, 10000.0},  // Start position (30km east, 10km north)
        Vector2D{220.0, 25.0},       // Moving east at 220 m/s, slight north
        2.0                          // Small RCS
    );
    engine.addTarget(std::move(fighterEscort));

    std::cout << "Simulation started with " << engine.getTargetCount() << " aircraft" << std::endl;

    // Radar detection cycle (every 5 frames)
    const int radarCycleFrames = 5;

    // Main simulation loop
    int frameCount = 0;
    const double deltaTime = 2.0;  // 2 seconds per frame for visible movement

    std::cout << "\nPress Ctrl+C to exit simulation..." << std::endl;
    std::cout << "Radar will emit pulse every " << radarCycleFrames << " frames" << std::endl;

    // Track active radar pulse for visualization
    std::unique_ptr<RadarPulse> activePulse = nullptr;
    std::vector<std::unique_ptr<RadarEcho>> currentEchoes;

    while (running && engine.shouldContinue() && frameCount < 150) {
        frameCount++;

        // Update simulation
        engine.update(deltaTime);

        // Radar detection cycle (Phase 4: Asynchronous)
        if (frameCount % radarCycleFrames == 1) {
            // Emit new radar pulse
            activePulse = radar.emitPulse();
            currentEchoes.clear();

            // Get responses from all targets
            const auto& targets = engine.getAllTargets();
            for (const auto& target : targets) {
                if (target && !target->isDestroyed()) {
                    auto targetEchoes = target->handleIncomingPulse(*activePulse);
                    for (auto& echo : targetEchoes) {
                        currentEchoes.push_back(std::move(echo));
                    }
                }
            }

            // Phase 4: Queue echoes for asynchronous processing AND process for display
            if (!currentEchoes.empty()) {
                // Generate separate echoes for background processing
                std::vector<std::unique_ptr<RadarEcho>> backgroundEchoes;
                for (const auto& target : targets) {
                    if (target && !target->isDestroyed()) {
                        auto targetEchoes = target->handleIncomingPulse(*activePulse);
                        for (auto& echo : targetEchoes) {
                            backgroundEchoes.push_back(std::move(echo));
                        }
                    }
                }

                // Queue for background processing
                radar.queueEchoes(std::move(backgroundEchoes));

                // Process echoes for display (synchronous for visualization)
                radar.processEchoes(currentEchoes);
            }
        }

        // Clear display for new frame
        display.clearFrame();

        // Render radar
        display.renderRadar(radar);

        // Render all targets
        display.renderTargets(engine.getAllTargets());

        // Render active radar pulse if exists
        if (activePulse && frameCount % radarCycleFrames < radarCycleFrames) {
            // Show pulse traveling outward (simulate expansion)
            double pulseProgress = static_cast<double>(frameCount % radarCycleFrames) / radarCycleFrames;
            double maxRange = 150000.0;  // 150 km
            double currentRadius = maxRange * pulseProgress;

            // Show pulse at current radius (simplified - just show at fixed positions)
            if (pulseProgress > 0.2 && pulseProgress < 0.8) {
                // Show pulse symbols at cardinal directions
                std::vector<Vector2D> pulsePositions = {
                    radar.getPosition() + Vector2D{currentRadius, 0},                    // East
                    radar.getPosition() + Vector2D{-currentRadius, 0},                   // West
                    radar.getPosition() + Vector2D{0, currentRadius},                    // North
                    radar.getPosition() + Vector2D{0, -currentRadius},                   // South
                    radar.getPosition() + Vector2D{currentRadius * 0.707, currentRadius * 0.707},  // Northeast
                    radar.getPosition() + Vector2D{-currentRadius * 0.707, currentRadius * 0.707}, // Northwest
                    radar.getPosition() + Vector2D{currentRadius * 0.707, -currentRadius * 0.707}, // Southeast
                    radar.getPosition() + Vector2D{-currentRadius * 0.707, -currentRadius * 0.707} // Southwest
                };

                for (const auto& pos : pulsePositions) {
                    display.renderRadarPulse(pos, radar.getPosition());
                }
            }
        }

        // Render current echoes if they exist
        if (!currentEchoes.empty() && frameCount % radarCycleFrames > 2) {
            display.renderRadarEchoes(currentEchoes, radar.getPosition());
        }

        // Add frame counter and radar status
        display.showFrameCount(frameCount);

        // Draw the frame
        display.drawFrame();

        // Show detailed simulation info every 5 frames
        if (frameCount % 5 == 0) {
            std::cout << "\rFrame " << frameCount
                      << " | Time: " << static_cast<int>(engine.getSimulationTime()) << "s"
                      << " | Targets: " << engine.getTargetCount()
                      << " | Pulses: " << radar.getPulseCount()
                      << " | Echoes: " << currentEchoes.size()
                      << " | Radar: " << (activePulse ? "ACTIVE" : "IDLE")
                      << std::string(20, ' ') << std::flush;
        }

        // Control frame rate (150ms per frame for better visibility)
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    // Phase 4: Stop radar processing thread
    radar.stopProcessingThread();

    // Final statistics
    std::cout << "\n\n=== Phase 4 Simulation Complete ===" << std::endl;
    std::cout << "Total frames rendered: " << frameCount << std::endl;
    std::cout << "Final simulation time: " << engine.getSimulationTime() << "s" << std::endl;
    std::cout << "Radar pulses emitted: " << radar.getPulseCount() << std::endl;
    std::cout << "Echoes processed by background thread: " << radar.getProcessedEchoCount() << std::endl;
    std::cout << "Final target count: " << engine.getTargetCount() << std::endl;

    std::cout << "\n=== Phase 4 Features Demonstrated ===" << std::endl;
    std::cout << "✓ Thread-safe RadarEcho queue with std::mutex" << std::endl;
    std::cout << "✓ Separate radar processing thread with std::thread" << std::endl;
    std::cout << "✓ Asynchronous echo processing with condition variables" << std::endl;
    std::cout << "✓ Queue-based communication between main and radar threads" << std::endl;
    std::cout << "✓ Thread safety and performance improvements" << std::endl;
    std::cout << "✓ Proper thread cleanup and resource management" << std::endl;

    std::cout << "\n=== EchoStrike Complete ===" << std::endl;
    std::cout << "All phases successfully implemented!" << std::endl;

    return 0;
}