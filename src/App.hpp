/**
 * @file App.hpp
 * @brief Classe principale de l'application
 * @details Gère le cycle de vie de l'application:
 *          - Initialisation SDL3/ImGui
 *          - Boucle de rendu
 *          - Gestion des événements
 *          - Coordination entre Core et GUI
 */

#ifndef SRC_APP_HPP
#define SRC_APP_HPP

#include <SDL3/SDL.h>
#include <memory>
#include <string>
#include "../thirdparty/glm/glm.hpp"

// Forward declarations
class GUI;
namespace Core {
    class Chain;
    class Skeleton;
    class IKSolver;
    class ProceduralMotion;
}
namespace Utils {
    class Timer;
}

/**
 * @class App
 * @brief Application principale - Point central de coordination
 */
class App {
public:
    /**
     * @brief Constructeur
     */
    App();
    
    /**
     * @brief Destructeur
     */
    ~App();
    
    // Empêcher la copie
    App(const App&) = delete;
    App& operator=(const App&) = delete;
    
    /**
     * @brief Initialise l'application
     * @return true si succès, false sinon
     */
    bool Initialize();
    
    /**
     * @brief Lance la boucle principale
     */
    void Run();
    
    /**
     * @brief Arrête proprement l'application
     */
    void Shutdown();
    
    /**
     * @brief Vérifie si l'application doit se fermer
     */
    bool ShouldClose() const { return m_ShouldClose; }
    
    /**
     * @brief Demande la fermeture de l'application
     */
    void RequestClose() { m_ShouldClose = true; }
    
    /**
     * @brief Récupère la fenêtre SDL
     */
    SDL_Window* GetWindow() const { return m_Window; }
    
    /**
     * @brief Récupère le renderer SDL
     */
    SDL_Renderer* GetRenderer() const { return m_Renderer; }
    
private:
    // ========== SDL & RENDU ==========
    SDL_Window* m_Window;           ///< Fenêtre principale
    SDL_Renderer* m_Renderer;       ///< Renderer SDL3
    
    // Configuration de la fenêtre
    static constexpr int WINDOW_WIDTH = 1280;
    static constexpr int WINDOW_HEIGHT = 720;
    const std::string WINDOW_TITLE = "Procedural Animation Tool";
    
    // ========== COMPOSANTS ==========
    std::unique_ptr<GUI> m_GUI;                             ///< Interface utilisateur
    std::unique_ptr<Utils::Timer> m_Timer;                  ///< Gestionnaire de temps
    std::unique_ptr<Core::Chain> m_Chain;                   ///< Chaîne cinématique
    std::unique_ptr<Core::Skeleton> m_Skeleton;             ///< Squelette (optionnel)
    std::unique_ptr<Core::IKSolver> m_IKSolver;            ///< Solveur IK
    std::unique_ptr<Core::ProceduralMotion> m_ProceduralMotion; ///< Générateur de mouvements
    
    // ========== ÉTAT DE L'APPLICATION ==========
    bool m_ShouldClose;             ///< Flag de fermeture
    bool m_IKEnabled;               ///< IK actif ou non
    bool m_MotionEnabled;           ///< Motion procédurale active
    glm::vec2 m_TargetPosition;     ///< Position de la cible IK
    bool m_DraggingTarget;          ///< Utilisateur déplace la cible
    
    // ========== MÉTHODES PRIVÉES ==========
    
    /**
     * @brief Initialise SDL3
     */
    bool InitializeSDL();
    
    /**
     * @brief Initialise ImGui
     */
    bool InitializeImGui();
    
    /**
     * @brief Initialise les composants métier (Chain, IK, etc.)
     */
    void InitializeComponents();
    
    /**
     * @brief Gère les événements SDL (clavier, souris)
     */
    void ProcessEvents();
    
    /**
     * @brief Met à jour la logique de l'application
     * @param deltaTime Temps écoulé depuis la dernière frame
     */
    void Update(float deltaTime);
    
    /**
     * @brief Effectue le rendu
     */
    void Render();
    
    /**
     * @brief Rendu de la chaîne cinématique
     */
    void RenderChain();
    
    /**
     * @brief Rendu de la cible IK
     */
    void RenderTarget();
    
    /**
     * @brief Gère les entrées souris pour l'interaction
     */
    void HandleMouseInput(const SDL_Event& event);
    
    /**
     * @brief Gère les entrées clavier
     */
    void HandleKeyboardInput(const SDL_Event& event);
    
    /**
     * @brief Convertit coordonnées écran → monde
     */
    glm::vec2 ScreenToWorld(int x, int y) const;
    
    /**
     * @brief Convertit coordonnées monde → écran
     */
    glm::vec2 WorldToScreen(const glm::vec2& worldPos) const;
};

#endif // SRC_APP_HPP