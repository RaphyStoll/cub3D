#!/bin/bash

echo "=== Test du système d'animation des portes ==="
echo "Compilation..."
make

if [ $? -eq 0 ]; then
    echo "Compilation réussie !"
    echo ""
    echo "Lancement du jeu avec la carte doors.cub..."
    echo ""
    echo "Instructions :"
    echo "- Utilisez WASD pour vous déplacer"
    echo "- Approchez-vous de la porte (position 2,7)"
    echo "- Appuyez sur E pour ouvrir/fermer la porte"
    echo "- Observez l'animation d'ouverture/fermeture"
    echo "- Appuyez sur ESC ou fermez la fenêtre pour quitter"
    echo ""
    echo "Démarrage du jeu..."
    ./cub3D maps/good/doors.cub
else
    echo "Erreur de compilation !"
    exit 1
fi
