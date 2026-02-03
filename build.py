#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Système de build professionnel pour Procedural Animation Tool
Compilation incrémentale avec affichage coloré et gestion multi-plateforme
"""

import subprocess
import sys
import os
import io
import time
from pathlib import Path
from datetime import datetime

# Sous Windows, forcer UTF-8 pour la sortie console (évite UnicodeEncodeError)
if sys.platform == "win32":
    try:
        sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8", errors="replace")
        sys.stderr = io.TextIOWrapper(sys.stderr.buffer, encoding="utf-8", errors="replace")
    except (AttributeError, OSError):
        pass

class Colors:
    """Codes ANSI pour couleurs terminal"""
    HEADER = '\033[95m'
    OKBLUE = '\033[94m'
    OKCYAN = '\033[96m'
    OKGREEN = '\033[92m'
    WARNING = '\033[93m'
    FAIL = '\033[91m'
    ENDC = '\033[0m'
    BOLD = '\033[1m'
    UNDERLINE = '\033[4m'

class Builder:
    def __init__(self):
        self.platform = sys.platform
        self.compiler = "clang++"
        self.flags = [
            "-std=c++17",
            "-O2",
            "-g",
            "-Wall",
            "-Wextra",
            "-Wpedantic"
        ]
        
        # Répertoires
        self.root = Path(__file__).parent
        self.build_dir = self.root / "build"
        self.obj_dir = self.build_dir / "obj"
        self.bin_dir = self.build_dir / "bin"
        
        # Includes
        self.include_dirs = [
            "src",
            "Core",
            "Utils",
            "thirdparty/imgui",
            "thirdparty/imgui/backends",
            "thirdparty/glm",
            "thirdparty/SDL3/include"
        ]
        
        # Sources à compiler
        self.source_groups = {
            "Application": ["src/main.cpp", "src/App.cpp", "src/GUI.cpp"],
            "Core Logic": ["Core/IKSolver.cpp", "Core/ProceduralMotion.cpp", 
                          "Core/Skeleton.cpp", "Core/Chain.cpp"],
            "Utilities": ["Utils/Math.cpp", "Utils/Timer.cpp"],
            "ImGui": [
                "thirdparty/imgui/imgui.cpp",
                "thirdparty/imgui/imgui_draw.cpp",
                "thirdparty/imgui/imgui_tables.cpp",
                "thirdparty/imgui/imgui_widgets.cpp",
                "thirdparty/imgui/imgui_demo.cpp",
                "thirdparty/imgui/backends/imgui_impl_sdl3.cpp",
                "thirdparty/imgui/backends/imgui_impl_sdlrenderer3.cpp"
            ]
        }
        
        self.output_name = "ProceduralAnimationTool"
        # Extension exécutable selon la plateforme
        self.exe_suffix = ".exe" if self.platform == "win32" else ""

    def print_header(self, text):
        """Affiche un en-tête coloré"""
        print(f"\n{Colors.HEADER}{Colors.BOLD}{'='*70}{Colors.ENDC}")
        print(f"{Colors.HEADER}{Colors.BOLD}{text.center(70)}{Colors.ENDC}")
        print(f"{Colors.HEADER}{Colors.BOLD}{'='*70}{Colors.ENDC}\n")
        
    def print_success(self, text):
        print(f"{Colors.OKGREEN}✓ {text}{Colors.ENDC}")
        
    def print_error(self, text):
        print(f"{Colors.FAIL}✗ {text}{Colors.ENDC}")
        
    def print_info(self, text):
        print(f"{Colors.OKCYAN}➜ {text}{Colors.ENDC}")
        
    def print_warning(self, text):
        print(f"{Colors.WARNING}⚠ {text}{Colors.ENDC}")
        
    def create_directories(self):
        """Crée les répertoires de build"""
        self.build_dir.mkdir(exist_ok=True)
        self.obj_dir.mkdir(exist_ok=True)
        self.bin_dir.mkdir(exist_ok=True)
        self.print_success("Répertoires de build créés")
        
    def needs_recompile(self, source, obj_file):
        """Vérifie si la recompilation est nécessaire"""
        if not obj_file.exists():
            return True
        source_time = Path(source).stat().st_mtime
        obj_time = obj_file.stat().st_mtime
        return source_time > obj_time
        
    def compile_source(self, source, group_name):
        """Compile un fichier source individuellement"""
        source_path = self.root / source
        obj_name = source_path.stem + ".o"
        obj_file = self.obj_dir / obj_name
        
        # Vérification compilation incrémentale
        if not self.needs_recompile(source_path, obj_file):
            print(f"{Colors.OKBLUE}  ⊙ {source.ljust(50)} [CACHED]{Colors.ENDC}")
            return obj_file, True
            
        # Commande de compilation
        includes = [f"-I{inc}" for inc in self.include_dirs]
        cmd = [
            self.compiler,
            *self.flags,
            *includes,
            "-c",
            str(source_path),
            "-o",
            str(obj_file)
        ]
        
        print(f"{Colors.OKCYAN}  ⊙ {source.ljust(50)}{Colors.ENDC}", end="", flush=True)
        start_time = time.time()
        
        try:
            result = subprocess.run(
                cmd,
                capture_output=True,
                text=True,
                check=True
            )
            elapsed = time.time() - start_time
            print(f"{Colors.OKGREEN} [OK] {elapsed:.2f}s{Colors.ENDC}")
            return obj_file, True
        except subprocess.CalledProcessError as e:
            elapsed = time.time() - start_time
            print(f"{Colors.FAIL} [FAIL] {elapsed:.2f}s{Colors.ENDC}")
            print(f"\n{Colors.FAIL}{e.stderr}{Colors.ENDC}")
            return None, False
            
    def link_objects(self, objects):
        """Lie tous les fichiers objets"""
        output_path = self.bin_dir / (self.output_name + self.exe_suffix)

        # Bibliothèques selon la plateforme
        if self.platform == "win32":
            libs = ["-lSDL3", "-limm32", "-loleaut32", "-lopengl32"]
        elif self.platform == "darwin":
            libs = ["-lSDL3", "-framework", "Cocoa", "-framework", "OpenGL"]
        else:  # Linux
            libs = ["-lSDL3", "-ldl", "-lpthread", "-lm"]
            
        cmd = [
            self.compiler,
            *[str(obj) for obj in objects],
            *libs,
            "-o",
            str(output_path)
        ]
        
        self.print_info("Liaison des fichiers objets...")
        start_time = time.time()
        
        try:
            subprocess.run(cmd, check=True, capture_output=True)
            elapsed = time.time() - start_time
            self.print_success(f"Exécutable créé avec succès en {elapsed:.2f}s")
            self.print_info(f"Emplacement: {output_path}")
            return output_path, True
        except subprocess.CalledProcessError as e:
            elapsed = time.time() - start_time
            self.print_error(f"Échec de la liaison après {elapsed:.2f}s")
            print(f"\n{Colors.FAIL}{e.stderr.decode()}{Colors.ENDC}")
            return None, False
            
    def build(self):
        """Lance le processus de build complet"""
        self.print_header("PROCEDURAL ANIMATION TOOL - BUILD SYSTEM")
        
        print(f"{Colors.BOLD}Configuration:{Colors.ENDC}")
        print(f"  Compilateur: {self.compiler}")
        print(f"  Plateforme:  {self.platform}")
        print(f"  Standard:    C++17")
        print(f"  Date:        {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        
        # Création des répertoires
        self.create_directories()
        
        # Compilation par groupe
        all_objects = []
        total_files = sum(len(sources) for sources in self.source_groups.values())
        compiled_files = 0
        cached_files = 0
        
        start_build = time.time()
        
        for group_name, sources in self.source_groups.items():
            print(f"\n{Colors.BOLD}{Colors.UNDERLINE}{group_name}:{Colors.ENDC}")
            
            for source in sources:
                obj_file, success = self.compile_source(source, group_name)
                
                if not success:
                    self.print_error("Build interrompu suite à une erreur")
                    return False
                    
                if obj_file:
                    all_objects.append(obj_file)
                    if self.needs_recompile(self.root / source, obj_file):
                        compiled_files += 1
                    else:
                        cached_files += 1
                        
        # Statistiques de compilation
        total_time = time.time() - start_build
        print(f"\n{Colors.BOLD}Statistiques de compilation:{Colors.ENDC}")
        print(f"  Fichiers compilés: {compiled_files}/{total_files}")
        print(f"  Fichiers en cache: {cached_files}/{total_files}")
        print(f"  Temps total:       {total_time:.2f}s")
        
        # Liaison
        print()
        output_path, success = self.link_objects(all_objects)
        
        if success:
            total_build_time = time.time() - start_build
            self.print_header("BUILD RÉUSSI")
            print(f"{Colors.OKGREEN}{Colors.BOLD}Temps total: {total_build_time:.2f}s{Colors.ENDC}\n")
            return True
        else:
            self.print_header("BUILD ÉCHOUÉ")
            return False
            
    def clean(self):
        """Nettoie les fichiers de build"""
        self.print_header("NETTOYAGE")
        
        import shutil
        if self.build_dir.exists():
            shutil.rmtree(self.build_dir)
            self.print_success("Fichiers de build supprimés")
        else:
            self.print_warning("Aucun fichier à nettoyer")
            
    def rebuild(self):
        """Nettoie et rebuild"""
        self.clean()
        return self.build()
        
    def get_executable_path(self):
        """Retourne le chemin de l'exécutable (avec ou sans .exe selon la plateforme)."""
        exe = self.bin_dir / (self.output_name + self.exe_suffix)
        if exe.exists():
            return exe
        # Fallback: sans extension (Unix ou ancien build)
        exe_plain = self.bin_dir / self.output_name
        if exe_plain.exists():
            return exe_plain
        return None

    def run(self):
        """Exécute l'application"""
        executable = self.get_executable_path()

        if not executable or not executable.exists():
            self.print_error("Exécutable introuvable. Lancez d'abord 'build' ou 'python build.py run'")
            return False
            
        self.print_header("EXÉCUTION")
        self.print_info(f"Lancement de {self.output_name}...\n")
        
        try:
            subprocess.run([str(executable)], check=True)
            return True
        except subprocess.CalledProcessError:
            self.print_error("L'application s'est terminée avec une erreur")
            return False
        except KeyboardInterrupt:
            self.print_warning("\nInterruption utilisateur")
            return True

def main():
    if len(sys.argv) < 2:
        print(f"{Colors.FAIL}Usage: python build.py [build|clean|rebuild|run]{Colors.ENDC}")
        print("  build   - Compile le projet")
        print("  run     - Compile puis lance l'application")
        print("  clean   - Supprime les fichiers de build")
        print("  rebuild - Nettoie et recompile")
        sys.exit(1)

    builder = Builder()
    command = sys.argv[1].lower()

    if command == "run":
        # run = compile puis lancer l'app
        if not builder.build():
            sys.exit(1)
        success = builder.run()
        sys.exit(0 if success else 1)

    commands = {
        "build": builder.build,
        "clean": builder.clean,
        "rebuild": builder.rebuild,
    }

    if command not in commands:
        print(f"{Colors.FAIL}Commande inconnue: {command}{Colors.ENDC}")
        sys.exit(1)

    success = commands[command]()
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()