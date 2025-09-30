#pragma once

#include "Vector2D.h"
#include "RadarTarget.h"
#include "Radar.h"
#include <vector>
#include <string>

/**
 * @brief Console-based visualization system for the simulation
 *
 * This class demonstrates:
 * - 2D grid rendering in console
 * - Real-time display updates
 * - ASCII art for targets and radar
 * - Frame-based animation system
 *
 * Phase 3: Console visualization
 * Future: Could be extended to SDL/OpenGL for graphical display
 */
class Display {
public:
    /**
     * @brief Constructor for display system
     * @param width Display width in characters
     * @param height Display height in characters
     * @param scale Scale factor for world-to-screen coordinates (meters per character)
     */
    explicit Display(int width = 80, int height = 24, double scale = 1000.0);

    /**
     * @brief Clear the display and prepare for new frame
     */
    void clearFrame();

    /**
     * @brief Render the radar system on the display
     * @param radar The radar to render
     */
    void renderRadar(const Radar& radar);

    /**
     * @brief Render all radar targets on the display
     * @param targets Vector of radar targets to render
     */
    void renderTargets(const std::vector<std::unique_ptr<RadarTarget>>& targets);

    /**
     * @brief Render a single target at specified position
     * @param position Target position
     * @param identifier Target identifier for labeling
     * @param isJamming Whether target is jamming
     */
    void renderTargetAt(Vector2D position, const std::string& identifier, bool isJamming = false);

    /**
     * @brief Render radar pulse traveling outward
     * @param pulsePosition Current position of the pulse
     * @param radarPosition Position of the originating radar
     */
    void renderRadarPulse(Vector2D pulsePosition, Vector2D radarPosition);

    /**
     * @brief Render radar echoes (real and false)
     * @param echoes Vector of radar echoes to render
     * @param radarPosition Position of the receiving radar
     */
    void renderRadarEchoes(const std::vector<std::unique_ptr<RadarEcho>>& echoes, Vector2D radarPosition);

    /**
     * @brief Draw the current frame to console
     */
    void drawFrame();

    /**
     * @brief Set the display scale (zoom level)
     * @param scale New scale in meters per character
     */
    void setScale(double scale) noexcept;

    /**
     * @brief Get the current display scale
     */
    double getScale() const noexcept;

    /**
     * @brief Set the display offset (pan camera)
     * @param offset Camera offset in world coordinates
     */
    void setOffset(Vector2D offset) noexcept;

    /**
     * @brief Get the current display offset
     */
    Vector2D getOffset() const noexcept;

    /**
     * @brief Convert world coordinates to screen coordinates
     * @param worldPos Position in world coordinates
     * @return Position in screen coordinates
     */
    Vector2D worldToScreen(Vector2D worldPos) const noexcept;

    /**
     * @brief Convert screen coordinates to world coordinates
     * @param screenPos Position in screen coordinates
     * @return Position in world coordinates
     */
    Vector2D screenToWorld(Vector2D screenPos) const noexcept;

    /**
     * @brief Check if world position is visible on screen
     * @param worldPos Position to check
     * @return true if position is within display bounds
     */
    bool isVisible(Vector2D worldPos) const noexcept;

    /**
     * @brief Get display width in characters
     */
    int getWidth() const noexcept;

    /**
     * @brief Get display height in characters
     */
    int getHeight() const noexcept;

    /**
     * @brief Add a frame counter to the display
     */
    void showFrameCount(int frameNumber);

private:
    /**
     * @brief Set character at specific screen position
     * @param x Screen x coordinate
     * @param y Screen y coordinate
     * @param ch Character to set
     */
    void setChar(int x, int y, char ch);

    /**
     * @brief Draw text at specific screen position
     * @param x Screen x coordinate
     * @param y Screen y coordinate
     * @param text Text to draw
     */
    void drawText(int x, int y, const std::string& text);

    std::vector<std::string> m_grid;  // Display grid
    int m_width;                      // Display width
    int m_height;                     // Display height
    double m_scale;                   // Scale factor (meters per character)
    Vector2D m_offset;               // Camera offset in world coordinates

    // Symbols for different object types
    static constexpr char RADAR_SYMBOL = 'R';
    static constexpr char TARGET_SYMBOL = 'A';
    static constexpr char JAMMING_SYMBOL = 'J';
    static constexpr char EMPTY_SYMBOL = ' ';
    static constexpr char GRID_SYMBOL = '.';

    // Radar pulse visualization symbols
    static constexpr char PULSE_SYMBOL = '*';      // Radar pulse traveling outward
    static constexpr char ECHO_SYMBOL = '+';       // Echo returning to radar
    static constexpr char JAMMED_ECHO_SYMBOL = 'X'; // Jammed/false echo
};