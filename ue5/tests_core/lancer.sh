#!/bin/sh
# Compile et lance les tests d'équivalence des règles (C++ indépendant d'Unreal) contre les références Godot.
# Pour régénérer les références : godot --headless --path godot -s res://tools/ue5/references_regles.gd -- ue5/tests_core/references_godot.json
# puis la conversion en .txt (voir tools/ue5/LISEZMOI.md).
cd "$(dirname "$0")" && g++ -std=c++17 -O2 -Wall -Wextra -Wshadow -o test_regles test_regles.cpp ../Velorne/Source/Velorne/Core/*.cpp && ./test_regles
