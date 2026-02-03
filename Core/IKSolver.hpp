/**
 * @file IKSolver.hpp
 * @brief Solveur d'animation inverse (Inverse Kinematics)
 * @details Implémente l'algorithme FABRIK (Forward And Backward Reaching IK)
 *          pour résoudre les chaînes cinématiques
 * 
 * Algorithme FABRIK:
 * 1. Phase BACKWARD: Partir de la cible, remonter vers la base
 * 2. Phase FORWARD: Partir de la base (fixe), redescendre vers la cible
 * 3. Répéter jusqu'à convergence ou max itérations
 * 
 * Référence: Aristidou, A., & Lasenby, J. (2011). FABRIK: A fast, iterative 
 *            solver for the Inverse Kinematics problem.
 */

#ifndef CORE_IKSOLVER_HPP
#define CORE_IKSOLVER_HPP

#include "Chain.hpp"
#include "../thirdparty/glm/glm.hpp"

namespace Core {

/**
 * @enum IKMethod
 * @brief Méthodes de résolution IK disponibles
 */
enum class IKMethod {
    FABRIK,     ///< Forward And Backward Reaching Inverse Kinematics
    CCD         ///< Cyclic Coordinate Descent (plus simple, moins précis)
};

/**
 * @class IKSolver
 * @brief Résolveur d'animation inverse
 */
class IKSolver {
public:
    /**
     * @brief Constructeur
     * @param method Méthode de résolution à utiliser
     */
    IKSolver(IKMethod method = IKMethod::FABRIK);
    
    /**
     * @brief Résout l'IK pour atteindre une cible
     * @param chain Chaîne cinématique à résoudre (modifiée in-place)
     * @param target Position de la cible à atteindre
     * @return true si la solution a convergé
     */
    bool Solve(Chain& chain, const glm::vec2& target);
    
    /**
     * @brief Définit le nombre maximum d'itérations
     * @param maxIterations Nombre d'itérations (défaut: 10)
     */
    void SetMaxIterations(int maxIterations) { m_MaxIterations = maxIterations; }
    
    /**
     * @brief Définit la tolérance de convergence
     * @param tolerance Distance acceptable à la cible (défaut: 0.5)
     */
    void SetTolerance(float tolerance) { m_Tolerance = tolerance; }
    
    /**
     * @brief Récupère le nombre d'itérations de la dernière résolution
     */
    int GetLastIterationCount() const { return m_LastIterationCount; }
    
    /**
     * @brief Récupère la distance finale à la cible
     */
    float GetLastError() const { return m_LastError; }
    
    /**
     * @brief Change la méthode de résolution
     */
    void SetMethod(IKMethod method) { m_Method = method; }
    
private:
    IKMethod m_Method;              ///< Méthode de résolution
    int m_MaxIterations;            ///< Nombre max d'itérations
    float m_Tolerance;              ///< Tolérance de convergence (pixels)
    
    int m_LastIterationCount;       ///< Itérations de la dernière résolution
    float m_LastError;              ///< Erreur finale
    
    /**
     * @brief Algorithme FABRIK
     */
    bool SolveFABRIK(Chain& chain, const glm::vec2& target);
    
    /**
     * @brief Algorithme CCD (Cyclic Coordinate Descent)
     */
    bool SolveCCD(Chain& chain, const glm::vec2& target);
    
    /**
     * @brief Phase BACKWARD de FABRIK
     * @details Part de la cible, remonte vers la base
     */
    void FABRIKBackward(Chain& chain, const glm::vec2& target);
    
    /**
     * @brief Phase FORWARD de FABRIK
     * @details Part de la base (fixe), redescend vers la cible
     */
    void FABRIKForward(Chain& chain, const glm::vec2& basePosition);
};

} // namespace Core

#endif // CORE_IKSOLVER_HPP