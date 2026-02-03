/**
 * @file GUI.hpp
 * @brief Interface utilisateur ImGui professionnelle
 * @details Panneaux de contrôle pour:
 *          - Configuration de la chaîne
 *          - Paramètres IK
 *          - Mouvements procéduraux
 *          - Statistiques de performance
 */

#ifndef SRC_GUI_HPP
#define SRC_GUI_HPP

#include <string>

// Forward declarations
class App;
namespace Core {
    class Chain;
    class IKSolver;
    class ProceduralMotion;
}
namespace Utils {
    class Timer;
}

/**
 * @class GUI
 * @brief Gestionnaire d'interface utilisateur
 */
class GUI {
public:
    /**
     * @brief Constructeur
     * @param app Pointeur vers l'application parente
     */
    GUI(App* app);
    
    /**
     * @brief Destructeur
     */
    ~GUI();
    
    /**
     * @brief Rendu de l'interface complète
     * @param chain Chaîne cinématique à afficher/contrôler
     * @param solver Solveur IK
     * @param motion Générateur de mouvements
     * @param timer Timer pour statistiques
     */
    void Render(Core::Chain* chain, Core::IKSolver* solver, 
                Core::ProceduralMotion* motion, Utils::Timer* timer);
    
private:
    App* m_App; ///< Référence à l'application
    
    // État de l'interface
    bool m_ShowDemoWindow;          ///< Afficher la démo ImGui
    bool m_ShowChainPanel;          ///< Panneau de configuration de chaîne
    bool m_ShowIKPanel;             ///< Panneau IK
    bool m_ShowMotionPanel;         ///< Panneau mouvements procéduraux
    bool m_ShowStatsPanel;          ///< Panneau statistiques
    bool m_ShowHelpPanel;           ///< Panneau d'aide
    
    // ========== PANNEAUX ==========
    
    /**
     * @brief Barre de menu principale
     */
    void RenderMenuBar();
    
    /**
     * @brief Panneau de configuration de la chaîne
     */
    void RenderChainPanel(Core::Chain* chain);
    
    /**
     * @brief Panneau de contrôle IK
     */
    void RenderIKPanel(Core::IKSolver* solver);
    
    /**
     * @brief Panneau de mouvements procéduraux
     */
    void RenderMotionPanel(Core::ProceduralMotion* motion);
    
    /**
     * @brief Panneau de statistiques de performance
     */
    void RenderStatsPanel(Utils::Timer* timer, Core::IKSolver* solver);
    
    /**
     * @brief Panneau d'aide et raccourcis clavier
     */
    void RenderHelpPanel();
    
    /**
     * @brief Affichage d'informations en overlay (coin de l'écran)
     */
    void RenderOverlay(Utils::Timer* timer);
    
    // ========== UTILITAIRES GUI ==========
    
    /**
     * @brief Dessine un slider avec label et unité
     */
    bool SliderWithUnit(const char* label, float* value, float min, float max, 
                       const char* unit, const char* format = "%.2f");
    
    /**
     * @brief Dessine une section repliable avec style
     */
    bool StyledHeader(const char* label, bool defaultOpen = true);
    
    /**
     * @brief Affiche un tooltip d'aide au survol
     */
    void HelpMarker(const char* desc);
};

#endif // SRC_GUI_HPP