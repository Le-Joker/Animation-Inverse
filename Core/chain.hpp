/**
 * @file Chain.hpp
 * @brief Chaîne cinématique pour l'animation inverse (IK)
 * @details Représente une séquence de segments articulés (os) connectés
 *          Utilisé comme base pour l'algorithme IK
 */

#ifndef CORE_CHAIN_HPP
#define CORE_CHAIN_HPP

#include "../thirdparty/glm/glm.hpp"
#include <vector>
#include <string>

namespace Core {

/**
 * @struct Joint
 * @brief Représente une articulation dans la chaîne cinématique
 */
struct Joint {
    glm::vec2 position;      ///< Position absolue dans l'espace
    float angle;             ///< Angle de l'articulation (radians)
    float minAngle;          ///< Angle minimum autorisé (contrainte)
    float maxAngle;          ///< Angle maximum autorisé (contrainte)
    bool constrained;        ///< Si true, les limites d'angle sont appliquées
    
    /**
     * @brief Constructeur par défaut
     */
    Joint()
        : position(0.0f, 0.0f)
        , angle(0.0f)
        , minAngle(-3.14159f)
        , maxAngle(3.14159f)
        , constrained(false)
    {}
    
    /**
     * @brief Constructeur avec position
     */
    Joint(const glm::vec2& pos)
        : position(pos)
        , angle(0.0f)
        , minAngle(-3.14159f)
        , maxAngle(3.14159f)
        , constrained(false)
    {}
};

/**
 * @struct Segment
 * @brief Représente un os (segment) entre deux articulations
 */
struct Segment {
    float length;            ///< Longueur du segment
    float thickness;         ///< Épaisseur pour l'affichage
    glm::vec3 color;        ///< Couleur RGB [0-1]
    
    Segment()
        : length(50.0f)
        , thickness(5.0f)
        , color(0.8f, 0.8f, 0.8f)
    {}
    
    Segment(float len, float thick = 5.0f)
        : length(len)
        , thickness(thick)
        , color(0.8f, 0.8f, 0.8f)
    {}
};

/**
 * @class Chain
 * @brief Chaîne cinématique (série d'articulations et segments)
 * @details Structure fondamentale pour l'IK. Une chaîne possède:
 *          - N articulations (joints)
 *          - N-1 segments (bones)
 *          Exemple: Bras = [épaule, coude, poignet] = 3 joints, 2 segments
 */
class Chain {
public:
    /**
     * @brief Constructeur par défaut
     */
    Chain();
    
    /**
     * @brief Constructeur avec position de base
     * @param basePosition Position de l'articulation racine
     */
    Chain(const glm::vec2& basePosition);
    
    /**
     * @brief Ajoute un segment à la chaîne
     * @param length Longueur du segment
     * @param constrainAngle Si true, applique des limites d'angle
     * @param minAngle Angle minimum (si contraint)
     * @param maxAngle Angle maximum (si contraint)
     */
    void AddSegment(float length, bool constrainAngle = false,
                    float minAngle = -3.14159f, float maxAngle = 3.14159f);
    
    /**
     * @brief Met à jour les positions des joints depuis la base
     * @details Recalcule toutes les positions en fonction des angles
     *          (Forward Kinematics)
     */
    void UpdatePositions();
    
    /**
     * @brief Définit la position de base (racine)
     */
    void SetBasePosition(const glm::vec2& position);
    
    /**
     * @brief Récupère la position de base
     */
    const glm::vec2& GetBasePosition() const { return m_Joints[0].position; }
    
    /**
     * @brief Récupère la position de l'effecteur final (bout de la chaîne)
     */
    const glm::vec2& GetEndEffectorPosition() const;
    
    /**
     * @brief Définit directement la position d'un joint
     * @param index Index du joint
     * @param position Nouvelle position
     */
    void SetJointPosition(size_t index, const glm::vec2& position);
    
    /**
     * @brief Récupère un joint par index
     */
    Joint& GetJoint(size_t index) { return m_Joints[index]; }
    const Joint& GetJoint(size_t index) const { return m_Joints[index]; }
    
    /**
     * @brief Récupère un segment par index
     */
    Segment& GetSegment(size_t index) { return m_Segments[index]; }
    const Segment& GetSegment(size_t index) const { return m_Segments[index]; }
    
    /**
     * @brief Nombre de joints dans la chaîne
     */
    size_t GetJointCount() const { return m_Joints.size(); }
    
    /**
     * @brief Nombre de segments dans la chaîne
     */
    size_t GetSegmentCount() const { return m_Segments.size(); }
    
    /**
     * @brief Calcule la longueur totale de la chaîne
     */
    float GetTotalLength() const;
    
    /**
     * @brief Réinitialise la chaîne en position par défaut (droite)
     */
    void Reset();
    
    /**
     * @brief Applique les contraintes d'angle à tous les joints
     */
    void ApplyConstraints();
    
    /**
     * @brief Vérifie si une cible est atteignable
     * @param target Position de la cible
     * @return true si la distance est <= longueur totale
     */
    bool IsReachable(const glm::vec2& target) const;
    
private:
    std::vector<Joint> m_Joints;      ///< Liste des articulations
    std::vector<Segment> m_Segments;  ///< Liste des segments
    
    /**
     * @brief Calcule l'angle d'un segment depuis sa position
     */
    void CalculateAngles();
};

} // namespace Core

#endif // CORE_CHAIN_HPP