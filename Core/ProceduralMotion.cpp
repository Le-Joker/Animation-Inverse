/**
 * @file ProceduralMotion.cpp
 * @brief Implémentation des générateurs de mouvements procéduraux
 */

#include "ProceduralMotion.hpp"
#include "../Utils/Math.hpp"

namespace Core {

// ========== ProceduralMotion ==========

ProceduralMotion::ProceduralMotion()
    : m_MotionType(MotionType::IDLE)
    , m_Enabled(true)
    , m_Time(0.0f)
{}

void ProceduralMotion::Update(Chain& chain, float deltaTime) {
    if (!m_Enabled) return;
    
    // Accumuler le temps
    m_Time += deltaTime * m_Parameters.speed;
    
    // Appliquer le mouvement
    ApplyMotion(chain);
}

void ProceduralMotion::Update(Skeleton& skeleton, float deltaTime) {
    if (!m_Enabled) return;
    
    m_Time += deltaTime * m_Parameters.speed;
    
    // Appliquer le mouvement à toutes les chaînes du squelette
    for (auto& pair : skeleton.GetChains()) {
        Chain& chain = const_cast<Chain&>(pair.second);
        ApplyMotion(chain);
    }
}

void ProceduralMotion::Reset() {
    m_Time = 0.0f;
}

void ProceduralMotion::ApplyMotion(Chain& chain) {
    size_t jointCount = chain.GetJointCount();
    
    // Sauvegarder la position de base (fixe)
    glm::vec2 basePos = chain.GetBasePosition();
    
    // Appliquer l'offset à chaque joint
    for (size_t i = 1; i < jointCount; ++i) {
        glm::vec2 offset = CalculateOffset(i, jointCount);
        
        // Appliquer le damping (atténuation selon la distance à la base)
        float dampingFactor = 1.0f - (m_Parameters.damping * (float)i / jointCount);
        offset *= dampingFactor;
        
        // Récupérer la position d'origine du joint
        Joint& joint = chain.GetJoint(i);
        glm::vec2 originalPos = joint.position;
        
        // Appliquer l'offset
        joint.position = originalPos + offset;
    }
    
    // Restaurer la position de base (elle ne doit pas bouger)
    chain.SetJointPosition(0, basePos);
}

glm::vec2 ProceduralMotion::CalculateOffset(size_t jointIndex, size_t totalJoints) const {
    switch (m_MotionType) {
        case MotionType::IDLE:
            return CalculateIdleOffset(jointIndex, totalJoints);
        case MotionType::WALK:
            return CalculateWalkOffset(jointIndex, totalJoints);
        case MotionType::RUN:
            return CalculateRunOffset(jointIndex, totalJoints);
        case MotionType::WAVE:
            return CalculateWaveOffset(jointIndex, totalJoints);
        case MotionType::PENDULUM:
            return CalculatePendulumOffset(jointIndex, totalJoints);
        case MotionType::CUSTOM:
            return CalculateCustomOffset(jointIndex, totalJoints);
        default:
            return glm::vec2(0.0f);
    }
}

glm::vec2 ProceduralMotion::CalculateIdleOffset(size_t jointIndex, size_t totalJoints) const {
    // Respiration légère: oscillation verticale douce
    float normalizedIndex = (float)jointIndex / totalJoints;
    
    // Amplitude diminue vers la base
    float amplitude = m_Parameters.amplitude * normalizedIndex;
    
    // Oscillation sinusoïdale
    float y = Utils::Math::Wave(m_Time, m_Parameters.frequency, amplitude, m_Parameters.phase);
    
    // Légère oscillation horizontale (plus subtile)
    float x = Utils::Math::Wave(m_Time, m_Parameters.frequency * 0.5f, amplitude * 0.3f, 
                                m_Parameters.phase + Utils::Math::HALF_PI);
    
    glm::vec2 offset(x, y);
    
    // Appliquer les miroirs si nécessaire
    if (m_Parameters.mirrorX) offset.x = -offset.x;
    if (m_Parameters.mirrorY) offset.y = -offset.y;
    
    return offset;
}

glm::vec2 ProceduralMotion::CalculateWalkOffset(size_t jointIndex, size_t totalJoints) const {
    // Marche: mouvement cyclique avec balancement
    float normalizedIndex = (float)jointIndex / totalJoints;
    
    // Phase du cycle de marche (0-1)
    float cyclePhase = std::fmod(m_Time * m_Parameters.frequency, 1.0f);
    
    // Balancement horizontal (avance/recule)
    float horizontalSwing = Utils::Math::CosWave(m_Time, m_Parameters.frequency, 
                                                  m_Parameters.amplitude, m_Parameters.phase);
    
    // Mouvement vertical (levé du pied)
    // Utilise une fonction qui crée un pic au milieu du cycle
    float verticalLift = 0.0f;
    if (cyclePhase < 0.5f) {
        // Phase de levée: courbe parabolique
        float t = cyclePhase * 2.0f; // Normalise à [0,1]
        verticalLift = m_Parameters.amplitude * 0.5f * (1.0f - std::pow(2.0f * t - 1.0f, 2.0f));
    }
    
    // Amplitude augmente vers l'extrémité
    float amplitudeFactor = normalizedIndex;
    
    glm::vec2 offset(
        horizontalSwing * amplitudeFactor,
        verticalLift * amplitudeFactor
    );
    
    if (m_Parameters.mirrorX) offset.x = -offset.x;
    if (m_Parameters.mirrorY) offset.y = -offset.y;
    
    return offset;
}

glm::vec2 ProceduralMotion::CalculateRunOffset(size_t jointIndex, size_t totalJoints) const {
    // Course: marche amplifiée avec plus de dynamisme
    float normalizedIndex = (float)jointIndex / totalJoints;
    
    // Fréquence plus élevée pour la course
    float runFrequency = m_Parameters.frequency * 1.5f;
    
    // Balancement horizontal plus prononcé
    float horizontalSwing = Utils::Math::CosWave(m_Time, runFrequency, 
                                                  m_Parameters.amplitude * 1.5f, 
                                                  m_Parameters.phase);
    
    // Levée de pied plus haute
    float cyclePhase = std::fmod(m_Time * runFrequency, 1.0f);
    float verticalLift = 0.0f;
    
    if (cyclePhase < 0.4f) {
        float t = cyclePhase / 0.4f;
        verticalLift = m_Parameters.amplitude * (1.0f - std::pow(2.0f * t - 1.0f, 2.0f));
    }
    
    float amplitudeFactor = normalizedIndex;
    
    glm::vec2 offset(
        horizontalSwing * amplitudeFactor,
        verticalLift * amplitudeFactor
    );
    
    if (m_Parameters.mirrorX) offset.x = -offset.x;
    if (m_Parameters.mirrorY) offset.y = -offset.y;
    
    return offset;
}

glm::vec2 ProceduralMotion::CalculateWaveOffset(size_t jointIndex, size_t totalJoints) const {
    // Onde qui se propage le long de la chaîne
    float normalizedIndex = (float)jointIndex / totalJoints;
    
    // Phase qui progresse le long de la chaîne
    float phaseOffset = normalizedIndex * Utils::Math::TWO_PI;
    
    // Oscillation avec propagation
    float y = Utils::Math::Wave(m_Time, m_Parameters.frequency, m_Parameters.amplitude,
                                m_Parameters.phase + phaseOffset);
    
    glm::vec2 offset(0.0f, y);
    
    if (m_Parameters.mirrorY) offset.y = -offset.y;
    
    return offset;
}

glm::vec2 ProceduralMotion::CalculatePendulumOffset(size_t jointIndex, size_t totalJoints) const {
    // Pendule: oscillation angulaire réaliste
    float normalizedIndex = (float)jointIndex / totalJoints;
    
    // Amplitude angulaire (en radians)
    float maxAngle = Utils::Math::DegreesToRadians(30.0f) * (m_Parameters.amplitude / 10.0f);
    
    // Oscillation angulaire
    float angle = maxAngle * std::sin(Utils::Math::TWO_PI * m_Parameters.frequency * m_Time 
                                      + m_Parameters.phase);
    
    // Convertir l'angle en offset de position
    // Distance augmente le long de la chaîne (effet pendule)
    float radius = normalizedIndex * 100.0f; // Distance à la base
    
    glm::vec2 offset(
        radius * std::sin(angle),
        -radius * (1.0f - std::cos(angle)) // Mouvement vertical du pendule
    );
    
    if (m_Parameters.mirrorX) offset.x = -offset.x;
    
    return offset;
}

glm::vec2 ProceduralMotion::CalculateCustomOffset(size_t jointIndex, size_t totalJoints) const {
    // Mouvement personnalisé par défaut: combinaison d'ondes
    float normalizedIndex = (float)jointIndex / totalJoints;
    
    float x = Utils::Math::Wave(m_Time, m_Parameters.frequency, m_Parameters.amplitude,
                                m_Parameters.phase);
    float y = Utils::Math::CosWave(m_Time, m_Parameters.frequency * 1.5f, m_Parameters.amplitude * 0.7f,
                                   m_Parameters.phase + Utils::Math::HALF_PI);
    
    // Facteur d'amplitude croissant
    float factor = normalizedIndex;
    
    return glm::vec2(x * factor, y * factor);
}

// ========== WalkCycle ==========

WalkCycle::WalkCycle(float stepLength, float stepHeight, float frequency)
    : m_StepLength(stepLength)
    , m_StepHeight(stepHeight)
    , m_Frequency(frequency)
{}

glm::vec2 WalkCycle::GetFootPosition(float time) const {
    // Normaliser le temps dans le cycle [0, 1]
    float cycleTime = std::fmod(time * m_Frequency, 1.0f);
    
    float x, y;
    
    if (cycleTime < 0.5f) {
        // Phase de stance (pied au sol)
        float t = cycleTime * 2.0f; // [0, 1]
        x = Utils::Math::Lerp(-m_StepLength * 0.5f, m_StepLength * 0.5f, t);
        y = 0.0f;
    } else {
        // Phase de swing (pied en l'air)
        float t = (cycleTime - 0.5f) * 2.0f; // [0, 1]
        
        // Trajet parabolique
        x = Utils::Math::Lerp(m_StepLength * 0.5f, -m_StepLength * 0.5f, t);
        y = m_StepHeight * std::sin(Utils::Math::PI * t);
    }
    
    return glm::vec2(x, y);
}

float WalkCycle::GetBodyHeight(float time) const {
    // Le corps monte légèrement quand les deux pieds sont au sol (mid-stance)
    float cycleTime = std::fmod(time * m_Frequency, 1.0f);
    
    // Double oscillation par cycle (une pour chaque pas)
    return m_StepHeight * 0.3f * std::abs(std::sin(Utils::Math::TWO_PI * cycleTime));
}

// ========== BreathingMotion ==========

BreathingMotion::BreathingMotion(float rate, float depth)
    : m_Rate(rate)
    , m_Depth(depth)
{}

float BreathingMotion::GetExpansion(float time) const {
    // Fréquence en Hz (respirations/minute → Hz)
    float frequency = m_Rate / 60.0f;
    
    // Oscillation sinusoïdale centrée sur 1.0
    float expansion = 1.0f + (m_Depth / 100.0f) * std::sin(Utils::Math::TWO_PI * frequency * time);
    
    return expansion;
}

float BreathingMotion::GetVerticalOffset(float time) const {
    float frequency = m_Rate / 60.0f;
    
    // Mouvement vertical (épaules montent légèrement)
    return m_Depth * 0.5f * std::sin(Utils::Math::TWO_PI * frequency * time);
}

} // namespace Core