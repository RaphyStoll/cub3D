#!/bin/bash

# Script pour débugger les données audio WAV

echo "=== DEBUG WAV FILE ==="

# Trouver le fichier WAV utilisé
WAV_FILE=$(find assets -name "*.wav" | head -1)

if [ -z "$WAV_FILE" ]; then
    echo "Aucun fichier WAV trouvé dans assets/"
    exit 1
fi

echo "Fichier WAV analysé: $WAV_FILE"
echo

# Informations générales sur le fichier
echo "=== INFORMATIONS FICHIER ==="
file "$WAV_FILE"
ls -la "$WAV_FILE"
echo

# Header RIFF (premiers 44 octets contiennent l'en-tête)
echo "=== HEADER WAV (44 premiers octets) ==="
xxd -l 44 "$WAV_FILE"
echo

# Premiers octets des données audio (après l'en-tête)
echo "=== DONNÉES AUDIO (octets 44-76) ==="
xxd -s 44 -l 32 "$WAV_FILE"
echo

# Recherche du chunk "data"
echo "=== RECHERCHE CHUNK DATA ==="
hexdump -C "$WAV_FILE" | grep -A 2 -B 2 "64 61 74 61"
echo

# Exécuter le programme et capturer la sortie
echo "=== SORTIE PROGRAMME CUB3D ==="
echo "Compilation..."
make re > /dev/null 2>&1

echo "Exécution (avec logs audio)..."
timeout 3s ./cub3D maps/good/subject.cub 2>&1 | grep -E "(WAV|Audio|buffer|format|Creating)"

echo
echo "=== FIN DEBUG ==="
