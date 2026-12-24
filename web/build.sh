#!/usr/bin/env bash
# Compile cub3D en WebAssembly dans build/web, avec Emscripten dans Docker.
# Usage : web/build.sh [carte.cub ...] ; avec plusieurs cartes, le jeu propose un choix.
# ATTENTE_MS raccourcit l'attente de la fin secrete, pour l'essayer.
set -euo pipefail

racine="$(cd "$(dirname "$0")/.." && pwd)"
cd "$racine"

if [ $# -eq 0 ]; then
  set -- maps/good/server_room.cub maps/good/dungeon.cub maps/good/creepy_hospital_double.cub
fi
image='emscripten/emsdk:4.0.10'
sortie='build/web'

if [ -z "${DANS_DOCKER:-}" ]; then
  for carte in "$@"; do
    [ -f "$carte" ] || { echo "Carte introuvable : $carte" >&2; exit 1; }
  done
  mkdir -p "$sortie" build/emcache
  exec docker run --rm -u "$(id -u):$(id -g)" -e DANS_DOCKER=1 -e ATTENTE_MS="${ATTENTE_MS:-}" -e EM_CACHE=/src/build/emcache \
    -v "$racine:/src" -w /src "$image" web/build.sh "$@"
fi

# Seuls les fichiers que les cartes citent sont embarques, plus ceux des menus et de la fin de partie.
paquets=()
while read -r fichier; do
  paquets+=(--preload-file "$fichier@/$fichier")
done < <(
  {
    printf '%s\n' "$@"
    cat "$@" | tr -d '\r' | awk '$2 ~ /\.xpm$/ { sub(/^\.\//, "", $2); print $2 }'
    cat "$@" | tr -d '\r' | awk '$1 == "A" { sub(/^\.\//, "", $2); print $2 }' | while read -r sons; do find "$sons" -name '*.wav'; done
    printf '%s\n' assets/hospital/youaredead.xpm assets/server_room/win.xpm assets/server_room/waited.xpm assets/ui/menu/*.xpm assets/ui/options/*.xpm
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
# Chaque ombre gardee pese 3,7 Mo : le cache natif, bien plus grand, remplirait un telephone.
emcc "${sources[@]}" -o "$sortie/cub3d.mjs" \
  -O3 -flto -msimd128 -fno-signed-zeros -freciprocal-math -ffp-contract=fast \
  -Dgettimeofday=web_gettimeofday -DalcDestroyContext=web_destroy_context -DalListenerf=web_listenerf -DSLEEP_EXIT=0 -DWAIT_SLEEP_US=0 ${ATTENTE_MS:+-DWAIT_END_MS=$ATTENTE_MS} -DRENDER_THREADS=1 -DBLUR_CACHE_SIZE=16 \
  -Iweb/shim -Iincludes -Ilibs/libft/includes -Ilibs/audio -Ilibs/audio/dr_wave -Ilibs/audio/openal-soft/include \
  -lopenal \
  -sMODULARIZE -sEXPORT_ES6 -sEXPORT_NAME=createCub3D -sENVIRONMENT=web \
  -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=8MB -sEXIT_RUNTIME -sDYNAMIC_EXECUTION=0 \
  -sEXPORTED_FUNCTIONS=_main,_web_key,_web_look,_web_pause,_web_sound,_web_speed,_web_stop -sINCOMING_MODULE_JS_API=canvas,arguments,locateFile,onExit,onAbort,print,printErr,setStatus \
  "${paquets[@]}"

cp web/index.html web/player.mjs "$sortie/"
printf '%s\n' "$@" | sed 's/.*/"&"/' | paste -sd, | sed 's/.*/[&]/' > "$sortie/maps.json"
ls -l "$sortie"
