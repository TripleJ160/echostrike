#pragma once

#include <cmath>
#include <iostream>

/**
 * @brief 2D Vector class for position, velocity, and direction calculations
 *
 * This is the fundamental building block of our simulation. Every object in the game world
 * (aircraft, radar, pulses, echoes) uses Vector2D to represent their position, velocity,
 * and direction in 2D space.
 *
 * Demonstrates C++20 features:
 * - Default comparisons (spaceship operator <=>)
 * - Constexpr where appropriate for compile-time evaluation
 * - Proper RAII principles (though this class manages no resources)
 *
 * Why we need this:
 * - Aircraft need to know where they are and how fast they're moving
 * - Radar pulses need to travel from radar to targets and back
 * - Echoes need to calculate apparent positions for jamming effects
 * - Display system needs to convert world coordinates to screen coordinates
 */
class Vector2D {
public:
    // Constructors
    Vector2D() noexcept = default;
    constexpr Vector2D(double x, double y) noexcept : m_x{x}, m_y{y} {}

    // Copy/Move (default)
    Vector2D(const Vector2D&) = default;
    Vector2D(Vector2D&&) noexcept = default;
    Vector2D& operator=(const Vector2D&) = default;
    Vector2D& operator=(Vector2D&&) noexcept = default;

    // Getters
    constexpr double x() const noexcept { return m_x; }
    constexpr double y() const noexcept { return m_y; }

    // Setters
    constexpr void setX(double x) noexcept { m_x = x; }
    constexpr void setY(double y) noexcept { m_y = y; }

    /**
     * @brief Vector addition - adds two vectors together
     * @param other Vector to add to this one
     * @return New vector representing the sum
     *
     * Used for: Combining velocities, calculating new positions, etc.
     * Example: position + velocity = new position after movement
     */
    constexpr Vector2D operator+(const Vector2D& other) const noexcept {
        return Vector2D{m_x + other.m_x, m_y + other.m_y};
    }

    /**
     * @brief Vector subtraction - subtracts one vector from another
     * @param other Vector to subtract from this one
     * @return New vector representing the difference
     *
     * Used for: Finding direction from one point to another, relative velocity
     * Example: target_position - radar_position = vector pointing to target
     */
    constexpr Vector2D operator-(const Vector2D& other) const noexcept {
        return Vector2D{m_x - other.m_x, m_y - other.m_y};
    }

    /**
     * @brief Scalar multiplication - scales vector by a number
     * @param scalar Number to multiply vector by
     * @return New vector scaled by the scalar value
     *
     * Used for: Converting velocity to displacement (velocity * time = distance)
     * Example: velocity * deltaTime = position change
     */
    constexpr Vector2D operator*(double scalar) const noexcept {
        return Vector2D{m_x * scalar, m_y * scalar};
    }

    /**
     * @brief Scalar division - divides vector by a number
     * @param scalar Number to divide vector by
     * @return New vector divided by the scalar value
     *
     * Used for: Normalizing vectors, converting units
     * Example: displacement / time = velocity
     * Note: Returns zero vector if scalar is 0 (prevents division by zero)
     */
    constexpr Vector2D operator/(double scalar) const noexcept {
        return (scalar != 0.0) ? Vector2D{m_x / scalar, m_y / scalar}
                               : Vector2D{0.0, 0.0};
    }

    // Compound assignment operators
    Vector2D& operator+=(const Vector2D& other) noexcept {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }

    Vector2D& operator-=(const Vector2D& other) noexcept {
        m_x -= other.m_x;
        m_y -= other.m_y;
        return *this;
    }

    Vector2D& operator*=(double scalar) noexcept {
        m_x *= scalar;
        m_y *= scalar;
        return *this;
    }

    Vector2D& operator/=(double scalar) noexcept {
        if (scalar != 0.0) {
            m_x /= scalar;
            m_y /= scalar;
        }
        return *this;
    }

    /**
     * @brief Calculate vector magnitude (length/distance)
     * @return Distance from origin to vector tip using Pythagorean theorem
     *
     * Used for: Finding distances between objects, speed calculations
     * Example: distance = (position2 - position1).magnitude()
     */
    constexpr double magnitude() const noexcept {
        return std::sqrt(m_x * m_x + m_y * m_y);
    }

    /**
     * @brief Calculate squared magnitude (more efficient than magnitude)
     * @return Squared distance (avoids expensive square root operation)
     *
     * Used for: Distance comparisons, optimization when you don't need actual distance
     * Example: if (v1.magnitudeSquared() < v2.magnitudeSquared()) // Faster than magnitude()
     */
    constexpr double magnitudeSquared() const noexcept {
        return m_x * m_x + m_y * m_y;
    }

    /**
     * @brief Get unit vector (vector with same direction but length 1)
     * @return Normalized vector pointing in same direction
     *
     * Used for: Finding direction vectors, normalizing velocities
     * Example: direction = velocity.normalized()
     */
    Vector2D normalized() const noexcept {
        double mag = magnitude();
        return (mag > 0.0) ? Vector2D{m_x / mag, m_y / mag}
                           : Vector2D{0.0, 0.0};
    }

    /**
     * @brief Calculate dot product (scalar product)
     * @param other Other vector for dot product calculation
     * @return Scalar value representing how parallel the vectors are
     *
     * Used for: Angle calculations, projection, determining if vectors point same way
     * Example: if (v1.dot(v2) > 0) vectors point in similar directions
     */
    constexpr double dot(const Vector2D& other) const noexcept {
        return m_x * other.m_x + m_y * other.m_y;
    }

    /**
     * @brief Calculate cross product magnitude (2D version)
     * @param other Other vector for cross product calculation
     * @return Scalar representing perpendicularity (positive/negative for clockwise/counterclockwise)
     *
     * Used for: Determining if one vector is to the left or right of another
     * Example: if (v1.cross(v2) > 0) v2 is to the left of v1
     */
    constexpr double cross(const Vector2D& other) const noexcept {
        return m_x * other.m_y - m_y * other.m_x;
    }

    /**
     * @brief Create vector from polar coordinates
     * @param magnitude Distance from origin
     * @param angleRadians Angle in radians from positive X-axis
     * @return Vector at specified distance and angle
     *
     * Used for: Creating movement vectors from heading, circular motion
     * Example: velocity = Vector2D::fromPolar(speed, headingRadians)
     */
    static Vector2D fromPolar(double magnitude, double angleRadians) noexcept {
        return Vector2D{magnitude * std::cos(angleRadians),
                      magnitude * std::sin(angleRadians)};
    }

    // Comparison operators
    bool operator==(const Vector2D& other) const noexcept {
        return m_x == other.m_x && m_y == other.m_y;
    }

    bool operator!=(const Vector2D& other) const noexcept {
        return !(*this == other);
    }

private:
    double m_x{0.0};
    double m_y{0.0};
};

// Non-member operators for symmetry
inline Vector2D operator*(double scalar, const Vector2D& vector) noexcept {
    return vector * scalar;
}

inline std::ostream& operator<<(std::ostream& os, const Vector2D& vec) {
    os << "(" << vec.x() << ", " << vec.y() << ")";
    return os;
}

inline std::istream& operator>>(std::istream& is, Vector2D& vec) {
    double x, y;
    is >> x >> y;
    vec = Vector2D{x, y};
    return is;
}