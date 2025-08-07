# Tutoriel dr_wav - Bibliothèque de lecture/écriture WAV

## Table des matières
1. [Introduction](#introduction)
2. [Installation et configuration](#installation-et-configuration)
3. [Concepts de base](#concepts-de-base)
4. [Lecture de fichiers WAV](#lecture-de-fichiers-wav)
5. [Écriture de fichiers WAV](#écriture-de-fichiers-wav)
6. [Formats supportés](#formats-supportés)
7. [Gestion des métadonnées](#gestion-des-métadonnées)
8. [Exemples pratiques](#exemples-pratiques)
9. [Bonnes pratiques](#bonnes-pratiques)

## Introduction

**dr_wav** est une bibliothèque C single-header pour la lecture et l'écriture de fichiers audio WAV. Développée par David Reid, elle fait partie de la suite dr_libs et se distingue par sa simplicité d'utilisation et sa robustesse.

### Avantages de dr_wav :
- **Single header** : Un seul fichier à inclure
- **Public domain** : Licence très permissive
- **Robuste** : Gère de nombreux formats WAV et cas particuliers
- **Portable** : Compatible avec la plupart des compilateurs C/C++
- **Sans dépendances** : Aucune bibliothèque externe requise

## Installation et configuration

### Étape 1 : Inclusion
```c
// Dans UN SEUL fichier .c de votre projet
#define DR_WAV_IMPLEMENTATION
#include "dr_wav.h"

// Dans les autres fichiers, incluez simplement :
#include "dr_wav.h"
```

### Étape 2 : Options de compilation (optionnelles)
```c
// Désactive les APIs de conversion
#define DR_WAV_NO_CONVERSION_API

// Désactive les fonctions de fichier (stdio)
#define DR_WAV_NO_STDIO

// Désactive le support wchar
#define DR_WAV_NO_WCHAR
```

## Concepts de base

### Structure principale : `drwav`
La structure `drwav` contient toutes les informations nécessaires pour manipuler un fichier WAV :

```c
typedef struct {
    // Callbacks pour lecture/écriture
    drwav_read_proc onRead;
    drwav_write_proc onWrite;
    drwav_seek_proc onSeek;
    
    // Informations du format
    drwav_fmt fmt;
    drwav_uint32 sampleRate;      // Fréquence d'échantillonnage
    drwav_uint16 channels;        // Nombre de canaux
    drwav_uint16 bitsPerSample;   // Bits par échantillon
    
    // Données audio
    drwav_uint64 totalPCMFrameCount;  // Nombre total de frames
    drwav_uint64 dataChunkDataSize;   // Taille des données
    
    // Métadonnées (optionnel)
    drwav_metadata* pMetadata;
    drwav_uint32 metadataCount;
} drwav;
```

### Types de données importantes
```c
typedef drwav_uint64 drwav_uint64;  // Entier 64 bits non signé
typedef drwav_int16 drwav_int16;    // Entier 16 bits signé
typedef drwav_int32 drwav_int32;    // Entier 32 bits signé
typedef drwav_bool32 drwav_bool32;  // Booléen 32 bits
```

## Lecture de fichiers WAV

### Méthode 1 : Lecture simple depuis un fichier
```c
#include "dr_wav.h"

void lecture_simple(const char* filename) {
    drwav wav;
    
    // Initialiser depuis un fichier
    if (!drwav_init_file(&wav, filename, NULL)) {
        printf("Erreur : Impossible d'ouvrir %s\n", filename);
        return;
    }
    
    // Afficher les informations
    printf("Canaux: %u\n", wav.channels);
    printf("Fréquence: %u Hz\n", wav.sampleRate);
    printf("Bits/échantillon: %u\n", wav.bitsPerSample);
    printf("Durée: %.2f secondes\n", 
           (double)wav.totalPCMFrameCount / wav.sampleRate);
    
    // Nettoyer
    drwav_uninit(&wav);
}
```

### Méthode 2 : Lecture avec conversion automatique
```c
void lecture_avec_conversion(const char* filename) {
    unsigned int channels;
    unsigned int sampleRate;
    drwav_uint64 totalFrameCount;
    
    // Lire et convertir automatiquement en 16-bit signed
    drwav_int16* pSampleData = drwav_open_file_and_read_pcm_frames_s16(
        filename, &channels, &sampleRate, &totalFrameCount, NULL);
    
    if (pSampleData == NULL) {
        printf("Erreur lors de la lecture\n");
        return;
    }
    
    printf("Données chargées: %llu frames, %u canaux, %u Hz\n",
           totalFrameCount, channels, sampleRate);
    
    // Traitement des données...
    // pSampleData[0] = premier échantillon canal gauche (si stéréo)
    // pSampleData[1] = premier échantillon canal droit (si stéréo)
    
    // Libérer la mémoire
    drwav_free(pSampleData, NULL);
}
```

### Méthode 3 : Lecture chunk par chunk
```c
void lecture_par_chunks(const char* filename) {
    drwav wav;
    
    if (!drwav_init_file(&wav, filename, NULL)) {
        return;
    }
    
    const drwav_uint64 FRAMES_PAR_CHUNK = 1024;
    drwav_int16* buffer = malloc(FRAMES_PAR_CHUNK * wav.channels * sizeof(drwav_int16));
    
    drwav_uint64 framesLues;
    while ((framesLues = drwav_read_pcm_frames_s16(&wav, FRAMES_PAR_CHUNK, buffer)) > 0) {
        // Traiter le chunk de données
        for (drwav_uint64 i = 0; i < framesLues * wav.channels; i++) {
            // Traitement des échantillons : buffer[i]
        }
    }
    
    free(buffer);
    drwav_uninit(&wav);
}
```

### Méthode 4 : Lecture depuis la mémoire
```c
void lecture_depuis_memoire(const void* data, size_t dataSize) {
    drwav wav;
    
    if (!drwav_init_memory(&wav, data, dataSize, NULL)) {
        printf("Erreur d'initialisation depuis la mémoire\n");
        return;
    }
    
    // Même utilisation que pour un fichier
    printf("Format: %u canaux, %u Hz\n", wav.channels, wav.sampleRate);
    
    drwav_uninit(&wav);
}
```

## Écriture de fichiers WAV

### Configuration du format
```c
drwav_data_format format;
format.container = drwav_container_riff;     // Format WAV standard
format.format = DR_WAVE_FORMAT_PCM;          // PCM non compressé
format.channels = 2;                         // Stéréo
format.sampleRate = 44100;                   // 44.1 kHz
format.bitsPerSample = 16;                   // 16 bits
```

### Écriture simple
```c
void ecrire_wav(const char* filename, drwav_int16* samples, drwav_uint64 frameCount) {
    drwav wav;
    drwav_data_format format;
    
    // Configuration du format
    format.container = drwav_container_riff;
    format.format = DR_WAVE_FORMAT_PCM;
    format.channels = 2;
    format.sampleRate = 44100;
    format.bitsPerSample = 16;
    
    // Initialiser pour l'écriture
    if (!drwav_init_file_write(&wav, filename, &format, NULL)) {
        printf("Erreur : Impossible de créer %s\n", filename);
        return;
    }
    
    // Écrire les données
    drwav_uint64 framesEcrites = drwav_write_pcm_frames(&wav, frameCount, samples);
    
    printf("Écrit %llu frames sur %llu\n", framesEcrites, frameCount);
    
    // Finaliser le fichier
    drwav_uninit(&wav);
}
```

### Écriture séquentielle (plus efficace)
```c
void ecrire_wav_sequentiel(const char* filename, drwav_uint64 totalFrames) {
    drwav wav;
    drwav_data_format format;
    
    format.container = drwav_container_riff;
    format.format = DR_WAVE_FORMAT_PCM;
    format.channels = 1;  // Mono
    format.sampleRate = 22050;
    format.bitsPerSample = 16;
    
    // Initialisation séquentielle (plus efficace)
    if (!drwav_init_file_write_sequential_pcm_frames(&wav, filename, &format, totalFrames, NULL)) {
        return;
    }
    
    // Générer et écrire les données par chunks
    const drwav_uint64 CHUNK_SIZE = 1024;
    drwav_int16* buffer = malloc(CHUNK_SIZE * sizeof(drwav_int16));
    
    for (drwav_uint64 frame = 0; frame < totalFrames; frame += CHUNK_SIZE) {
        drwav_uint64 framesToWrite = (frame + CHUNK_SIZE > totalFrames) ? 
                                     (totalFrames - frame) : CHUNK_SIZE;
        
        // Générer des données (ici, une sinusoïde)
        for (drwav_uint64 i = 0; i < framesToWrite; i++) {
            double t = (double)(frame + i) / format.sampleRate;
            buffer[i] = (drwav_int16)(sin(2.0 * 3.14159 * 440.0 * t) * 32767.0);
        }
        
        drwav_write_pcm_frames(&wav, framesToWrite, buffer);
    }
    
    free(buffer);
    drwav_uninit(&wav);
}
```

## Formats supportés

### Encodages audio supportés
- **PCM non signé 8-bit**
- **PCM signé 12-bit, 16-bit, 24-bit, 32-bit**
- **IEEE 32-bit et 64-bit floating point**
- **A-law et μ-law**
- **Microsoft ADPCM**
- **IMA ADPCM (DVI)**

### Conteneurs supportés
- **RIFF** (WAV standard)
- **RIFX** (Big-Endian, lecture seule)
- **AIFF** (lecture seule)
- **RF64** (pour fichiers > 4GB)
- **W64** (Sony Wave64)

### Exemples de formats
```c
// Format CD Audio
format.format = DR_WAVE_FORMAT_PCM;
format.channels = 2;
format.sampleRate = 44100;
format.bitsPerSample = 16;

// Format haute définition
format.format = DR_WAVE_FORMAT_PCM;
format.channels = 2;
format.sampleRate = 96000;
format.bitsPerSample = 24;

// Format floating point
format.format = DR_WAVE_FORMAT_IEEE_FLOAT;
format.channels = 2;
format.sampleRate = 48000;
format.bitsPerSample = 32;
```

## Gestion des métadonnées

### Lecture avec métadonnées
```c
void lire_avec_metadata(const char* filename) {
    drwav wav;
    
    // Initialiser avec support des métadonnées
    if (!drwav_init_file_with_metadata(&wav, filename, 0, NULL)) {
        return;
    }
    
    printf("Métadonnées trouvées: %u\n", wav.metadataCount);
    
    // Parcourir les métadonnées
    for (drwav_uint32 i = 0; i < wav.metadataCount; i++) {
        drwav_metadata* meta = &wav.pMetadata[i];
        
        switch (meta->type) {
            case drwav_metadata_type_list_info_title:
                printf("Titre: %s\n", meta->data.infoText.pString);
                break;
            case drwav_metadata_type_list_info_artist:
                printf("Artiste: %s\n", meta->data.infoText.pString);
                break;
            case drwav_metadata_type_list_info_album:
                printf("Album: %s\n", meta->data.infoText.pString);
                break;
            case drwav_metadata_type_cue:
                printf("Points de cue: %u\n", meta->data.cue.cuePointCount);
                break;
        }
    }
    
    drwav_uninit(&wav);
}
```

### Types de métadonnées disponibles
- **Info strings** : titre, artiste, album, copyright, etc.
- **Cue points** : marqueurs temporels
- **Sampler data** : informations pour samplers
- **Instrument data** : paramètres MIDI
- **BEXT** : Broadcast Wave Format
- **ACID** : informations de tempo et signature

## Exemples pratiques

### Exemple 1 : Convertisseur de format
```c
void convertir_format(const char* input, const char* output) {
    // Lire le fichier source
    unsigned int channels, sampleRate;
    drwav_uint64 totalFrames;
    float* samples = drwav_open_file_and_read_pcm_frames_f32(
        input, &channels, &sampleRate, &totalFrames, NULL);
    
    if (!samples) return;
    
    // Configurer le nouveau format
    drwav_data_format format;
    format.container = drwav_container_riff;
    format.format = DR_WAVE_FORMAT_IEEE_FLOAT;
    format.channels = channels;
    format.sampleRate = sampleRate;
    format.bitsPerSample = 32;
    
    // Écrire dans le nouveau format
    drwav wav;
    if (drwav_init_file_write(&wav, output, &format, NULL)) {
        drwav_write_pcm_frames(&wav, totalFrames, samples);
        drwav_uninit(&wav);
    }
    
    drwav_free(samples, NULL);
}
```

### Exemple 2 : Analyseur de fichier WAV
```c
void analyser_wav(const char* filename) {
    drwav wav;
    
    if (!drwav_init_file(&wav, filename, NULL)) {
        printf("Erreur: Impossible d'ouvrir %s\n", filename);
        return;
    }
    
    // Informations de base
    printf("=== Analyse de %s ===\n", filename);
    printf("Format: %s\n", 
           wav.translatedFormatTag == DR_WAVE_FORMAT_PCM ? "PCM" :
           wav.translatedFormatTag == DR_WAVE_FORMAT_IEEE_FLOAT ? "Float" :
           wav.translatedFormatTag == DR_WAVE_FORMAT_ADPCM ? "ADPCM" : "Autre");
    
    printf("Canaux: %u (%s)\n", wav.channels,
           wav.channels == 1 ? "Mono" :
           wav.channels == 2 ? "Stéréo" : "Multi-canal");
    
    printf("Fréquence: %u Hz\n", wav.sampleRate);
    printf("Bits par échantillon: %u\n", wav.bitsPerSample);
    printf("Durée: %.2f secondes\n", 
           (double)wav.totalPCMFrameCount / wav.sampleRate);
    
    // Taille du fichier
    double tailleMB = (double)wav.dataChunkDataSize / (1024 * 1024);
    printf("Taille des données: %.2f MB\n", tailleMB);
    
    // Bitrate
    double bitrate = (double)(wav.sampleRate * wav.channels * wav.bitsPerSample) / 1000.0;
    printf("Bitrate: %.0f kbps\n", bitrate);
    
    drwav_uninit(&wav);
}
```

### Exemple 3 : Mixer deux fichiers WAV
```c
void mixer_fichiers(const char* input1, const char* input2, const char* output) {
    // Charger les deux fichiers
    unsigned int channels1, sampleRate1, channels2, sampleRate2;
    drwav_uint64 frames1, frames2;
    
    float* samples1 = drwav_open_file_and_read_pcm_frames_f32(
        input1, &channels1, &sampleRate1, &frames1, NULL);
    float* samples2 = drwav_open_file_and_read_pcm_frames_f32(
        input2, &channels2, &sampleRate2, &frames2, NULL);
    
    if (!samples1 || !samples2) return;
    
    // Vérifier la compatibilité
    if (channels1 != channels2 || sampleRate1 != sampleRate2) {
        printf("Erreur: Formats incompatibles\n");
        goto cleanup;
    }
    
    // Mixer (prendre la longueur minimale)
    drwav_uint64 mixFrames = frames1 < frames2 ? frames1 : frames2;
    drwav_uint64 totalSamples = mixFrames * channels1;
    
    for (drwav_uint64 i = 0; i < totalSamples; i++) {
        samples1[i] = (samples1[i] + samples2[i]) * 0.5f; // Mix à 50%
    }
    
    // Sauvegarder le résultat
    drwav_data_format format;
    format.container = drwav_container_riff;
    format.format = DR_WAVE_FORMAT_IEEE_FLOAT;
    format.channels = channels1;
    format.sampleRate = sampleRate1;
    format.bitsPerSample = 32;
    
    drwav wav;
    if (drwav_init_file_write(&wav, output, &format, NULL)) {
        drwav_write_pcm_frames(&wav, mixFrames, samples1);
        drwav_uninit(&wav);
    }
    
cleanup:
    drwav_free(samples1, NULL);
    drwav_free(samples2, NULL);
}
```

## Bonnes pratiques

### 1. Gestion d'erreurs
```c
// Toujours vérifier les valeurs de retour
if (!drwav_init_file(&wav, filename, NULL)) {
    // Gérer l'erreur
    fprintf(stderr, "Erreur: Impossible d'ouvrir %s\n", filename);
    return ERREUR;
}

// Vérifier les allocations mémoire
float* samples = drwav_open_file_and_read_pcm_frames_f32(...);
if (samples == NULL) {
    fprintf(stderr, "Erreur: Mémoire insuffisante\n");
    return ERREUR;
}
```

### 2. Libération des ressources
```c
// Toujours appeler drwav_uninit()
drwav wav;
if (drwav_init_file(&wav, filename, NULL)) {
    // Traitement...
    drwav_uninit(&wav);  // OBLIGATOIRE
}

// Libérer la mémoire des données audio
float* samples = drwav_open_file_and_read_pcm_frames_f32(...);
if (samples) {
    // Utilisation...
    drwav_free(samples, NULL);  // OBLIGATOIRE
}
```

### 3. Optimisation mémoire
```c
// Pour de gros fichiers, lire par chunks
const drwav_uint64 CHUNK_SIZE = 4096;  // Ajustez selon vos besoins
drwav_int16* buffer = malloc(CHUNK_SIZE * wav.channels * sizeof(drwav_int16));

drwav_uint64 framesLues;
while ((framesLues = drwav_read_pcm_frames_s16(&wav, CHUNK_SIZE, buffer)) > 0) {
    // Traiter le chunk
}
```

### 4. Validation des formats
```c
// Vérifier le format avant traitement
if (wav.translatedFormatTag != DR_WAVE_FORMAT_PCM && 
    wav.translatedFormatTag != DR_WAVE_FORMAT_IEEE_FLOAT) {
    printf("Attention: Format non standard détecté\n");
}

// Vérifier les limites raisonnables
if (wav.sampleRate < 8000 || wav.sampleRate > 192000) {
    printf("Attention: Fréquence d'échantillonnage inhabituelle: %u Hz\n", 
           wav.sampleRate);
}
```

### 5. Performance
```c
// Utiliser l'écriture séquentielle pour de gros fichiers
drwav_init_file_write_sequential_pcm_frames(&wav, filename, &format, totalFrames, NULL);

// Allouer des buffers de taille appropriée
const size_t BUFFER_SIZE = 64 * 1024;  // 64KB chunks
```

## Conclusion

dr_wav est une bibliothèque puissante et facile à utiliser pour manipuler des fichiers WAV en C. Ses principales forces sont :

- **Simplicité** : API intuitive et bien documentée
- **Robustesse** : Gère de nombreux cas particuliers
- **Performance** : Optimisée pour les gros fichiers
- **Flexibilité** : Support de nombreux formats et métadonnées

Cette bibliothèque est idéale pour les projets audio nécessitant une solution légère et fiable pour la manipulation de fichiers WAV.
