/**
 * @file IKSolver.cpp
 * @brief Implémentation des algorithmes d'animation inverse
 */

#include "IKSolver.hpp"
#include "../Utils/Math.hpp"

namespace Core {

IKSolver::IKSolver(IKMethod method)
    : m_Method(method)
    , m_MaxIterations(10)
    , m_Tolerance(0.5f)
    , m_LastIterationCount(0)
    , m_LastError(0.0f)
{}

bool IKSolver::Solve(Chain& chain, const glm::vec2& target) {
    // Vérifier si la cible est atteignable
    if (!chain.IsReachable(target)) {
        // Cible trop loin: étendre la chaîne au maximum vers la cible
        glm::vec2 direction = glm::normalize(target - chain.GetBasePosition());
        glm::vec2 currentPos = chain.GetBasePosition();
        
        for (size_t i = 0; i < chain.GetSegmentCount(); ++i) {
            float length = chain.GetSegment(i).length;
            currentPos += direction * length;
            chain.SetJointPosition(i + 1, currentPos);
        }
        
        m_LastError = Utils::Math::Distance(chain.GetEndEffectorPosition(), target);
        m_LastIterationCount = 0;
        return false;
    }
    
    // Résoudre avec la méthode choisie
    bool converged = false;
    if (m_Method == IKMethod::FABRIK) {
        converged = SolveFABRIK(chain, target);
    } else {
        converged = SolveCCD(chain, target);
    }
    
    // Appliquer les contraintes d'angle
    chain.ApplyConstraints();
    
    return converged;
}

bool IKSolver::SolveFABRIK(Chain& chain, const glm::vec2& target) {
    glm::vec2 basePosition = chain.GetBasePosition();
    m_LastIterationCount = 0;
    
    for (int iteration = 0; iteration < m_MaxIterations; ++iteration) {
        m_LastIterationCount++;
        
        // Vérifier la convergence
        float distance = Utils::Math::Distance(chain.GetEndEffectorPosition(), target);
        m_LastError = distance;
        
        if (distance < m_Tolerance) {
            return true; // Convergé!
        }
        
        // PHASE BACKWARD: Cible → Base
        FABRIKBackward(chain, target);
        
        // PHASE FORWARD: Base → Cible
        FABRIKForward(chain, basePosition);
    }
    
    return false; // Non convergé après max itérations
}

void IKSolver::FABRIKBackward(Chain& chain, const glm::vec2& target) {
    // Placer l'effecteur final à la cible
    chain.SetJointPosition(chain.GetJointCount() - 1, target);
    
    // Remonter vers la base
    for (int i = static_cast<int>(chain.GetJointCount()) - 2; i >= 0; --i) {
        glm::vec2 currentPos = chain.GetJoint(i).position;
        glm::vec2 nextPos = chain.GetJoint(i + 1).position;
        
        float segmentLength = chain.GetSegment(i).length;
        
        // Direction: du joint suivant vers le joint actuel
        glm::vec2 direction = glm::normalize(currentPos - nextPos);
        
        // Nouvelle position = nextPos + direction * longueur
        glm::vec2 newPos = nextPos + direction * segmentLength;
        chain.SetJointPosition(i, newPos);
    }
}

void IKSolver::FABRIKForward(Chain& chain, const glm::vec2& basePosition) {
    // Replacer la base à sa position fixe
    chain.SetJointPosition(0, basePosition);
    
    // Descendre vers l'effecteur final
    for (size_t i = 0; i < chain.GetSegmentCount(); ++i) {
        glm::vec2 currentPos = chain.GetJoint(i).position;
        glm::vec2 nextPos = chain.GetJoint(i + 1).position;
        
        float segmentLength = chain.GetSegment(i).length;
        
        // Direction: du joint actuel vers le joint suivant
        glm::vec2 direction = glm::normalize(nextPos - currentPos);
        
        // Nouvelle position = currentPos + direction * longueur
        glm::vec2 newPos = currentPos + direction * segmentLength;
        chain.SetJointPosition(i + 1, newPos);
    }
}

bool IKSolver::SolveCCD(Chain& chain, const glm::vec2& target) {
    // Algorithme CCD: itérer sur chaque joint depuis la fin
    glm::vec2 basePosition = chain.GetBasePosition();
    m_LastIterationCount = 0;
    
    for (int iteration = 0; iteration < m_MaxIterations; ++iteration) {
        m_LastIterationCount++;
        
        // Vérifier la convergence
        float distance = Utils::Math::Distance(chain.GetEndEffectorPosition(), target);
        m_LastError = distance;
        
        if (distance < m_Tolerance) {
            return true;
        }
        
        // Pour chaque joint (sauf l'effecteur final), du plus proche de la cible au plus proche de la base
        for (int i = static_cast<int>(chain.GetJointCount()) - 2; i >= 0; --i) {
            glm::vec2 jointPos = chain.GetJoint(i).position;
            glm::vec2 endPos = chain.GetEndEffectorPosition();
            
            // Vecteurs depuis le joint
            glm::vec2 toEnd = endPos - jointPos;
            glm::vec2 toTarget = target - jointPos;
            
            // Calculer l'angle de rotation nécessaire
            float angle = Utils::Math::AngleBetween(toEnd, toTarget);
            
            // Déterminer le sens de rotation (produit vectoriel en 2D)
            float cross = toEnd.x * toTarget.y - toEnd.y * toTarget.x;
            if (cross < 0) angle = -angle;
            
            // Appliquer la rotation
            chain.GetJoint(i).angle += angle;
            
            // Mettre à jour les positions
            chain.UpdatePositions();
        }
    }
    
    return false;
}

} // namespace Core