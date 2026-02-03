/**
 * @file App.cpp
 * @brief Implémentation de la classe Application
 */

#include "App.hpp"
#include "GUI.hpp"
#include "../Core/Chain.hpp"
#include "../Core/Skeleton.hpp"
#include "../Core/IKSolver.hpp"
#include "../Core/ProceduralMotion.hpp"
#include "../Utils/Timer.hpp"
#include "../Utils/Math.hpp"

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

#include <iostream>

App::App()
    : m_Window(nullptr)
    , m_Renderer(nullptr)
    , m_ShouldClose(false)
    , m_IKEnabled(true)
    , m_MotionEnabled(false)
    , m_TargetPosition(640.0f, 360.0f)
    , m_DraggingTarget(false)
{}

App::~App() {
    Shutdown();
}

bool App::Initialize() {
    std::cout << "=== Initialisation de Procedural Animation Tool ===" << std::endl;
    
    // Initialiser SDL
    if (!InitializeSDL()) {
        return false;
    }
    
    // Initialiser ImGui
    if (!InitializeImGui()) {
        return false;
    }
    
    // Initialiser les composants métier
    InitializeComponents();
    
    std::cout << "✓ Initialisation réussie" << std::endl;
    return true;
}

bool App::InitializeSDL() {
    std::cout << "→ Initialisation SDL3..." << std::endl;
    
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Échec SDL_Init: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Créer la fenêtre
    m_Window = SDL_CreateWindow(
        WINDOW_TITLE.c_str(),
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_RESIZABLE
    );
    
    if (!m_Window) {
        std::cerr << "Échec SDL_CreateWindow: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Créer le renderer
    m_Renderer = SDL_CreateRenderer(m_Window, nullptr);
    
    if (!m_Renderer) {
        std::cerr << "Échec SDL_CreateRenderer: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Configuration du renderer
    SDL_SetRenderVSync(m_Renderer, 1); // VSync activé pour 60 FPS
    
    std::cout << "  ✓ SDL3 initialisé" << std::endl;
    return true;
}

bool App::InitializeImGui() {
    std::cout << "→ Initialisation ImGui..." << std::endl;
    
    // Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    
    // Configuration
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Style
    ImGui::StyleColorsDark();
    
    // Personnalisation du thème
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 6.0f;
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    
    // Couleurs personnalisées (thème professionnel)
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.12f, 0.95f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.25f, 0.35f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.25f, 0.30f, 0.40f, 1.00f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.30f, 0.40f, 0.55f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.35f, 0.50f, 0.70f, 1.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.25f, 0.30f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.40f, 0.50f, 0.70f, 1.00f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.50f, 0.65f, 0.85f, 1.00f);
    
    // Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForSDLRenderer(m_Window, m_Renderer);
    ImGui_ImplSDLRenderer3_Init(m_Renderer);
    
    std::cout << "  ✓ ImGui initialisé" << std::endl;
    return true;
}

void App::InitializeComponents() {
    std::cout << "→ Initialisation des composants..." << std::endl;
    
    // Timer
    m_Timer = std::make_unique<Utils::Timer>();
    
    // Créer une chaîne cinématique par défaut
    m_Chain = std::make_unique<Core::Chain>(glm::vec2(200.0f, 360.0f));
    
    // Ajouter 4 segments (bras à 3 articulations)
    m_Chain->AddSegment(100.0f, true, -2.8f, 2.8f);  // Segment 1: contrainte ±160°
    m_Chain->AddSegment(80.0f, true, -2.5f, 0.1f);   // Segment 2: contrainte (coude)
    m_Chain->AddSegment(60.0f, true, -2.0f, 2.0f);   // Segment 3: contrainte
    m_Chain->AddSegment(40.0f, false);                // Segment 4: libre
    
    // Personnaliser les couleurs des segments
    m_Chain->GetSegment(0).color = glm::vec3(0.8f, 0.3f, 0.3f); // Rouge
    m_Chain->GetSegment(1).color = glm::vec3(0.3f, 0.8f, 0.3f); // Vert
    m_Chain->GetSegment(2).color = glm::vec3(0.3f, 0.3f, 0.8f); // Bleu
    m_Chain->GetSegment(3).color = glm::vec3(0.8f, 0.8f, 0.3f); // Jaune
    
    // Solveur IK
    m_IKSolver = std::make_unique<Core::IKSolver>(Core::IKMethod::FABRIK);
    m_IKSolver->SetMaxIterations(15);
    m_IKSolver->SetTolerance(1.0f);
    
    // Mouvement procédural
    m_ProceduralMotion = std::make_unique<Core::ProceduralMotion>();
    m_ProceduralMotion->SetMotionType(Core::MotionType::IDLE);
    m_ProceduralMotion->SetEnabled(false);
    
    // Paramètres par défaut
    Core::MotionParameters params;
    params.frequency = 0.5f;
    params.amplitude = 5.0f;
    params.speed = 1.0f;
    m_ProceduralMotion->SetParameters(params);
    
    // Squelette (optionnel, pour futur)
    m_Skeleton = std::make_unique<Core::Skeleton>("MainSkeleton");
    
    // Interface utilisateur
    m_GUI = std::make_unique<GUI>(this);
    
    std::cout << "  ✓ Composants initialisés" << std::endl;
}

void App::Run() {
    std::cout << "\n=== Lancement de la boucle principale ===" << std::endl;
    
    m_Timer->Reset();
    
    while (!m_ShouldClose) {
        // Mise à jour du timer
        m_Timer->Update();
        float deltaTime = m_Timer->GetDeltaTime();
        
        // Traiter les événements
        ProcessEvents();
        
        // Mise à jour de la logique
        Update(deltaTime);
        
        // Rendu
        Render();
    }
    
    std::cout << "\n=== Fermeture de l'application ===" << std::endl;
}

void App::ProcessEvents() {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        // Passer l'événement à ImGui
        ImGui_ImplSDL3_ProcessEvent(&event);
        
        switch (event.type) {
            case SDL_EVENT_QUIT:
                m_ShouldClose = true;
                break;
                
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            case SDL_EVENT_MOUSE_BUTTON_UP:
            case SDL_EVENT_MOUSE_MOTION:
                HandleMouseInput(event);
                break;
                
            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP:
                HandleKeyboardInput(event);
                break;
        }
    }
}

void App::HandleMouseInput(const SDL_Event& event) {
    ImGuiIO& io = ImGui::GetIO();
    
    // Ne pas traiter si la souris est sur l'interface ImGui
    if (io.WantCaptureMouse) return;
    
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.button == SDL_BUTTON_LEFT) {
        // Clic gauche: déplacer la cible
        m_DraggingTarget = true;
        m_TargetPosition = ScreenToWorld(static_cast<int>(event.button.x), 
                                        static_cast<int>(event.button.y));
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) {
        m_DraggingTarget = false;
    }
    else if (event.type == SDL_EVENT_MOUSE_MOTION && m_DraggingTarget) {
        // Déplacer la cible pendant le drag
        m_TargetPosition = ScreenToWorld(static_cast<int>(event.motion.x), 
                                        static_cast<int>(event.motion.y));
    }
}

void App::HandleKeyboardInput(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
            case SDLK_ESCAPE:
                m_ShouldClose = true;
                break;
                
            case SDLK_SPACE:
                // Toggle IK
                m_IKEnabled = !m_IKEnabled;
                break;
                
            case SDLK_M:
                // Toggle Motion
                m_MotionEnabled = !m_MotionEnabled;
                m_ProceduralMotion->SetEnabled(m_MotionEnabled);
                break;
                
            case SDLK_R:
                // Reset
                m_Chain->Reset();
                m_ProceduralMotion->Reset();
                break;
        }
    }
}

void App::Update(float deltaTime) {
    // Mise à jour du mouvement procédural
    if (m_MotionEnabled) {
        m_ProceduralMotion->Update(*m_Chain, deltaTime);
    }
    
    // Mise à jour de l'IK
    if (m_IKEnabled && !m_MotionEnabled) {
        m_IKSolver->Solve(*m_Chain, m_TargetPosition);
    }
}

void App::Render() {
    // Début du frame ImGui
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    
    // Interface utilisateur
    m_GUI->Render(m_Chain.get(), m_IKSolver.get(), m_ProceduralMotion.get(), m_Timer.get());
    
    // Clear de l'écran
    SDL_SetRenderDrawColor(m_Renderer, 18, 18, 22, 255); // Fond sombre
    SDL_RenderClear(m_Renderer);
    
    // Rendu de la scène
    RenderChain();
    RenderTarget();
    
    // Rendu ImGui
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), m_Renderer);
    
    // Présenter
    SDL_RenderPresent(m_Renderer);
}

void App::RenderChain() {
    if (!m_Chain) return;
    
    // Dessiner les segments
    for (size_t i = 0; i < m_Chain->GetSegmentCount(); ++i) {
        const Core::Joint& joint1 = m_Chain->GetJoint(i);
        const Core::Joint& joint2 = m_Chain->GetJoint(i + 1);
        const Core::Segment& segment = m_Chain->GetSegment(i);
        
        glm::vec2 p1 = WorldToScreen(joint1.position);
        glm::vec2 p2 = WorldToScreen(joint2.position);
        
        // Couleur du segment
        SDL_SetRenderDrawColor(m_Renderer,
            static_cast<Uint8>(segment.color.r * 255),
            static_cast<Uint8>(segment.color.g * 255),
            static_cast<Uint8>(segment.color.b * 255),
            255
        );
        
        // Dessiner une ligne épaisse (multiple lignes parallèles)
        int thickness = static_cast<int>(segment.thickness);
        for (int offset = -thickness/2; offset <= thickness/2; ++offset) {
            SDL_RenderLine(m_Renderer,
                p1.x + offset, p1.y,
                p2.x + offset, p2.y
            );
        }
    }
    
    // Dessiner les joints (cercles)
    for (size_t i = 0; i < m_Chain->GetJointCount(); ++i) {
        const Core::Joint& joint = m_Chain->GetJoint(i);
        glm::vec2 p = WorldToScreen(joint.position);
        
        // Couleur: base = blanc, autres = gris
        if (i == 0) {
            SDL_SetRenderDrawColor(m_Renderer, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(m_Renderer, 150, 150, 150, 255);
        }
        
        // Dessiner cercle (approximation avec lignes)
        int radius = (i == 0) ? 8 : 6;
        for (int angle = 0; angle < 360; angle += 10) {
            float rad1 = Utils::Math::DegreesToRadians(static_cast<float>(angle));
            float rad2 = Utils::Math::DegreesToRadians(static_cast<float>(angle + 10));
            
            int x1 = static_cast<int>(p.x + radius * std::cos(rad1));
            int y1 = static_cast<int>(p.y + radius * std::sin(rad1));
            int x2 = static_cast<int>(p.x + radius * std::cos(rad2));
            int y2 = static_cast<int>(p.y + radius * std::sin(rad2));
            
            SDL_RenderLine(m_Renderer, x1, y1, x2, y2);
        }
    }
}

void App::RenderTarget() {
    if (!m_IKEnabled) return;
    
    glm::vec2 p = WorldToScreen(m_TargetPosition);
    
    // Dessiner croix de visée
    SDL_SetRenderDrawColor(m_Renderer, 255, 100, 100, 255); // Rouge
    
    int size = 15;
    // Ligne horizontale
    SDL_RenderLine(m_Renderer, 
        static_cast<int>(p.x - size), static_cast<int>(p.y),
        static_cast<int>(p.x + size), static_cast<int>(p.y)
    );
    // Ligne verticale
    SDL_RenderLine(m_Renderer,
        static_cast<int>(p.x), static_cast<int>(p.y - size),
        static_cast<int>(p.x), static_cast<int>(p.y + size)
    );
    
    // Cercle externe
    int radius = 10;
    for (int angle = 0; angle < 360; angle += 5) {
        float rad1 = Utils::Math::DegreesToRadians(static_cast<float>(angle));
        float rad2 = Utils::Math::DegreesToRadians(static_cast<float>(angle + 5));
        
        int x1 = static_cast<int>(p.x + radius * std::cos(rad1));
        int y1 = static_cast<int>(p.y + radius * std::sin(rad1));
        int x2 = static_cast<int>(p.x + radius * std::cos(rad2));
        int y2 = static_cast<int>(p.y + radius * std::sin(rad2));
        
        SDL_RenderLine(m_Renderer, x1, y1, x2, y2);
    }
}

glm::vec2 App::ScreenToWorld(int x, int y) const {
    // Conversion simple (pas de caméra pour l'instant)
    return glm::vec2(static_cast<float>(x), static_cast<float>(y));
}

glm::vec2 App::WorldToScreen(const glm::vec2& worldPos) const {
    // Conversion simple
    return worldPos;
}

void App::Shutdown() {
    std::cout << "→ Nettoyage..." << std::endl;
    
    // Nettoyer ImGui
    if (m_Renderer) {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }
    
    // Nettoyer SDL
    if (m_Renderer) {
        SDL_DestroyRenderer(m_Renderer);
        m_Renderer = nullptr;
    }
    
    if (m_Window) {
        SDL_DestroyWindow(m_Window);
        m_Window = nullptr;
    }
    
    SDL_Quit();
    
    std::cout << "✓ Nettoyage terminé" << std::endl;
}