#include "Display.h"
#include "RadarTarget.h"
#include "Radar.h"
#include "Aircraft.h"
#include <iostream>
#include <algorithm>
#include <cmath>

Display::Display(int width, int height, double scale)
    : m_width{width}
    , m_height{height}
    , m_scale{scale}
    , m_offset{Vector2D{0.0, 0.0}}
{
    // Initialize grid with empty spaces
    m_grid.resize(m_height);
    for (auto& row : m_grid) {
        row.resize(m_width, EMPTY_SYMBOL);
    }
}

void Display::clearFrame() {
    // Clear the grid for new frame
    for (auto& row : m_grid) {
        std::fill(row.begin(), row.end(), EMPTY_SYMBOL);
    }
}

void Display::renderRadar(const Radar& radar) {
    Vector2D screenPos = worldToScreen(radar.getPosition());

    if (isVisible(radar.getPosition())) {
        int x = static_cast<int>(std::round(screenPos.x()));
        int y = static_cast<int>(std::round(screenPos.y()));

        if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
            // Draw radar as a simple symbol without text overlap
            setChar(x, y, RADAR_SYMBOL);
        }
    }
}

void Display::renderTargets(const std::vector<std::unique_ptr<RadarTarget>>& targets) {
    for (const auto& target : targets) {
        if (target && !target->isDestroyed()) {
            Vector2D pos = target->getPosition();
            std::string id = target->getIdentifier();

            // Check if target is jamming (Aircraft-specific feature)
            bool isJamming = false;
            if (auto* aircraft = dynamic_cast<const Aircraft*>(target.get())) {
                // For demo, assume F-35 is jamming (we'll make this configurable later)
                isJamming = (id.find("F-35") != std::string::npos);
            }

            renderTargetAt(pos, id, isJamming);
        }
    }
}

void Display::renderTargetAt(Vector2D position, const std::string& identifier, bool isJamming) {
    Vector2D screenPos = worldToScreen(position);

    if (isVisible(position)) {
        int x = static_cast<int>(std::round(screenPos.x()));
        int y = static_cast<int>(std::round(screenPos.y()));

        if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
            // Choose symbol based on jamming status
            char symbol = isJamming ? JAMMING_SYMBOL : TARGET_SYMBOL;
            setChar(x, y, symbol);

            // Draw abbreviated but clear labels
            std::string label;
            if (identifier.find("F-35") != std::string::npos) {
                label = "F35";
            } else if (identifier.find("F-16") != std::string::npos) {
                label = "F16";
            } else if (identifier.find("B-52") != std::string::npos) {
                label = "B52";
            } else if (identifier.find("777") != std::string::npos) {
                label = "777";
            } else {
                label = identifier.substr(0, 3);  // First 3 chars as fallback
            }

            // Draw label with better spacing
            if (x + label.length() + 2 < m_width) {
                drawText(x + 2, y, label);
            }
        }
    }
}

void Display::drawFrame() {
    // Clear console (ANSI escape sequence)
    std::cout << "\033[2J\033[H";  // Clear screen and move cursor to top-left

    // Draw top border
    std::cout << "┌";
    for (int x = 0; x < m_width; ++x) {
        std::cout << "─";
    }
    std::cout << "┐" << std::endl;

    // Draw grid rows
    for (int y = 0; y < m_height; ++y) {
        std::cout << "│";
        for (int x = 0; x < m_width; ++x) {
            std::cout << m_grid[y][x];
        }
        std::cout << "│" << std::endl;
    }

    // Draw bottom border
    std::cout << "└";
    for (int x = 0; x < m_width; ++x) {
        std::cout << "─";
    }
    std::cout << "┘" << std::endl;

    // Draw legend and info
    std::cout << "R=Radar | A=Aircraft | J=Jamming | *=Pulse | +=Echo | X=Jammed | ";
    std::cout << "Scale: " << static_cast<int>(m_scale) << " m/char | ";
    std::cout << "Center: (" << static_cast<int>(m_offset.x()/1000) << "km, " << static_cast<int>(m_offset.y()/1000) << "km)" << std::endl;
}

void Display::setScale(double scale) noexcept {
    m_scale = scale;
}

double Display::getScale() const noexcept {
    return m_scale;
}

void Display::setOffset(Vector2D offset) noexcept {
    m_offset = offset;
}

Vector2D Display::getOffset() const noexcept {
    return m_offset;
}

Vector2D Display::worldToScreen(Vector2D worldPos) const noexcept {
    // Apply offset and scale transformation
    Vector2D relativePos = worldPos - m_offset;
    return Vector2D{
        relativePos.x() / m_scale,
        relativePos.y() / m_scale
    };
}

Vector2D Display::screenToWorld(Vector2D screenPos) const noexcept {
    // Reverse transformation
    return Vector2D{
        screenPos.x() * m_scale + m_offset.x(),
        screenPos.y() * m_scale + m_offset.y()
    };
}

bool Display::isVisible(Vector2D worldPos) const noexcept {
    Vector2D screenPos = worldToScreen(worldPos);
    return screenPos.x() >= 0 && screenPos.x() < m_width &&
           screenPos.y() >= 0 && screenPos.y() < m_height;
}

int Display::getWidth() const noexcept {
    return m_width;
}

int Display::getHeight() const noexcept {
    return m_height;
}

void Display::showFrameCount(int frameNumber) {
    // Display frame count in top-right corner
    std::string frameText = "Frame: " + std::to_string(frameNumber);
    drawText(m_width - frameText.length() - 1, 0, frameText);
}

void Display::setChar(int x, int y, char ch) {
    if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
        m_grid[y][x] = ch;
    }
}

void Display::drawText(int x, int y, const std::string& text) {
    int textX = x;
    for (char ch : text) {
        if (textX >= 0 && textX < m_width && y >= 0 && y < m_height) {
            m_grid[y][textX] = ch;
        }
        textX++;
    }
}

void Display::renderRadarPulse(Vector2D pulsePosition, Vector2D radarPosition) {
    Vector2D screenPos = worldToScreen(pulsePosition);

    if (isVisible(pulsePosition)) {
        int x = static_cast<int>(std::round(screenPos.x()));
        int y = static_cast<int>(std::round(screenPos.y()));

        if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
            // Only show pulse if it's not at the radar position itself
            Vector2D radarScreenPos = worldToScreen(radarPosition);
            if (std::abs(x - static_cast<int>(radarScreenPos.x())) > 0 ||
                std::abs(y - static_cast<int>(radarScreenPos.y())) > 0) {
                setChar(x, y, PULSE_SYMBOL);
            }
        }
    }
}

void Display::renderRadarEchoes(const std::vector<std::unique_ptr<RadarEcho>>& echoes, Vector2D radarPosition) {
    for (const auto& echo : echoes) {
        if (echo) {
            // Determine if this is a jammed echo (based on delay)
            bool isJammed = (echo->getDelay().count() > 0);
            char echoSymbol = isJammed ? JAMMED_ECHO_SYMBOL : ECHO_SYMBOL;

            // Calculate position to show echo (between target and radar)
            Vector2D targetPos = echo->getTargetPosition();
            Vector2D echoPos = (targetPos + radarPosition) * 0.5;  // Midway point

            Vector2D screenPos = worldToScreen(echoPos);

            if (isVisible(echoPos)) {
                int x = static_cast<int>(std::round(screenPos.x()));
                int y = static_cast<int>(std::round(screenPos.y()));

                if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
                    setChar(x, y, echoSymbol);
                }
            }
        }
    }
}