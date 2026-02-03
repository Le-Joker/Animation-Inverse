/**
 * @file main.cpp
 * @brief Point d'entrée principal de l'application
 * @details Initialise SDL3, ImGui, et lance la boucle principale
 */

#include "App.hpp"
#include <iostream>
#include <exception>

/**
 * @brief Point d'entrée de l'application
 */
int main(int argc, char* argv[]) {
    (void)argc; // Supprime warning unused
    (void)argv;
    
    try {
        std::cout << "[main] Création de l'application..." << std::endl;
        App application;
        std::cout << "[main] App créée." << std::endl;

        std::cout << "[main] Initialisation de l'application..." << std::endl;
        if (!application.Initialize()) {
            std::cerr << "[main] Échec de l'initialisation de l'application" << std::endl;
            return EXIT_FAILURE;
        }
        std::cout << "[main] Initialisation réussie." << std::endl;

        std::cout << "[main] Lancement de la boucle principale..." << std::endl;
        application.Run();
        std::cout << "[main] Boucle principale terminée." << std::endl;

        std::cout << "[main] Nettoyage..." << std::endl;
        application.Shutdown();
        std::cout << "[main] Fin du programme." << std::endl;

        return EXIT_SUCCESS;

    } catch (const std::exception& e) {
        std::cerr << "[main] Exception non gérée: " << e.what() << std::endl;
        return EXIT_FAILURE;
    } catch (...) {
        std::cerr << "[main] Exception inconnue" << std::endl;
        return EXIT_FAILURE;
    }
}