#!/bin/bash

echo "=== TEST DE CONVERSION FFMPEG ==="

# Créer un fichier WAV de test simple
echo "Création d'un fichier WAV de test sans padding..."
ffmpeg -f lavfi -i "sine=frequency=440:duration=1" -ar 48000 -ac 2 -f wav test_simple.wav -y 2>/dev/null

echo "Analyse du fichier de test:"
xxd -l 100 test_simple.wav

echo
echo "Recherche de données non nulles dans le fichier de test:"
hexdump -C test_simple.wav | grep -v "00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00" | head -5

echo
echo "=== COMPARAISON AVEC LE FICHIER ORIGINAL ==="
echo "Le problème pourrait être lié à la conversion MP3->WAV avec ffmpeg"
echo "Essayons de re-convertir le fichier original..."

# Si on a le fichier MP3 original
if [ -f "assets/sounds/intro.mp3" ]; then
    echo "Reconversion du MP3 original..."
    ffmpeg -i assets/sounds/intro.mp3 -ar 48000 -ac 2 -f wav test_reconvert.wav -y 2>/dev/null
    echo "Premiers octets du fichier reconverti:"
    xxd -s 78 -l 32 test_reconvert.wav
else
    echo "Fichier MP3 original non trouvé"
fi

# Nettoyage
rm -f test_simple.wav test_reconvert.wav
