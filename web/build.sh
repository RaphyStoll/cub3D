#!/usr/bin/env bash
# Compile cub3D en WebAssembly dans build/web, avec Emscripten dans Docker.
# Usage : web/build.sh [carte.cub]
set -euo pipefail

racine="$(cd "$(dirname "$0")/.." && pwd)"
cd "$racine"

carte="${1:-maps/good/dungeon.cub}"
image='emscripten/emsdk:4.0.10'
sortie='build/web'

if [ -z "${DANS_DOCKER:-}" ]; then
  [ -f "$carte" ] || { echo "Carte introuvable : $carte" >&2; exit 1; }
  mkdir -p "$sortie" build/emcache
  exec docker run --rm -u "$(id -u):$(id -g)" -e DANS_DOCKER=1 -e EM_CACHE=/src/build/emcache \
    -v "$racine:/src" -w /src "$image" web/build.sh "$carte"
fi

# Seuls les fichiers que la carte cite sont embarques, plus ceux des menus et de la fin de partie.
paquets=(--preload-file "$carte@/carte.cub")
while read -r fichier; do
  paquets+=(--preload-file "$fichier@/$fichier")
done < <(
  {
    tr -d '\r' < "$carte" | awk '$2 ~ /\.xpm$/ { sub(/^\.\//, "", $2); print $2 }'
    printf '%s\n' assets/hospital/youaredead.xpm assets/ui/menu/*.xpm assets/ui/options/*.xpm
  } | sort -u
)

# Le depot contient des fichiers inutilises : les listes viennent des Makefile.
fichiers_c() { # makefile variable prefixe
  awk -v v="$2" '$1 == v { dans = 1 } dans { print } dans && !/\\[ \t]*$/ { exit }' "$1" \
    | grep -oE '[A-Za-z0-9_/]+\.c' | sed "s|^|$3/|"
}
mapfile -t sources < <(
  fichiers_c Makefile SRCFILES src
  # audio_source_stop.c redefinit audio_sources_stop.c ; l'archive native ne garde que le second.
  fichiers_c libs/audio/Makefile SRC_FILES libs/audio | grep -v '/audio_source_stop\.c$'
  find libs/libft/src libs/player_move web/shim -name '*.c'
)

# main garde t_data (plus de 2 Mo) sur sa pile : meme taille que sous Linux.
emcc "${sources[@]}" -o "$sortie/cub3d.mjs" \
  -O3 -flto -msimd128 -fno-signed-zeros -freciprocal-math -ffp-contract=fast \
  -DSLEEP_EXIT=0 -DRENDER_THREADS=1 \
  -Iweb/shim -Iincludes -Ilibs/libft/includes -Ilibs/audio -Ilibs/audio/dr_wave -Ilibs/audio/openal-soft/include \
  -lopenal \
  -sMODULARIZE -sEXPORT_ES6 -sEXPORT_NAME=createCub3D -sENVIRONMENT=web \
  -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=8MB -sEXIT_RUNTIME -sDYNAMIC_EXECUTION=0 \
  -sEXPORTED_FUNCTIONS=_main,_web_key -sINCOMING_MODULE_JS_API=canvas,arguments,locateFile,onExit,onAbort,print,printErr,setStatus \
  "${paquets[@]}"

cp web/index.html "$sortie/"
ls -l "$sortie"
