# Système Audio de Cub3D

## Objectif
Fournir une couche audio légère, portable (Linux/macOS) pour :
- Musique d'ambiance (menu + in‑game)
- Effets 2D simples (UI, portes, interactions)
- (Plus tard) Effets 3D spatialisés (ennemis, événements)

Actuellement : un seul son (intro / futur fond de menu) est chargé et joué en boucle.

## Technologies utilisées
### OpenAL Soft
OpenAL Soft est une implémentation libre d'OpenAL :
- API de haut niveau type "OpenGL pour l'audio"
- Support multi‑plateforme
- Gestion sources (ALuint Source) + buffers (ALuint Buffer)
- Spatialisation 3D, atténuation, pitch, orientation

Usage dans le projet :
- Ouverture d'un device (`alcOpenDevice`), création d'un contexte (`alcCreateContext`)
- Gestion centralisée dans `t_audio_system`
- Listener configuré (position (0,0,0), orientation forward (0,0,-1), up (0,1,0))

### dr_wav (dérivé / wrapper interne)
- Décodage de fichiers WAV non compressés
- Extraction des métadonnées : channels, sample_rate, bits_per_sample, data_size
- Conversion en format OpenAL (AL_FORMAT_MONO16 / AL_FORMAT_STEREO16)
- Chargement direct en mémoire puis en buffer OpenAL

Rôle : simplifier l'étape de parsing WAV au lieu d'écrire un parser bas niveau.

## Architecture interne
```
[t_audio_system]
  device/context OpenAL
  buffers[]  (t_sound_buffer)  -> stocke les données audio GPU/driver
  sources[]  (t_sound_source)  -> entités jouables attachées à un buffer
  src        (t_sources*)      -> structure temporaire pour config/play
```

### Structures principales
- `t_sound_buffer` : id OpenAL, chemin, état loaded
- `t_sound_source` : id OpenAL, flags (looping, is_3d, playing), transform + volume/pitch
- `t_wav_params` / `t_buffer_data` : structures de passage pour respecter la contrainte 42 (max 4 variables locales logiques par fonction)
- `t_audio_system` : cœur du module (compteur, tailles, master volume, on/off)

### Flux de chargement
1. `audio_init()` : device + contexte + allocation tableaux
2. `audio_load_sound(path)` :
   - Slot libre via `buffer_find_free_slot`
   - Décodage WAV (`file_load_wav_data`)
   - Création buffer OpenAL (`buffer_create_and_populate`)
   - Stockage + marquage loaded
3. `audio_create_source(buffer_index, is_3d)` : génère un AL source et l'associe au buffer
4. Lecture :
   - Remplir `audio->src` (index, volume, pitch, loop, position)
   - Appeler `audio_play_source()`

### Lecture actuelle
- Un seul buffer + un seul source loopé (musique d'intro / futur menu)
- Commandes runtime (dans `handle_key`) :
  - `P` : play/pause
  - `O` : toggle global enable
  - `+` / `-` : ajustement volume logique (stocké côté `t_data.audio_volume`)

## Intégration dans le moteur
- Initialisation dans `init_data()` via `game_audio_init()`
- `game_start_intro_music()` démarre la musique de fond
- `game_check_intro_music()` surveille état (redémarrage si besoin / logique future)
- Volume global synchronisable (TODO : propager `t_data.audio_volume` -> alListenerf(AL_GAIN))

## Ce qui reste à faire
### Court terme
- [ ] Propager volume dynamique (listener + sources) quand `audio_volume` change
- [ ] Abstraction simple pour jouer un SFX ponctuel sans manipuler manuellement `audio->src`
- [ ] Différencier proprement MUSIQUE (1 source dédiée) vs SFX (pool réutilisable)
- [ ] Validation robustesse loader WAV (fichiers mono 8 bits / multi‑canaux)
- [ ] Gestion erreurs plus bavarde (mapper ALenum -> string partout)

### Moyen terme
- [ ] Mixer interne logique (priorité SFX, limite polyphonie)
- [ ] Ajout spatialisation 3D (lier position joueur -> listener + entités -> sources)
- [ ] Streaming pour musiques longues (chunk / ring buffer) au lieu de full RAM
- [ ] Pré-chargement asynchrone (thread decode) si autorisé par les règles
- [ ] Ajout effets (doppler, distance model réglable)

### Long terme / Nice to have
- [ ] Format OGG via stb_vorbis ou libvorbis (compression)
- [ ] Bus audio (MASTER / MUSIC / SFX) avec volumes séparés
- [ ] Fade in/out génériques + cross‑fade musiques
- [ ] Profiling CPU / latence / compteurs underruns
- [ ] Système d'événements audio ("play_event(door_open)")

## Points design
- Simplicité : aucune dépendance lourde autre qu'OpenAL Soft
- Respect contraintes 42 : factorisation des variables via petites structs
- Séparation claire : chargement (buffers) / instanciation (sources) / exécution (play)
- Pas de global statique caché ; tout transite par `t_audio_system *`

## Bonnes pratiques à respecter
- Toujours vérifier `audio->initialized` avant opération
- Nettoyer via `audio_cleanup()` en fin de programme
- Éviter d'appeler `alSourcePlay` sur une source déjà playing sans Stop/Rewind
- Réutiliser les sources plutôt que recréer (limite max_sources)

## Exemple d'usage (pseudo-code extrait logique actuelle)
```c
if (audio_init(&data->audio_system, 16, 16, NULL)) {
    int music_buf = audio_load_sound(&data->audio_system, "assets/sounds/menu.wav");
    int src = audio_create_source(&data->audio_system, music_buf, false);
    data->audio_system.src->source_index = src;
    data->audio_system.src->looping = true;
    data->audio_system.src->volume = 0.6f;
    audio_play_source(&data->audio_system);
}
```

## Migration future vers gestion Menu/In‑Game
- Actuelle musique intro deviendra musique menu (GAME_STATE_MENU)
- On ajoutera :
  - Musique in‑game (source distincte ou swap de buffer)
  - Table de SFX (portes, pas, interactions)
  - API : `audio_play_sfx(const char *id, float vol)`

## Doxygen
Pour inclure ce fichier : ajouter dans `Doxyfile` (si pas déjà) :
```
INPUT += doc/audio_system.md
```

## Résumé
Module en place : initialisation, chargement wav, sources, lecture loopée.
Manque : gestion volume unifiée, SFX multiples, spatialisation fonctionnelle, streaming.
La base est stable et extensible pour les prochaines étapes du projet.
