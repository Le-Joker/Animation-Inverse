/**
 * @file Timer.hpp
 * @brief Gestionnaire de temps pour l'animation
 * @details Calcul du delta time, FPS, temps écoulé pour animations fluides
 */

#ifndef UTILS_TIMER_HPP
#define UTILS_TIMER_HPP

#include <chrono>

namespace Utils {

/**
 * @class Timer
 * @brief Gestion du temps et des performances
 */
class Timer {
public:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;
    using Duration = std::chrono::duration<float>;
    
    /**
     * @brief Constructeur - Initialise le timer
     */
    Timer();
    
    /**
     * @brief Réinitialise le timer
     */
    void Reset();
    
    /**
     * @brief Met à jour le timer (à appeler chaque frame)
     * @details Calcule le delta time et met à jour le FPS
     */
    void Update();
    
    /**
     * @brief Récupère le delta time (temps depuis la dernière frame)
     * @return Delta time en secondes
     */
    float GetDeltaTime() const { return m_DeltaTime; }
    
    /**
     * @brief Récupère le temps total écoulé depuis le démarrage
     * @return Temps en secondes
     */
    float GetElapsedTime() const;
    
    /**
     * @brief Récupère les FPS actuels
     * @return Frames par seconde
     */
    float GetFPS() const { return m_FPS; }
    
    /**
     * @brief Pause/Reprend le timer
     */
    void SetPaused(bool paused) { m_Paused = paused; }
    
    /**
     * @brief Vérifie si le timer est en pause
     */
    bool IsPaused() const { return m_Paused; }
    
    /**
     * @brief Définit un facteur de vitesse (slow motion / fast forward)
     * @param scale 0.5 = demi-vitesse, 2.0 = double vitesse
     */
    void SetTimeScale(float scale);
    
    /**
     * @brief Récupère le facteur de vitesse actuel
     */
    float GetTimeScale() const { return m_TimeScale; }
    
private:
    TimePoint m_StartTime;      ///< Temps de démarrage du timer
    TimePoint m_LastFrameTime;  ///< Temps de la frame précédente
    
    float m_DeltaTime;          ///< Temps écoulé depuis la dernière frame
    float m_ElapsedTime;        ///< Temps total écoulé
    float m_FPS;                ///< Frames par seconde
    float m_TimeScale;          ///< Facteur de vitesse
    
    bool m_Paused;              ///< État de pause
    
    // Pour le calcul du FPS
    float m_FPSAccumulator;     ///< Accumulateur de temps pour FPS
    int m_FrameCount;           ///< Compteur de frames
};

} // namespace Utils

#endif // UTILS_TIMER_HPP