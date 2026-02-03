/**
 * @file Chain.cpp
 * @brief Implémentation de la chaîne cinématique
 */

#include "Chain.hpp"
#include "../Utils/Math.hpp"
#include <algorithm>

namespace Core {

Chain::Chain() {
    // Initialisation avec un joint de base à l'origine
    m_Joints.push_back(Joint(glm::vec2(0.0f, 0.0f)));
}

Chain::Chain(const glm::vec2& basePosition) {
    m_Joints.push_back(Joint(basePosition));
}

void Chain::AddSegment(float length, bool constrainAngle,
                       float minAngle, float maxAngle) {
    // Créer le nouveau segment
    m_Segments.push_back(Segment(length));
    
    // Créer le nouveau joint au bout du segment
    Joint newJoint;
    
    // Position initiale: prolongement droit depuis le dernier joint
    const glm::vec2& lastPos = m_Joints.back().position;
    newJoint.position = lastPos + glm::vec2(length, 0.0f);
    
    // Contraintes d'angle
    newJoint.constrained = constrainAngle;
    newJoint.minAngle = minAngle;
    newJoint.maxAngle = maxAngle;
    newJoint.angle = 0.0f;
    
    m_Joints.push_back(newJoint);
}

void Chain::UpdatePositions() {
    // Forward Kinematics: calcule les positions depuis la base
    for (size_t i = 1; i < m_Joints.size(); ++i) {
        const glm::vec2& prevPos = m_Joints[i - 1].position;
        float segmentLength = m_Segments[i - 1].length;
        
        // Direction depuis l'angle du joint précédent
        glm::vec2 direction = Utils::Math::AngleToVector(m_Joints[i - 1].angle);
        
        // Nouvelle position = position précédente + direction * longueur
        m_Joints[i].position = prevPos + direction * segmentLength;
    }
}

void Chain::SetBasePosition(const glm::vec2& position) {
    glm::vec2 delta = position - m_Joints[0].position;
    
    // Déplacer tous les joints du même delta
    for (auto& joint : m_Joints) {
        joint.position += delta;
    }
}

const glm::vec2& Chain::GetEndEffectorPosition() const {
    return m_Joints.back().position;
}

void Chain::SetJointPosition(size_t index, const glm::vec2& position) {
    if (index < m_Joints.size()) {
        m_Joints[index].position = position;
    }
}

float Chain::GetTotalLength() const {
    float total = 0.0f;
    for (const auto& segment : m_Segments) {
        total += segment.length;
    }
    return total;
}

void Chain::Reset() {
    // Remet la chaîne en position droite horizontale
    glm::vec2 currentPos = m_Joints[0].position;
    
    for (size_t i = 0; i < m_Segments.size(); ++i) {
        m_Joints[i].angle = 0.0f;
        currentPos.x += m_Segments[i].length;
        m_Joints[i + 1].position = currentPos;
    }
}

void Chain::ApplyConstraints() {
    for (auto& joint : m_Joints) {
        if (joint.constrained) {
            // Limiter l'angle entre min et max
            joint.angle = Utils::Math::Clamp(joint.angle, 
                                            joint.minAngle, 
                                            joint.maxAngle);
        }
    }
}

bool Chain::IsReachable(const glm::vec2& target) const {
    float distance = Utils::Math::Distance(GetBasePosition(), target);
    return distance <= GetTotalLength();
}

void Chain::CalculateAngles() {
    // Recalcule les angles depuis les positions actuelles
    for (size_t i = 0; i < m_Segments.size(); ++i) {
        glm::vec2 direction = m_Joints[i + 1].position - m_Joints[i].position;
        m_Joints[i].angle = Utils::Math::VectorAngle(direction);
    }
}

} // namespace Core