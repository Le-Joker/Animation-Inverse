/**
 * @file Math.cpp
 * @brief Implémentation des fonctions mathématiques
 */

#include "Math.hpp"

namespace Utils {

// ========== INTERPOLATION ==========

float Math::Lerp(float a, float b, float t) {
    return a + (b - a) * Clamp(t, 0.0f, 1.0f);
}

glm::vec2 Math::Lerp(const glm::vec2& a, const glm::vec2& b, float t) {
    t = Clamp(t, 0.0f, 1.0f);
    return a + (b - a) * t;
}

float Math::SmoothStep(float a, float b, float t) {
    t = Clamp(t, 0.0f, 1.0f);
    t = t * t * (3.0f - 2.0f * t); // Courbe cubique
    return Lerp(a, b, t);
}

float Math::SmootherStep(float a, float b, float t) {
    t = Clamp(t, 0.0f, 1.0f);
    t = t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f); // Courbe quintique
    return Lerp(a, b, t);
}

// ========== LIMITATION DE VALEURS ==========

float Math::Clamp(float value, float min, float max) {
    return std::max(min, std::min(value, max));
}

glm::vec2 Math::Clamp(const glm::vec2& value, float min, float max) {
    return glm::vec2(
        Clamp(value.x, min, max),
        Clamp(value.y, min, max)
    );
}

float Math::Normalize(float value, float min, float max) {
    if (std::abs(max - min) < EPSILON) return 0.0f;
    return (value - min) / (max - min);
}

// ========== GÉOMÉTRIE VECTORIELLE ==========

float Math::Distance(const glm::vec2& a, const glm::vec2& b) {
    return glm::distance(a, b);
}

float Math::DistanceSquared(const glm::vec2& a, const glm::vec2& b) {
    glm::vec2 diff = b - a;
    return diff.x * diff.x + diff.y * diff.y;
}

float Math::VectorAngle(const glm::vec2& vec) {
    return std::atan2(vec.y, vec.x);
}

glm::vec2 Math::AngleToVector(float angle) {
    return glm::vec2(std::cos(angle), std::sin(angle));
}

float Math::AngleBetween(const glm::vec2& a, const glm::vec2& b) {
    // Utilisation du produit scalaire: a·b = |a||b|cos(θ)
    float dot = glm::dot(glm::normalize(a), glm::normalize(b));
    return std::acos(Clamp(dot, -1.0f, 1.0f));
}

glm::vec2 Math::Rotate(const glm::vec2& vec, float angle) {
    float cos_a = std::cos(angle);
    float sin_a = std::sin(angle);
    
    return glm::vec2(
        vec.x * cos_a - vec.y * sin_a,
        vec.x * sin_a + vec.y * cos_a
    );
}

// ========== FONCTIONS D'ANIMATION ==========

float Math::Wave(float time, float frequency, float amplitude, float phase) {
    return amplitude * std::sin(TWO_PI * frequency * time + phase);
}

float Math::CosWave(float time, float frequency, float amplitude, float phase) {
    return amplitude * std::cos(TWO_PI * frequency * time + phase);
}

float Math::EaseIn(float t, float power) {
    t = Clamp(t, 0.0f, 1.0f);
    return std::pow(t, power);
}

float Math::EaseOut(float t, float power) {
    t = Clamp(t, 0.0f, 1.0f);
    return 1.0f - std::pow(1.0f - t, power);
}

float Math::EaseInOut(float t, float power) {
    t = Clamp(t, 0.0f, 1.0f);
    if (t < 0.5f) {
        return 0.5f * std::pow(2.0f * t, power);
    } else {
        return 1.0f - 0.5f * std::pow(2.0f * (1.0f - t), power);
    }
}

// ========== UTILITAIRES ANGLES ==========

float Math::NormalizeAngle(float angle) {
    // Ramène l'angle entre -PI et PI
    while (angle > PI) angle -= TWO_PI;
    while (angle < -PI) angle += TWO_PI;
    return angle;
}

float Math::DegreesToRadians(float degrees) {
    return degrees * (PI / 180.0f);
}

float Math::RadiansToDegrees(float radians) {
    return radians * (180.0f / PI);
}

bool Math::ApproximatelyEqual(float a, float b, float epsilon) {
    return std::abs(a - b) < epsilon;
}

bool Math::IsZero(float value, float epsilon) {
    return std::abs(value) < epsilon;
}

} // namespace Utils