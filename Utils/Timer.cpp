/**
 * @file Timer.cpp
 * @brief Implémentation du gestionnaire de temps
 */

#include "Timer.hpp"
#include <algorithm>

namespace Utils {

Timer::Timer()
    : m_DeltaTime(0.0f)
    , m_ElapsedTime(0.0f)
    , m_FPS(0.0f)
    , m_TimeScale(1.0f)
    , m_Paused(false)
    , m_FPSAccumulator(0.0f)
    , m_FrameCount(0)
{
    Reset();
}

void Timer::Reset() {
    m_StartTime = Clock::now();
    m_LastFrameTime = m_StartTime;
    m_DeltaTime = 0.0f;
    m_ElapsedTime = 0.0f;
    m_FPS = 0.0f;
    m_FPSAccumulator = 0.0f;
    m_FrameCount = 0;
}

void Timer::Update() {
    TimePoint currentTime = Clock::now();
    Duration frameDuration = currentTime - m_LastFrameTime;
    
    m_LastFrameTime = currentTime;
    
    if (!m_Paused) {
        // Delta time avec facteur de vitesse appliqué
        m_DeltaTime = frameDuration.count() * m_TimeScale;
        m_ElapsedTime += m_DeltaTime;
    } else {
        m_DeltaTime = 0.0f;
    }
    
    // Calcul du FPS (moyenne sur 0.5 seconde)
    m_FPSAccumulator += frameDuration.count();
    m_FrameCount++;
    
    if (m_FPSAccumulator >= 0.5f) {
        m_FPS = static_cast<float>(m_FrameCount) / m_FPSAccumulator;
        m_FPSAccumulator = 0.0f;
        m_FrameCount = 0;
    }
}

float Timer::GetElapsedTime() const {
    if (m_Paused) {
        return m_ElapsedTime;
    }
    
    Duration elapsed = Clock::now() - m_StartTime;
    return elapsed.count() * m_TimeScale;
}

void Timer::SetTimeScale(float scale) {
    // Limite le time scale entre 0.1x et 5x
    m_TimeScale = std::max(0.1f, std::min(scale, 5.0f));
}

} // namespace Utils