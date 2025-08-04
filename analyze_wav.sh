#!/bin/bash

# Analyse détaillée du fichier WAV

WAV_FILE="assets/sounds/intro.wav"

echo "=== ANALYSE COMPLÈTE DU FICHIER WAV ==="
echo "Fichier: $WAV_FILE"
echo

# Taille du fichier
echo "Taille du fichier: $(stat -c%s "$WAV_FILE") octets"
echo

# Header RIFF
echo "=== HEADER RIFF ==="
echo "Signature RIFF:"
xxd -l 4 "$WAV_FILE"
echo "Taille du fichier (little-endian):"
xxd -s 4 -l 4 "$WAV_FILE"
echo "Format WAVE:"
xxd -s 8 -l 4 "$WAV_FILE"
echo

# Chunk fmt
echo "=== CHUNK FMT ==="
echo "Signature fmt:"
xxd -s 12 -l 4 "$WAV_FILE"
echo "Taille du chunk fmt:"
xxd -s 16 -l 4 "$WAV_FILE"
echo "Format audio (1=PCM):"
xxd -s 20 -l 2 "$WAV_FILE"
echo "Nombre de canaux:"
xxd -s 22 -l 2 "$WAV_FILE"
echo "Fréquence d'échantillonnage:"
xxd -s 24 -l 4 "$WAV_FILE"
echo "Bytes per second:"
xxd -s 28 -l 4 "$WAV_FILE"
echo "Block align:"
xxd -s 32 -l 2 "$WAV_FILE"
echo "Bits per sample:"
xxd -s 34 -l 2 "$WAV_FILE"
echo

# Recherche du chunk data
echo "=== RECHERCHE CHUNK DATA ==="
DATA_OFFSET=$(grep -abo "data" "$WAV_FILE" | head -1 | cut -d: -f1)
echo "Chunk 'data' trouvé à l'offset: $DATA_OFFSET"

if [ ! -z "$DATA_OFFSET" ]; then
    echo "Signature data:"
    xxd -s $DATA_OFFSET -l 4 "$WAV_FILE"
    
    DATA_SIZE_OFFSET=$((DATA_OFFSET + 4))
    echo "Taille des données audio:"
    xxd -s $DATA_SIZE_OFFSET -l 4 "$WAV_FILE"
    
    AUDIO_START=$((DATA_OFFSET + 8))
    echo "Début des données audio à l'offset: $AUDIO_START"
    echo "Premiers 32 octets des données audio:"
    xxd -s $AUDIO_START -l 32 "$WAV_FILE"
    
    echo "Données audio aux offsets 1000-1032 (pour vérifier si ce ne sont pas que des zéros):"
    xxd -s $((AUDIO_START + 1000)) -l 32 "$WAV_FILE"
fi

echo
echo "=== COMPARAISON AVEC ffmpeg ==="
echo "Informations ffmpeg sur le fichier:"
ffmpeg -i "$WAV_FILE" 2>&1 | grep -E "(Duration|Stream|Audio)"
