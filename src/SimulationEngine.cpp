#include "SimulationEngine.h"
#include "RadarTarget.h"
#include <algorithm>
#include <iostream>

bool SimulationEngine::addTarget(std::unique_ptr<RadarTarget> target) {
    if (!target) {
        return false;
    }

    std::lock_guard<std::mutex> lock(m_targetsMutex);

    // Check if identifier already exists
    const std::string identifier = target->getIdentifier();
    auto it = std::find_if(m_targets.begin(), m_targets.end(),
        [&identifier](const std::unique_ptr<RadarTarget>& existing) {
            return existing->getIdentifier() == identifier;
        });

    if (it != m_targets.end()) {
        std::cout << "Warning: Target with identifier '" << identifier
                  << "' already exists. Not adding duplicate." << std::endl;
        return false;
    }

    m_targets.push_back(std::move(target));

    std::cout << "Added target: " << identifier << std::endl;
    return true;
}

bool SimulationEngine::removeTarget(const std::string& identifier) {
    std::lock_guard<std::mutex> lock(m_targetsMutex);

    auto it = std::remove_if(m_targets.begin(), m_targets.end(),
        [&identifier](const std::unique_ptr<RadarTarget>& target) {
            return target->getIdentifier() == identifier;
        });

    if (it != m_targets.end()) {
        m_targets.erase(it, m_targets.end());
        std::cout << "Removed target: " << identifier << std::endl;
        return true;
    }

    return false;
}

const RadarTarget* SimulationEngine::getTarget(const std::string& identifier) const {
    std::lock_guard<std::mutex> lock(m_targetsMutex);

    auto it = std::find_if(m_targets.begin(), m_targets.end(),
        [&identifier](const std::unique_ptr<RadarTarget>& target) {
            return target->getIdentifier() == identifier;
        });

    return (it != m_targets.end()) ? it->get() : nullptr;
}

const std::vector<std::unique_ptr<RadarTarget>>& SimulationEngine::getAllTargets() const noexcept {
    return m_targets;
}

void SimulationEngine::update(double deltaTime) {
    std::lock_guard<std::mutex> lock(m_targetsMutex);

    // Update all targets
    for (const auto& target : m_targets) {
        target->update(deltaTime);
    }

    // Update simulation time
    m_simulationTime += deltaTime;

    // Remove destroyed targets periodically
    if (static_cast<int>(m_simulationTime) % 10 == 0) {  // Every 10 seconds
        removeDestroyedTargetsUnsafe();
    }
}

size_t SimulationEngine::cleanupDestroyedTargets() {
    std::lock_guard<std::mutex> lock(m_targetsMutex);

    const size_t beforeCount = m_targets.size();
    removeDestroyedTargetsUnsafe();
    const size_t afterCount = m_targets.size();

    return beforeCount - afterCount;
}

double SimulationEngine::getSimulationTime() const noexcept {
    return m_simulationTime;
}

void SimulationEngine::setSimulationTime(double time) noexcept {
    m_simulationTime = time;
}

size_t SimulationEngine::getTargetCount() const noexcept {
    std::lock_guard<std::mutex> lock(m_targetsMutex);

    const size_t count = std::count_if(m_targets.begin(), m_targets.end(),
        [](const std::unique_ptr<RadarTarget>& target) {
            return !target->isDestroyed();
        });

    return count;
}

bool SimulationEngine::shouldContinue() const noexcept {
    return m_simulationTime < m_maxSimulationTime && getTargetCount() > 0;
}

void SimulationEngine::setMaxSimulationTime(double maxTime) noexcept {
    m_maxSimulationTime = maxTime;
}

void SimulationEngine::removeDestroyedTargetsUnsafe() {
    auto it = std::remove_if(m_targets.begin(), m_targets.end(),
        [](const std::unique_ptr<RadarTarget>& target) {
            return target->isDestroyed();
        });

    if (it != m_targets.end()) {
        const size_t removedCount = m_targets.end() - it;
        m_targets.erase(it, m_targets.end());

        if (removedCount > 0) {
            std::cout << "Cleaned up " << removedCount
                      << " destroyed targets" << std::endl;
        }
    }
}