#include "Radar.h"
#include "RadarPulse.h"
#include "RadarEcho.h"
#include "ThreadSafeQueue.h"
#include "Vector2D.h"
#include <memory>
#include <vector>
#include <chrono>
#include <cmath>
#include <iostream>

Radar::Radar(Vector2D position, double frequency, double power, double maxRange)
    : m_position{position}
    , m_frequency{frequency}
    , m_power{power}
    , m_maxRange{maxRange}
    , m_pulseCount{0}
    , m_lastPulseTime{std::chrono::steady_clock::now()}
{
}

Radar::~Radar() {
    stopProcessingThread();
}

std::unique_ptr<RadarPulse> Radar::emitPulse() {
    auto now = std::chrono::steady_clock::now();
    auto pulse = std::make_unique<RadarPulse>(m_position, m_frequency, m_power, now);

    m_pulseCount++;
    m_lastPulseTime = now;

    std::cout << "Radar at " << m_position << " emitted pulse #" << m_pulseCount
              << " (Frequency: " << m_frequency / 1e9 << " GHz, Power: " << m_power / 1000 << " kW)" << std::endl;

    return pulse;
}

double Radar::processEcho(const RadarEcho& echo) const noexcept {
    // Calculate apparent range based on the echo's delay and radar position
    Vector2D radarPos = getPosition();
    double apparentRange = echo.calculateApparentRange(radarPos);

    // Get the target position for comparison
    Vector2D actualTargetPos = echo.getTargetPosition();
    double actualRange = (actualTargetPos - radarPos).magnitude();

    std::cout << "  └─ Echo processed - Actual range: " << actualRange / 1000 << " km"
              << ", Apparent range: " << apparentRange / 1000 << " km";

    if (std::abs(apparentRange - actualRange) > 1000) {  // Significant difference indicates jamming
        std::cout << " (JAMMING DETECTED - false target)";
    }

    std::cout << std::endl;

    return apparentRange;
}

std::vector<double> Radar::processEchoes(const std::vector<std::unique_ptr<RadarEcho>>& echoes) const {
    std::vector<double> ranges;
    ranges.reserve(echoes.size());

    std::cout << "Processing " << echoes.size() << " radar echoes:" << std::endl;

    for (const auto& echo : echoes) {
        if (echo) {
            double range = processEcho(*echo);
            ranges.push_back(range);
        }
    }

    return ranges;
}

Vector2D Radar::getPosition() const noexcept {
    return m_position;
}

void Radar::setPosition(Vector2D position) noexcept {
    m_position = position;
}

double Radar::getFrequency() const noexcept {
    return m_frequency;
}

double Radar::getPower() const noexcept {
    return m_power;
}

double Radar::getMaxRange() const noexcept {
    return m_maxRange;
}

void Radar::setMaxRange(double maxRange) noexcept {
    m_maxRange = maxRange;
}

bool Radar::isTargetInRange(Vector2D targetPosition) const noexcept {
    double distance = (targetPosition - m_position).magnitude();
    return distance <= m_maxRange;
}

uint64_t Radar::getPulseCount() const noexcept {
    return m_pulseCount;
}

void Radar::resetPulseCount() noexcept {
    m_pulseCount = 0;
}

// Phase 4: Multithreading implementation

void Radar::queueEchoes(std::vector<std::unique_ptr<RadarEcho>> echoes) {
    for (auto& echo : echoes) {
        m_echoQueue.push(std::move(echo));
    }
}

void Radar::startProcessingThread() {
    if (m_threadRunning) {
        return;  // Already running
    }

    m_threadRunning = true;
    m_echoQueue.clear();  // Clear any existing echoes

    try {
        m_processingThread = std::thread(&Radar::processingLoop, this);
        std::cout << "Radar processing thread started" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Failed to start radar processing thread: " << e.what() << std::endl;
        m_threadRunning = false;
    }
}

void Radar::stopProcessingThread() {
    if (!m_threadRunning) {
        return;  // Not running
    }

    m_threadRunning = false;
    m_echoQueue.close();  // Close queue to wake up processing thread

    if (m_processingThread.joinable()) {
        m_processingThread.join();
    }

    std::cout << "Radar processing thread stopped" << std::endl;
}

bool Radar::isProcessingThreadRunning() const noexcept {
    return m_threadRunning;
}

uint64_t Radar::getProcessedEchoCount() const noexcept {
    return m_processedEchoCount;
}

void Radar::processingLoop() {
    std::cout << "Radar processing loop started" << std::endl;

    while (m_threadRunning) {
        // Wait for echoes to process
        auto echoOpt = m_echoQueue.pop();

        if (!echoOpt.has_value()) {
            // Queue closed or empty
            break;
        }

        auto& echo = echoOpt.value();

        // Process the echo
        double range = processEcho(*echo);
        m_processedEchoCount++;

        // Simulate processing time (for demonstration)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        // Optional: Could store results in a thread-safe results queue
        // For now, just count processed echoes
    }

    std::cout << "Radar processing loop ended" << std::endl;
}