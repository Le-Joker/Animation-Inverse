/**
 * @file GUI.cpp
 * @brief Implémentation de l'interface utilisateur ImGui
 */

#include "GUI.hpp"
#include "App.hpp"
#include "../Core/Chain.hpp"
#include "../Core/IKSolver.hpp"
#include "../Core/ProceduralMotion.hpp"
#include "../Utils/Timer.hpp"
#include "../Utils/Math.hpp"

#include <imgui.h>
#include <string>

GUI::GUI(App* app)
    : m_App(app)
    , m_ShowDemoWindow(false)
    , m_ShowChainPanel(true)
    , m_ShowIKPanel(true)
    , m_ShowMotionPanel(true)
    , m_ShowStatsPanel(true)
    , m_ShowHelpPanel(false)
{}

GUI::~GUI() {}

void GUI::Render(Core::Chain* chain, Core::IKSolver* solver, 
                 Core::ProceduralMotion* motion, Utils::Timer* timer) {
    
    // Barre de menu
    RenderMenuBar();
    
    // Panneaux principaux
    if (m_ShowChainPanel) RenderChainPanel(chain);
    if (m_ShowIKPanel) RenderIKPanel(solver);
    if (m_ShowMotionPanel) RenderMotionPanel(motion);
    if (m_ShowStatsPanel) RenderStatsPanel(timer, solver);
    if (m_ShowHelpPanel) RenderHelpPanel();
    
    // Overlay d'informations
    RenderOverlay(timer);
    
    // Démo ImGui (développement)
    if (m_ShowDemoWindow) {
        ImGui::ShowDemoWindow(&m_ShowDemoWindow);
    }
}

// ========== BARRE DE MENU ==========

void GUI::RenderMenuBar() {
    if (ImGui::BeginMainMenuBar()) {
        
        if (ImGui::BeginMenu("Fichier")) {
            if (ImGui::MenuItem("Quitter", "Esc")) {
                m_App->RequestClose();
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Affichage")) {
            ImGui::MenuItem("Chaîne", nullptr, &m_ShowChainPanel);
            ImGui::MenuItem("IK Solver", nullptr, &m_ShowIKPanel);
            ImGui::MenuItem("Mouvements", nullptr, &m_ShowMotionPanel);
            ImGui::MenuItem("Statistiques", nullptr, &m_ShowStatsPanel);
            ImGui::Separator();
            ImGui::MenuItem("Aide", "F1", &m_ShowHelpPanel);
            ImGui::MenuItem("Démo ImGui", nullptr, &m_ShowDemoWindow);
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Aide")) {
            if (ImGui::MenuItem("Raccourcis", "F1")) {
                m_ShowHelpPanel = !m_ShowHelpPanel;
            }
            ImGui::Separator();
            ImGui::MenuItem("À propos");
            ImGui::EndMenu();
        }
        
        // Titre centré
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() * 0.5f - 200.0f);
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), 
                          "PROCEDURAL ANIMATION TOOL");
        
        ImGui::EndMainMenuBar();
    }
}

// ========== PANNEAU CHAÎNE ==========

void GUI::RenderChainPanel(Core::Chain* chain) {
    if (!chain) return;
    
    ImGui::SetNextWindowPos(ImVec2(10, 30), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(350, 400), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Configuration de la Chaîne", &m_ShowChainPanel)) {
        
        // ===== INFORMATIONS GÉNÉRALES =====
        if (StyledHeader("Informations", true)) {
            ImGui::Text("Nombre de joints: %zu", chain->GetJointCount());
            ImGui::Text("Nombre de segments: %zu", chain->GetSegmentCount());
            ImGui::Text("Longueur totale: %.1f px", chain->GetTotalLength());
            
            glm::vec2 basePos = chain->GetBasePosition();
            ImGui::Text("Position base: (%.1f, %.1f)", basePos.x, basePos.y);
            
            glm::vec2 endPos = chain->GetEndEffectorPosition();
            ImGui::Text("Position effecteur: (%.1f, %.1f)", endPos.x, endPos.y);
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== POSITION DE BASE =====
        if (StyledHeader("Position de Base", true)) {
            static float basePos[2] = {200.0f, 360.0f};
            basePos[0] = chain->GetBasePosition().x;
            basePos[1] = chain->GetBasePosition().y;
            
            if (ImGui::DragFloat2("Position", basePos, 1.0f, 0.0f, 1280.0f, "%.0f")) {
                chain->SetBasePosition(glm::vec2(basePos[0], basePos[1]));
            }
            HelpMarker("Position fixe de la base de la chaîne");
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== SEGMENTS =====
        if (StyledHeader("Segments", true)) {
            
            for (size_t i = 0; i < chain->GetSegmentCount(); ++i) {
                ImGui::PushID(static_cast<int>(i));
                
                Core::Segment& segment = chain->GetSegment(i);
                
                std::string label = "Segment " + std::to_string(i + 1);
                if (ImGui::TreeNode(label.c_str())) {
                    
                    // Longueur
                    ImGui::PushItemWidth(150);
                    SliderWithUnit("Longueur", &segment.length, 10.0f, 200.0f, "px");
                    
                    // Épaisseur
                    SliderWithUnit("Épaisseur", &segment.thickness, 1.0f, 15.0f, "px");
                    
                    // Couleur
                    float color[3] = {segment.color.r, segment.color.g, segment.color.b};
                    if (ImGui::ColorEdit3("Couleur", color)) {
                        segment.color = glm::vec3(color[0], color[1], color[2]);
                    }
                    
                    ImGui::PopItemWidth();
                    
                    ImGui::TreePop();
                }
                
                ImGui::PopID();
            }
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== JOINTS (CONTRAINTES) =====
        if (StyledHeader("Contraintes Angulaires", false)) {
            
            for (size_t i = 0; i < chain->GetJointCount(); ++i) {
                ImGui::PushID(static_cast<int>(i + 100));
                
                Core::Joint& joint = chain->GetJoint(i);
                
                std::string label = "Joint " + std::to_string(i);
                if (i == 0) label += " (Base)";
                
                if (ImGui::TreeNode(label.c_str())) {
                    
                    ImGui::Checkbox("Contrainte active", &joint.constrained);
                    
                    if (joint.constrained) {
                        ImGui::PushItemWidth(150);
                        
                        float minDeg = Utils::Math::RadiansToDegrees(joint.minAngle);
                        float maxDeg = Utils::Math::RadiansToDegrees(joint.maxAngle);
                        
                        if (ImGui::SliderFloat("Min (deg)", &minDeg, -180.0f, 180.0f, "%.0f°")) {
                            joint.minAngle = Utils::Math::DegreesToRadians(minDeg);
                        }
                        
                        if (ImGui::SliderFloat("Max (deg)", &maxDeg, -180.0f, 180.0f, "%.0f°")) {
                            joint.maxAngle = Utils::Math::DegreesToRadians(maxDeg);
                        }
                        
                        ImGui::PopItemWidth();
                    }
                    
                    // Angle actuel
                    float currentDeg = Utils::Math::RadiansToDegrees(joint.angle);
                    ImGui::Text("Angle actuel: %.1f°", currentDeg);
                    
                    ImGui::TreePop();
                }
                
                ImGui::PopID();
            }
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== ACTIONS =====
        if (ImGui::Button("Réinitialiser Position", ImVec2(-1, 0))) {
            chain->Reset();
        }
        
    }
    ImGui::End();
}

// ========== PANNEAU IK ==========

void GUI::RenderIKPanel(Core::IKSolver* solver) {
    if (!solver) return;
    
    ImGui::SetNextWindowPos(ImVec2(370, 30), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(320, 280), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Inverse Kinematics", &m_ShowIKPanel)) {
        
        // ===== ACTIVATION =====
        static bool ikEnabled = true;
        if (ImGui::Checkbox("IK Activé", &ikEnabled)) {
            // Toggle via raccourci clavier géré dans App
        }
        ImGui::SameLine();
        HelpMarker("Active/désactive le solveur IK\nRaccourci: ESPACE");
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== MÉTHODE =====
        if (StyledHeader("Méthode de Résolution", true)) {
            static int methodIndex = 0;
            const char* methods[] = {"FABRIK", "CCD"};
            
            if (ImGui::Combo("Algorithme", &methodIndex, methods, 2)) {
                solver->SetMethod(methodIndex == 0 ? 
                    Core::IKMethod::FABRIK : Core::IKMethod::CCD);
            }
            
            if (methodIndex == 0) {
                ImGui::TextWrapped("FABRIK: Rapide et stable, converge bien");
            } else {
                ImGui::TextWrapped("CCD: Simple mais peut osciller");
            }
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== PARAMÈTRES =====
        if (StyledHeader("Paramètres", true)) {
            
            static int maxIter = 15;
            if (ImGui::SliderInt("Max Itérations", &maxIter, 1, 50)) {
                solver->SetMaxIterations(maxIter);
            }
            HelpMarker("Nombre maximum d'itérations par résolution");
            
            static float tolerance = 1.0f;
            if (SliderWithUnit("Tolérance", &tolerance, 0.1f, 10.0f, "px")) {
                solver->SetTolerance(tolerance);
            }
            HelpMarker("Distance acceptable à la cible (convergence)");
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== STATISTIQUES DERNIÈRE RÉSOLUTION =====
        if (StyledHeader("Dernière Résolution", true)) {
            ImGui::Text("Itérations: %d", solver->GetLastIterationCount());
            ImGui::Text("Erreur finale: %.2f px", solver->GetLastError());
            
            // Barre de progression de l'erreur
            float errorNormalized = std::min(solver->GetLastError() / 50.0f, 1.0f);
            ImGui::ProgressBar(errorNormalized, ImVec2(-1, 0), "");
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== AIDE =====
        ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), 
                          "Cliquez et glissez pour déplacer la cible");
        
    }
    ImGui::End();
}

// ========== PANNEAU MOUVEMENTS PROCÉDURAUX ==========

void GUI::RenderMotionPanel(Core::ProceduralMotion* motion) {
    if (!motion) return;
    
    ImGui::SetNextWindowPos(ImVec2(700, 30), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(350, 450), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Mouvements Procéduraux", &m_ShowMotionPanel)) {
        
        // ===== ACTIVATION =====
        bool enabled = motion->IsEnabled();
        if (ImGui::Checkbox("Motion Activée", &enabled)) {
            motion->SetEnabled(enabled);
        }
        ImGui::SameLine();
        HelpMarker("Active/désactive les mouvements procéduraux\nRaccourci: M");
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== TYPE DE MOUVEMENT =====
        if (StyledHeader("Type de Mouvement", true)) {
            
            static int typeIndex = 0;
            const char* types[] = {
                "Idle (Repos)",
                "Walk (Marche)",
                "Run (Course)",
                "Wave (Onde)",
                "Pendulum (Pendule)",
                "Custom (Personnalisé)"
            };
            
            if (ImGui::Combo("Type", &typeIndex, types, 6)) {
                switch (typeIndex) {
                    case 0: motion->SetMotionType(Core::MotionType::IDLE); break;
                    case 1: motion->SetMotionType(Core::MotionType::WALK); break;
                    case 2: motion->SetMotionType(Core::MotionType::RUN); break;
                    case 3: motion->SetMotionType(Core::MotionType::WAVE); break;
                    case 4: motion->SetMotionType(Core::MotionType::PENDULUM); break;
                    case 5: motion->SetMotionType(Core::MotionType::CUSTOM); break;
                }
            }
            
            // Description du mouvement sélectionné
            ImGui::Spacing();
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.7f, 0.7f, 1.0f));
            switch (typeIndex) {
                case 0:
                    ImGui::TextWrapped("Respiration légère et subtile pour animation au repos");
                    break;
                case 1:
                    ImGui::TextWrapped("Cycle de marche réaliste avec balancement");
                    break;
                case 2:
                    ImGui::TextWrapped("Course dynamique avec mouvements amplifiés");
                    break;
                case 3:
                    ImGui::TextWrapped("Onde sinusoïdale qui se propage le long de la chaîne");
                    break;
                case 4:
                    ImGui::TextWrapped("Oscillation de pendule physiquement réaliste");
                    break;
                case 5:
                    ImGui::TextWrapped("Mouvement personnalisé (combinaison d'ondes)");
                    break;
            }
            ImGui::PopStyleColor();
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== PARAMÈTRES =====
        if (StyledHeader("Paramètres", true)) {
            
            Core::MotionParameters& params = motion->GetParameters();
            
            // Fréquence
            if (SliderWithUnit("Fréquence", &params.frequency, 0.1f, 5.0f, "Hz", "%.2f")) {
                motion->SetParameters(params);
            }
            HelpMarker("Vitesse de l'oscillation (cycles par seconde)");
            
            // Amplitude
            if (SliderWithUnit("Amplitude", &params.amplitude, 1.0f, 50.0f, "px", "%.1f")) {
                motion->SetParameters(params);
            }
            HelpMarker("Intensité du mouvement");
            
            // Vitesse
            if (SliderWithUnit("Vitesse", &params.speed, 0.1f, 3.0f, "x", "%.2f")) {
                motion->SetParameters(params);
            }
            HelpMarker("Multiplicateur de vitesse globale");
            
            // Phase
            float phaseDeg = Utils::Math::RadiansToDegrees(params.phase);
            if (ImGui::SliderFloat("Phase", &phaseDeg, 0.0f, 360.0f, "%.0f°")) {
                params.phase = Utils::Math::DegreesToRadians(phaseDeg);
                motion->SetParameters(params);
            }
            HelpMarker("Décalage de phase du mouvement");
            
            // Damping
            if (ImGui::SliderFloat("Amortissement", &params.damping, 0.0f, 1.0f, "%.2f")) {
                motion->SetParameters(params);
            }
            HelpMarker("Atténuation du mouvement vers la base (0=aucun, 1=fort)");
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== OPTIONS AVANCÉES =====
        if (StyledHeader("Options Avancées", false)) {
            
            Core::MotionParameters& params = motion->GetParameters();
            
            ImGui::Checkbox("Mirroir horizontal", &params.mirrorX);
            ImGui::Checkbox("Mirroir vertical", &params.mirrorY);
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== INFORMATIONS =====
        if (StyledHeader("Informations", true)) {
            ImGui::Text("Temps écoulé: %.2f s", motion->GetTime());
            
            if (ImGui::Button("Réinitialiser Temps", ImVec2(-1, 0))) {
                motion->Reset();
            }
        }
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // ===== PRESETS =====
        if (ImGui::Button("Preset: Respiration Calme", ImVec2(-1, 0))) {
            Core::MotionParameters preset;
            preset.frequency = 0.25f;
            preset.amplitude = 3.0f;
            preset.speed = 1.0f;
            motion->SetMotionType(Core::MotionType::IDLE);
            motion->SetParameters(preset);
        }
        
        if (ImGui::Button("Preset: Marche Normale", ImVec2(-1, 0))) {
            Core::MotionParameters preset;
            preset.frequency = 1.0f;
            preset.amplitude = 15.0f;
            preset.speed = 1.0f;
            motion->SetMotionType(Core::MotionType::WALK);
            motion->SetParameters(preset);
        }
        
        if (ImGui::Button("Preset: Course Rapide", ImVec2(-1, 0))) {
            Core::MotionParameters preset;
            preset.frequency = 1.5f;
            preset.amplitude = 25.0f;
            preset.speed = 1.5f;
            motion->SetMotionType(Core::MotionType::RUN);
            motion->SetParameters(preset);
        }
        
    }
    ImGui::End();
}

// ========== PANNEAU STATISTIQUES ==========

void GUI::RenderStatsPanel(Utils::Timer* timer, Core::IKSolver* solver) {
    if (!timer) return;
    
    ImGui::SetNextWindowPos(ImVec2(1060, 30), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(210, 200), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Statistiques", &m_ShowStatsPanel)) {
        
        // ===== PERFORMANCES =====
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 0.4f, 1.0f), "PERFORMANCES");
        ImGui::Separator();
        
        float fps = timer->GetFPS();
        ImGui::Text("FPS: %.1f", fps);
        
        // Barre de progression FPS (60 = 100%)
        float fpsNormalized = fps / 60.0f;
        ImVec4 fpsColor = fps >= 55.0f ? 
            ImVec4(0.2f, 0.8f, 0.2f, 1.0f) :  // Vert si >= 55 FPS
            (fps >= 30.0f ? 
                ImVec4(0.8f, 0.8f, 0.2f, 1.0f) :  // Jaune si >= 30 FPS
                ImVec4(0.8f, 0.2f, 0.2f, 1.0f));   // Rouge sinon
        
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, fpsColor);
        ImGui::ProgressBar(fpsNormalized, ImVec2(-1, 0), "");
        ImGui::PopStyleColor();
        
        ImGui::Text("Delta Time: %.2f ms", timer->GetDeltaTime() * 1000.0f);
        ImGui::Text("Temps total: %.1f s", timer->GetElapsedTime());
        
        ImGui::Spacing();
        
        // ===== TIME SCALE =====
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 0.4f, 1.0f), "CONTRÔLE TEMPS");
        ImGui::Separator();
        
        bool paused = timer->IsPaused();
        if (ImGui::Checkbox("Pause", &paused)) {
            timer->SetPaused(paused);
        }
        
        float timeScale = timer->GetTimeScale();
        if (ImGui::SliderFloat("Vitesse", &timeScale, 0.1f, 5.0f, "%.1fx")) {
            timer->SetTimeScale(timeScale);
        }
        
        ImGui::Spacing();
        
        // ===== IK STATS =====
        if (solver) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 0.4f, 1.0f), "IK SOLVER");
            ImGui::Separator();
            ImGui::Text("Itérations: %d", solver->GetLastIterationCount());
            ImGui::Text("Erreur: %.2f px", solver->GetLastError());
        }
        
    }
    ImGui::End();
}

// ========== PANNEAU AIDE ==========

void GUI::RenderHelpPanel() {
    ImGui::SetNextWindowPos(ImVec2(400, 200), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(450, 350), ImGuiCond_FirstUseEver);
    
    if (ImGui::Begin("Aide & Raccourcis", &m_ShowHelpPanel)) {
        
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "RACCOURCIS CLAVIER");
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::BulletText("ESPACE : Toggle IK On/Off");
        ImGui::BulletText("M : Toggle Mouvement Procédural");
        ImGui::BulletText("R : Réinitialiser la chaîne");
        ImGui::BulletText("ESC : Quitter l'application");
        ImGui::BulletText("F1 : Afficher/Masquer cette aide");
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "CONTRÔLES SOURIS");
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::BulletText("Clic gauche + Glisser : Déplacer la cible IK");
        ImGui::BulletText("Survol interface : Tooltips d'aide");
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "UTILISATION");
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::TextWrapped(
            "1. Activez l'IK et déplacez la cible avec la souris pour voir "
            "la chaîne s'adapter en temps réel.\n\n"
            "2. Désactivez l'IK (ESPACE) et activez un mouvement procédural "
            "pour voir la chaîne s'animer automatiquement.\n\n"
            "3. Ajustez les paramètres dans les panneaux pour personnaliser "
            "le comportement."
        );
        
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::TextColored(ImVec4(0.4f, 0.7f, 1.0f, 1.0f), "À PROPOS");
        ImGui::Separator();
        ImGui::Spacing();
        
        ImGui::TextWrapped(
            "Procedural Animation Tool\n"
            "Projet de Conception d'Outils\n\n"
            "Auteur: BEYENE BRUXELLES GAMALIEL MC ILROY\n"
            "Année: 2025\n\n"
            "Technologies: C++17, SDL3, ImGui, GLM"
        );
        
    }
    ImGui::End();
}

// ========== OVERLAY ==========

void GUI::RenderOverlay(Utils::Timer* timer) {
    if (!timer) return;
    
    ImGuiIO& io = ImGui::GetIO();
    ImGuiWindowFlags window_flags = 
        ImGuiWindowFlags_NoDecoration | 
        ImGuiWindowFlags_AlwaysAutoResize | 
        ImGuiWindowFlags_NoSavedSettings | 
        ImGuiWindowFlags_NoFocusOnAppearing | 
        ImGuiWindowFlags_NoNav | 
        ImGuiWindowFlags_NoMove;
    
    const float PAD = 10.0f;
    ImVec2 window_pos(io.DisplaySize.x - PAD, PAD);
    ImVec2 window_pos_pivot(1.0f, 0.0f);
    
    ImGui::SetNextWindowPos(window_pos, ImGuiCond_Always, window_pos_pivot);
    ImGui::SetNextWindowBgAlpha(0.5f);
    
    if (ImGui::Begin("Overlay", nullptr, window_flags)) {
        ImGui::Text("FPS: %.1f", timer->GetFPS());
        ImGui::Text("Temps: %.1f s", timer->GetElapsedTime());
        
        if (timer->IsPaused()) {
            ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "PAUSE");
        }
        
        float timeScale = timer->GetTimeScale();
        if (timeScale != 1.0f) {
            ImGui::Text("Vitesse: %.1fx", timeScale);
        }
    }
    ImGui::End();
}

// ========== UTILITAIRES GUI ==========

bool GUI::SliderWithUnit(const char* label, float* value, float min, float max, 
                         const char* unit, const char* format) {
    ImGui::PushItemWidth(150);
    
    char labelWithUnit[128];
    snprintf(labelWithUnit, sizeof(labelWithUnit), "%s (%s)", label, unit);
    
    bool changed = ImGui::SliderFloat(labelWithUnit, value, min, max, format);
    
    ImGui::PopItemWidth();
    return changed;
}

bool GUI::StyledHeader(const char* label, bool defaultOpen) {
    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.25f, 0.30f, 0.40f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.30f, 0.40f, 0.55f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.35f, 0.50f, 0.70f, 1.0f));
    
    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen;
    if (!defaultOpen) flags = 0;
    
    bool open = ImGui::CollapsingHeader(label, flags);
    
    ImGui::PopStyleColor(3);
    
    return open;
}

void GUI::HelpMarker(const char* desc) {
    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
        ImGui::TextUnformatted(desc);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
}