# 🎵 dr_wav_analyser - Analyseur WAV pour cub3D

## Description

`dr_wav_analyser` est une bibliothèque d'analyse de fichiers WAV spécialement conçue pour optimiser les assets audio du projet **cub3D**. Elle utilise la puissante bibliothèque `dr_wav` pour fournir des analyses détaillées et des recommandations d'optimisation gaming.

## 🚀 Fonctionnalités

### ✨ Analyses complètes
- **Propriétés techniques** : format, canaux, fréquence, résolution
- **Métriques calculées** : durée, taille, bitrate
- **Optimisation gaming** : flags de performance et compatibilité
- **Warnings intelligents** : détection automatique des problèmes

### 🎮 Spécialisé pour le gaming
- Validation **OpenAL** automatique
- Détection des fichiers **surdimensionnés**
- Recommandations de **performance**
- Evaluation de la **compatibilité cub3D**

### 📊 Rapports détaillés
- Analyse individuelle avec détails complets
- Résumés compacts pour collections
- Rapports de validation batch
- Statistiques de collection

## 📁 Structure des fichiers

```
dr_wave/
├── dr_wav_analyser.h          # Header principal
├── dr_wav_analyser.c          # Implémentation
├── wav_analyser_example.c     # Exemples d'utilisation
├── Makefile                   # Compilation
└── README.md                  # Cette documentation
```

## 🛠️ Installation et compilation

### Compilation de la bibliothèque
```bash
# Compiler la bibliothèque
make

# Compiler l'exemple
make example

# Tester l'analyseur
make test
```

### Installation dans le projet principal
```bash
# Installer dans cub3D
make install
```

## 💻 Utilisation

### Analyse d'un fichier simple
```c
#include "dr_wav_analyser.h"

int main(void) {
    t_wav_analysis *analysis;
    
    // Analyser un fichier
    analysis = drwav_analyze_file("assets/sounds/footstep.wav");
    if (analysis) {
        // Afficher l'analyse complète
        drwav_print_analysis(analysis);
        
        // Vérifier l'optimisation gaming
        if (drwav_is_game_ready(analysis)) {
            printf("✅ Fichier optimisé pour le gaming!\n");
        }
        
        // Libérer la mémoire
        drwav_free_analysis(analysis);
    }
    return 0;
}
```

### Analyse de collection
```c
char *sound_files[] = {
    "assets/sounds/footstep.wav",
    "assets/sounds/door.wav",
    "assets/sounds/ambient.wav"
};

// Analyser tous les fichiers
drwav_analyze_collection(sound_files, 3);
```

### Vérification OpenAL
```c
t_wav_analysis *analysis = drwav_analyze_file("sound.wav");
if (analysis) {
    // Vérifier la compatibilité
    if (analysis->channels <= 2 && 
        analysis->format_tag == DR_WAVE_FORMAT_PCM) {
        printf("Compatible OpenAL ✅\n");
    }
    drwav_free_analysis(analysis);
}
```

## 📊 Types d'analyses

### Structure `t_wav_analysis`
```c
typedef struct s_wav_analysis {
    // Propriétés de base
    char *filename;
    drwav_uint32 sample_rate;
    drwav_uint16 channels;
    drwav_uint16 bits_per_sample;
    
    // Métriques calculées
    double duration_seconds;
    double file_size_mb;
    double bitrate_kbps;
    
    // Flags d'optimisation
    bool is_game_optimized;
    bool is_cd_quality;
    bool needs_conversion;
    
    // Descriptions lisibles
    char *format_name;
    char *channel_layout;
    char *quality_rating;
    
    // Warnings
    char *warnings[8];
    int warning_count;
} t_wav_analysis;
```

## 🎯 Critères d'optimisation gaming

### ✅ Fichier optimisé si :
- **Taille** ≤ 2 MB
- **Fréquence** ≤ 48 kHz
- **Canaux** ≤ 2 (Mono/Stéréo)
- **Format** = PCM non compressé

### ⚠️ Warnings automatiques :
- Fichier > 5 MB
- Fréquence > 48 kHz
- Format compressé
- Multi-canal (>2)

## 🔧 API Reference

### Fonctions principales

#### `drwav_analyze_file(const char *filepath)`
Analyse un fichier WAV et retourne les résultats.
- **Paramètre** : Chemin vers le fichier WAV
- **Retour** : Pointeur vers `t_wav_analysis` ou NULL

#### `drwav_print_analysis(const t_wav_analysis *analysis)`
Affiche un rapport détaillé de l'analyse.

#### `drwav_print_summary(const t_wav_analysis *analysis)`
Affiche un résumé compact sur une ligne.

#### `drwav_is_game_ready(const t_wav_analysis *analysis)`
Vérifie si le fichier est optimisé pour le gaming.
- **Retour** : `true` si optimisé, `false` sinon

#### `drwav_analyze_collection(char **filepaths, int count)`
Analyse plusieurs fichiers et génère un rapport de collection.

#### `drwav_free_analysis(t_wav_analysis *analysis)`
Libère la mémoire d'une structure d'analyse.

## 📈 Exemples de sortie

### Analyse détaillée
```
=== WAV File Analysis: footstep.wav ===
📊 Basic Properties:
  Format: PCM (Uncompressed)
  Channels: 1 (Mono)
  Sample Rate: 44100 Hz
  Bit Depth: 16 bits
  Duration: 0.25 seconds

📈 Technical Details:
  File Size: 0.02 MB
  Bitrate: 705 kbps
  Total Frames: 11025
  Data Size: 22050 bytes

🎮 Gaming Assessment:
  Quality Rating: Game Optimized ✅
  Game Optimized: ✅ Yes
  Needs Conversion: ✅ No
```

### Résumé de collection
```
🎵 === Audio Collection Analysis ===

📁 footstep.wav | PCM (Uncompressed) | 1x16@44100Hz | 0.0MB | Game Optimized ✅
📁 door.wav | PCM (Uncompressed) | 2x16@44100Hz | 0.1MB | Game Optimized ✅
📁 ambient.wav | PCM (Uncompressed) | 2x24@96000Hz | 5.2MB | High Resolution 🎯

📊 Collection Summary:
  Total Files: 3
  Game Optimized: 2/3 (66.7%)
  Total Size: 5.30 MB
  Average Size: 1.77 MB
```

## 🎮 Intégration dans cub3D

### Dans votre système audio
```c
// Valider les assets au chargement
bool validate_audio_asset(const char *filepath) {
    t_wav_analysis *analysis = drwav_analyze_file(filepath);
    if (!analysis) return false;
    
    bool is_valid = drwav_is_game_ready(analysis);
    if (!is_valid) {
        printf("⚠️ Audio asset needs optimization: %s\n", filepath);
    }
    
    drwav_free_analysis(analysis);
    return is_valid;
}
```

### Pipeline de validation
```c
// Valider tous les sons au démarrage
void validate_all_sounds(void) {
    char *sounds[] = {
        "assets/sounds/footstep.wav",
        "assets/sounds/door_open.wav",
        "assets/sounds/door_close.wav"
    };
    
    printf("🔍 Validating audio assets...\n");
    drwav_analyze_collection(sounds, 3);
}
```

## 🚀 Commandes utiles

```bash
# Compiler et tester
make example && ./wav_analyser_example

# Analyser les vrais fichiers du projet
make analyze-project

# Installer dans le projet principal
make install

# Nettoyer
make fclean
```

## 🎯 Recommandations pour cub3D

### Format optimal pour les effets sonores :
- **Format** : PCM 16-bit
- **Fréquence** : 44.1 kHz
- **Canaux** : Mono pour effets, Stéréo pour musique
- **Taille** : < 1 MB par effet

### Format optimal pour la musique d'ambiance :
- **Format** : PCM 16-bit
- **Fréquence** : 44.1 kHz
- **Canaux** : Stéréo
- **Taille** : < 5 MB (considérer le streaming pour plus)

## 🐛 Debugging

Si l'analyse échoue :
1. Vérifiez que le fichier existe
2. Vérifiez les permissions de lecture
3. Assurez-vous que c'est un fichier WAV valide
4. Consultez les messages d'erreur dans stderr

## 📝 Licence

Cette bibliothèque utilise `dr_wav` qui est en domaine public. 
Libre d'utilisation dans votre projet cub3D.

---

🎵 **Happy audio optimization!** 🎮
