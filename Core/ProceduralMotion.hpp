/**
 * @file ProceduralMotion.hpp
 * @brief Générateur de mouvements procéduraux
 * @details Crée des animations naturelles sans keyframes:
 *          - Marche/Course cyclique
 *          - Respiration (idle)
 *          - Mouvements organiques
 *          - Oscillations personnalisables
 * 
 * Principes:
 * - Utilise des fonctions sinusoïdales pour fluidité
 * - Paramètres ajustables en temps réel
 * - Combinaison de plusieurs fréquences pour réalisme
 */

#ifndef CORE_PROCEDURAL_MOTION_HPP
#define CORE_PROCEDURAL_MOTION_HPP

#include "chain.hpp"
#include "Skeleton.hpp"
#include "../thirdparty/glm/glm.hpp"
#include <string>

namespace Core {

/**
 * @enum MotionType
 * @brief Types de mouvements procéduraux disponibles
 */
enum class MotionType {
    IDLE,           ///< Mouvement de repos (respiration légère)
    WALK,           ///< Marche
    RUN,            ///< Course
    WAVE,           ///< Oscillation simple
    PENDULUM,       ///< Balancement de pendule
    CUSTOM          ///< Mouvement personnalisé
};

/**
 * @struct MotionParameters
 * @brief Paramètres configurables pour les mouvements
 */
struct MotionParameters {
    float frequency;        ///< Fréquence de base (Hz)
    float amplitude;        ///< Amplitude du mouvement (pixels)
    float speed;            ///< Multiplicateur de vitesse
    float phase;            ///< Décalage de phase (radians)
    float damping;          ///< Amortissement (0-1)
    bool mirrorX;           ///< Mirroir horizontal
    bool mirrorY;           ///< Mirroir vertical
    
    /**
     * @brief Constructeur avec valeurs par défaut
     */
    MotionParameters()
        : frequency(1.0f)
        , amplitude(10.0f)
        , speed(1.0f)
        , phase(0.0f)
        , damping(0.0f)
        , mirrorX(false)
        , mirrorY(false)
    {}
};

/**
 * @class ProceduralMotion
 * @brief Générateur de mouvements procéduraux pour chaînes et squelettes
 */
class ProceduralMotion {
public:
    /**
     * @brief Constructeur
     */
    ProceduralMotion();
    
    /**
     * @brief Met à jour le mouvement pour une chaîne
     * @param chain Chaîne à animer
     * @param deltaTime Temps écoulé depuis la dernière frame (secondes)
     */
    void Update(Chain& chain, float deltaTime);
    
    /**
     * @brief Met à jour le mouvement pour un squelette complet
     * @param skeleton Squelette à animer
     * @param deltaTime Temps écoulé
     */
    void Update(Skeleton& skeleton, float deltaTime);
    
    /**
     * @brief Définit le type de mouvement
     */
    void SetMotionType(MotionType type) { m_MotionType = type; }
    
    /**
     * @brief Récupère le type de mouvement actuel
     */
    MotionType GetMotionType() const { return m_MotionType; }
    
    /**
     * @brief Définit les paramètres du mouvement
     */
    void SetParameters(const MotionParameters& params) { m_Parameters = params; }
    
    /**
     * @brief Récupère les paramètres actuels
     */
    MotionParameters& GetParameters() { return m_Parameters; }
    const MotionParameters& GetParameters() const { return m_Parameters; }
    
    /**
     * @brief Active/Désactive le mouvement
     */
    void SetEnabled(bool enabled) { m_Enabled = enabled; }
    
    /**
     * @brief Vérifie si le mouvement est actif
     */
    bool IsEnabled() const { return m_Enabled; }
    
    /**
     * @brief Réinitialise le temps interne
     */
    void Reset();
    
    /**
     * @brief Calcule la position d'un point pour une marche cyclique
     * @param jointIndex Index du joint dans la chaîne
     * @param totalJoints Nombre total de joints
     * @return Offset de position à appliquer
     */
    glm::vec2 CalculateWalkOffset(size_t jointIndex, size_t totalJoints) const;
    
    /**
     * @brief Calcule la position d'un point pour une respiration
     * @param jointIndex Index du joint
     * @param totalJoints Nombre total de joints
     * @return Offset de position
     */
    glm::vec2 CalculateIdleOffset(size_t jointIndex, size_t totalJoints) const;
    
    /**
     * @brief Calcule l'offset pour une course
     */
    glm::vec2 CalculateRunOffset(size_t jointIndex, size_t totalJoints) const;
    
    /**
     * @brief Calcule l'offset pour une onde (wave)
     */
    glm::vec2 CalculateWaveOffset(size_t jointIndex, size_t totalJoints) const;

    /**
     * @brief Calcule l'offset pour un pendule
     */
    glm::vec2 CalculatePendulumOffset(size_t jointIndex, size_t totalJoints) const;
    
    /**
     * @brief Fonction personnalisée pour mouvement custom
     * @details Peut être surchargée pour créer des mouvements spécifiques
     */
    virtual glm::vec2 CalculateCustomOffset(size_t jointIndex, size_t totalJoints) const;
    
    /**
     * @brief Récupère le temps interne de l'animation
     */
    float GetTime() const { return m_Time; }
    
private:
    MotionType m_MotionType;        ///< Type de mouvement actuel
    MotionParameters m_Parameters;  ///< Paramètres du mouvement
    bool m_Enabled;                 ///< État d'activation
    float m_Time;                   ///< Temps interne accumulé
    
    /**
     * @brief Applique le mouvement à une chaîne selon le type
     */
    void ApplyMotion(Chain& chain);
    
    /**
     * @brief Calcule un offset selon le type de mouvement
     */
    glm::vec2 CalculateOffset(size_t jointIndex, size_t totalJoints) const;
};

/**
 * @class WalkCycle
 * @brief Générateur spécialisé pour cycle de marche réaliste
 * @details Implémente un cycle de marche à 4 phases:
 *          1. Contact du talon
 *          2. Stance (appui)
 *          3. Toe-off (décollage)
 *          4. Swing (balancement)
 */
class WalkCycle {
public:
    /**
     * @brief Constructeur
     * @param stepLength Longueur d'un pas (pixels)
     * @param stepHeight Hauteur du levé de pied (pixels)
     * @param frequency Fréquence des pas (Hz)
     */
    WalkCycle(float stepLength = 100.0f, float stepHeight = 20.0f, 
              float frequency = 1.0f);
    
    /**
     * @brief Calcule la position du pied à un instant t
     * @param time Temps dans le cycle [0, 1]
     * @return Position relative du pied
     */
    glm::vec2 GetFootPosition(float time) const;
    
    /**
     * @brief Calcule la position du corps (centre de masse)
     * @param time Temps dans le cycle
     * @return Position Y relative (oscillation verticale)
     */
    float GetBodyHeight(float time) const;
    
    /**
     * @brief Définit la longueur du pas
     */
    void SetStepLength(float length) { m_StepLength = length; }
    
    /**
     * @brief Définit la hauteur du pas
     */
    void SetStepHeight(float height) { m_StepHeight = height; }
    
    /**
     * @brief Définit la fréquence
     */
    void SetFrequency(float frequency) { m_Frequency = frequency; }
    
private:
    float m_StepLength;     ///< Longueur d'un pas complet
    float m_StepHeight;     ///< Hauteur maximale du pied levé
    float m_Frequency;      ///< Fréquence des pas
};

/**
 * @class BreathingMotion
 * @brief Générateur spécialisé pour respiration naturelle
 * @details Simule une respiration avec:
 *          - Inspiration (expansion)
 *          - Expiration (contraction)
 *          - Variations de rythme
 */
class BreathingMotion {
public:
    /**
     * @brief Constructeur
     * @param rate Rythme respiratoire (respirations/minute)
     * @param depth Profondeur de la respiration (amplitude)
     */
    BreathingMotion(float rate = 12.0f, float depth = 5.0f);
    
    /**
     * @brief Calcule l'expansion de la cage thoracique
     * @param time Temps écoulé
     * @return Facteur d'expansion [0.9 - 1.1]
     */
    float GetExpansion(float time) const;
    
    /**
     * @brief Calcule le mouvement vertical du torse
     * @param time Temps écoulé
     * @return Offset Y en pixels
     */
    float GetVerticalOffset(float time) const;
    
    /**
     * @brief Définit le rythme respiratoire
     */
    void SetRate(float rate) { m_Rate = rate; }
    
    /**
     * @brief Définit la profondeur
     */
    void SetDepth(float depth) { m_Depth = depth; }
    
private:
    float m_Rate;       ///< Respirations par minute
    float m_Depth;      ///< Amplitude de la respiration
};

} // namespace Core

#endif // CORE_PROCEDURAL_MOTION_HPP