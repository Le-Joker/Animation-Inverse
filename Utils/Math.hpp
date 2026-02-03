/**
 * @file Math.hpp
 * @brief Bibliothèque mathématique pour animations procédurales
 * @details Fonctions de manipulation vectorielle, interpolation et utilitaires
 *          géométriques pour le système d'animation inverse et procédurale
 */

#ifndef UTILS_MATH_HPP
#define UTILS_MATH_HPP

#include "../thirdparty/glm/glm.hpp"
#include "../thirdparty/glm/gtc/constants.hpp"
#include <cmath>
#include <algorithm>

namespace Utils {

/**
 * @class Math
 * @brief Classe utilitaire contenant des fonctions mathématiques
 */
class Math {
public:
    // ========== CONSTANTES ==========
    static constexpr float PI = glm::pi<float>();
    static constexpr float TWO_PI = 2.0f * glm::pi<float>();
    static constexpr float HALF_PI = 0.5f * glm::pi<float>();
    static constexpr float EPSILON = 1e-6f;
    
    // ========== INTERPOLATION ==========
    
    /**
     * @brief Interpolation linéaire entre deux valeurs
     * @param a Valeur de départ
     * @param b Valeur d'arrivée
     * @param t Facteur d'interpolation [0, 1]
     * @return Valeur interpolée
     */
    static float Lerp(float a, float b, float t);
    
    /**
     * @brief Interpolation linéaire pour vecteurs 2D
     */
    static glm::vec2 Lerp(const glm::vec2& a, const glm::vec2& b, float t);
    
    /**
     * @brief Interpolation avec easing (smooth step)
     * @details Courbe S pour transitions douces
     */
    static float SmoothStep(float a, float b, float t);
    
    /**
     * @brief Interpolation avec easing (smoother step)
     * @details Courbe S encore plus lisse (Perlin)
     */
    static float SmootherStep(float a, float b, float t);
    
    // ========== LIMITATION DE VALEURS ==========
    
    /**
     * @brief Limite une valeur entre min et max
     */
    static float Clamp(float value, float min, float max);
    
    /**
     * @brief Limite un vecteur 2D composante par composante
     */
    static glm::vec2 Clamp(const glm::vec2& value, float min, float max);
    
    /**
     * @brief Normalise une valeur dans une plage vers [0, 1]
     */
    static float Normalize(float value, float min, float max);
    
    // ========== GÉOMÉTRIE VECTORIELLE ==========
    
    /**
     * @brief Calcule la distance entre deux points
     */
    static float Distance(const glm::vec2& a, const glm::vec2& b);
    
    /**
     * @brief Calcule la distance au carré (plus rapide, évite sqrt)
     */
    static float DistanceSquared(const glm::vec2& a, const glm::vec2& b);
    
    /**
     * @brief Calcule l'angle d'un vecteur en radians
     * @return Angle entre -PI et PI
     */
    static float VectorAngle(const glm::vec2& vec);
    
    /**
     * @brief Crée un vecteur unitaire depuis un angle
     * @param angle Angle en radians
     */
    static glm::vec2 AngleToVector(float angle);
    
    /**
     * @brief Calcule l'angle entre deux vecteurs
     * @return Angle en radians
     */
    static float AngleBetween(const glm::vec2& a, const glm::vec2& b);
    
    /**
     * @brief Rotation d'un vecteur autour de l'origine
     * @param vec Vecteur à faire tourner
     * @param angle Angle de rotation en radians
     */
    static glm::vec2 Rotate(const glm::vec2& vec, float angle);
    
    // ========== FONCTIONS D'ANIMATION ==========
    
    /**
     * @brief Fonction sinusoïdale oscillante pour mouvements naturels
     * @param time Temps courant
     * @param frequency Fréquence d'oscillation
     * @param amplitude Amplitude du mouvement
     * @param phase Décalage de phase
     * @return Valeur entre -amplitude et +amplitude
     */
    static float Wave(float time, float frequency = 1.0f, 
                     float amplitude = 1.0f, float phase = 0.0f);
    
    /**
     * @brief Fonction cosinus pour mouvements de marche
     */
    static float CosWave(float time, float frequency = 1.0f,
                        float amplitude = 1.0f, float phase = 0.0f);
    
    /**
     * @brief Courbe ease-in (accélération)
     */
    static float EaseIn(float t, float power = 2.0f);
    
    /**
     * @brief Courbe ease-out (décélération)
     */
    static float EaseOut(float t, float power = 2.0f);
    
    /**
     * @brief Courbe ease-in-out (accélération puis décélération)
     */
    static float EaseInOut(float t, float power = 2.0f);
    
    // ========== UTILITAIRES ANGLES ==========
    
    /**
     * @brief Normalise un angle entre -PI et PI
     */
    static float NormalizeAngle(float angle);
    
    /**
     * @brief Convertit degrés vers radians
     */
    static float DegreesToRadians(float degrees);
    
    /**
     * @brief Convertit radians vers degrés
     */
    static float RadiansToDegrees(float radians);
    
    /**
     * @brief Vérifie l'égalité approximative de deux floats
     */
    static bool ApproximatelyEqual(float a, float b, float epsilon = EPSILON);
    
    /**
     * @brief Vérifie si une valeur est proche de zéro
     */
    static bool IsZero(float value, float epsilon = EPSILON);
};

} // namespace Utils

#endif // UTILS_MATH_HPP