/**
 * @file Skeleton.hpp
 * @brief Structure hiérarchique de squelette
 * @details Gère plusieurs chaînes cinématiques connectées (ex: corps complet)
 *          Permet de créer des personnages articulés complexes
 */

#ifndef CORE_SKELETON_HPP
#define CORE_SKELETON_HPP

#include "chain.hpp"
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>

namespace Core {

/**
 * @class Skeleton
 * @brief Squelette composé de plusieurs chaînes cinématiques
 * @details Exemple: un personnage peut avoir:
 *          - 1 chaîne pour le bras gauche
 *          - 1 chaîne pour le bras droit
 *          - 1 chaîne pour la jambe gauche
 *          - 1 chaîne pour la jambe droite
 */
class Skeleton {
public:
    /**
     * @brief Constructeur
     * @param name Nom du squelette (ex: "Character", "Robot")
     */
    Skeleton(const std::string& name = "Skeleton");
    
    /**
     * @brief Ajoute une chaîne au squelette
     * @param name Nom de la chaîne (ex: "LeftArm", "RightLeg")
     * @param chain Chaîne cinématique
     */
    void AddChain(const std::string& name, const Chain& chain);
    
    /**
     * @brief Récupère une chaîne par nom
     * @return Pointeur vers la chaîne, nullptr si introuvable
     */
    Chain* GetChain(const std::string& name);
    const Chain* GetChain(const std::string& name) const;
    
    /**
     * @brief Récupère toutes les chaînes
     */
    const std::unordered_map<std::string, Chain>& GetChains() const {
        return m_Chains;
    }
    
    /**
     * @brief Supprime une chaîne
     */
    void RemoveChain(const std::string& name);
    
    /**
     * @brief Nombre de chaînes dans le squelette
     */
    size_t GetChainCount() const { return m_Chains.size(); }
    
    /**
     * @brief Définit la position globale du squelette
     * @details Déplace toutes les chaînes
     */
    void SetPosition(const glm::vec2& position);
    
    /**
     * @brief Récupère la position globale
     */
    const glm::vec2& GetPosition() const { return m_Position; }
    
    /**
     * @brief Réinitialise toutes les chaînes
     */
    void Reset();
    
    /**
     * @brief Nom du squelette
     */
    const std::string& GetName() const { return m_Name; }
    void SetName(const std::string& name) { m_Name = name; }
    
private:
    std::string m_Name;                              ///< Nom du squelette
    glm::vec2 m_Position;                            ///< Position globale
    std::unordered_map<std::string, Chain> m_Chains; ///< Chaînes nommées
};

} // namespace Core

#endif // CORE_SKELETON_HPP