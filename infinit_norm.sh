#!/bin/bash

# Script pour lancer la norminette automatiquement lors de changements
# Usage: ./infinit_norm.sh [chemin]

# Couleurs pour l'affichage
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Vérifier si fswatch est installé
check_fswatch() {
	if ! command -v fswatch &>/dev/null; then
		echo -e "${RED}Erreur: fswatch n'est pas installé${NC}"
		echo -e "${YELLOW}fswatch est nécessaire pour surveiller les changements de fichiers${NC}"
		echo ""
		echo -e "${BLUE}Pour installer fswatch:${NC}"
		echo -e "${GREEN}  - macOS: brew install fswatch${NC}"
		echo -e "${GREEN}  - Linux: sudo apt-get install fswatch${NC}"
		echo ""
		echo -e "${BLUE}Voulez-vous continuer sans fswatch (mode polling plus lent)? (y/n)${NC}"
		read -r response
		if [[ ! "$response" =~ ^[Yy]$ ]]; then
			echo -e "${RED}Installation de fswatch requise. Arrêt du script.${NC}"
			exit 1
		fi
		echo -e "${YELLOW}Utilisation du mode polling (plus lent)...${NC}"
		return 1
	fi
	return 0
}

# Vérifier fswatch au démarrage
FSWATCH_AVAILABLE=true
if ! check_fswatch; then
	FSWATCH_AVAILABLE=false
fi

# Fonction pour afficher l'usage
usage() {
	echo "Usage: $0 [chemin/fichier]"
	echo "  Si aucun chemin n'est spécifié, utilise le répertoire courant"
	echo "  Surveille les fichiers .c et .h et lance la norminette lors de changements"
	echo "  Peut surveiller un répertoire ou un fichier spécifique"
	echo ""
	echo "Options:"
	echo "  -h, --help     Affiche cette aide"
	echo ""
	echo "Exemples:"
	echo "  $0                    # Surveille le répertoire courant"
	echo "  $0 src/              # Surveille le répertoire src/"
	echo "  $0 /path/to/project  # Surveille un répertoire spécifique"
	echo "  $0 src/main.c        # Surveille un fichier spécifique"
}

# Fonction pour lancer la norminette
run_norminette() {
	local path="$1"

	# Nettoyer le terminal
	clear

	echo -e "${BLUE}[$(date '+%H:%M:%S')] Lancement de la norminette...${NC}"

	# Vérifier si norminette est installé
	if ! command -v norminette &>/dev/null; then
		echo -e "${RED}Erreur: norminette n'est pas installé ou pas dans le PATH${NC}"
		return 1
	fi

	# Lancer la norminette et capturer le résultat
	norminette_output=$(norminette "$path" 2>&1)
	norminette_exit_code=$?

	# Afficher le résultat
	echo "$norminette_output"

	# Vérifier s'il y a des erreurs dans la sortie
	if echo "$norminette_output" | grep -q "Error:"; then
		echo -e "${RED}[$(date '+%H:%M:%S')] Norminette terminée avec des erreurs${NC}"
	else
		echo -e "${GREEN}[$(date '+%H:%M:%S')] Norminette terminée avec succès${NC}"
		echo -e "${YELLOW}----------------------------------------${NC}"
		echo -e "${GREEN}✅ Tous les fichiers respectent la norme !${NC}"
		echo ""
		echo -e "${BLUE}Options:${NC}"
		echo -e "${YELLOW}  - Entrez un nouveau répertoire/fichier à surveiller${NC}"
		echo -e "${YELLOW}  - Tapez 'exit' pour quitter${NC}"
		echo -e "${YELLOW}  - Appuyez sur Entrée pour continuer à surveiller le répertoire actuel${NC}"
		echo ""
		echo -e "${BLUE}Répertoire actuel: $(pwd)${NC}"
		echo -e "${BLUE}Chemin surveillé: $path${NC}"
		echo -n -e "${BLUE}Votre choix: ${NC}"
		read -r user_choice

		case "$user_choice" in
		"exit" | "quit" | "q")
			echo -e "${GREEN}Au revoir !${NC}"
			exit 0
			;;
		"")
			echo -e "${GREEN}Continuation de la surveillance...${NC}"
			;;
		*)
			# Vérifier si le nouveau chemin existe
			if [ -e "$user_choice" ]; then
				echo -e "${GREEN}Changement vers: $user_choice${NC}"
				# Convertir en chemin absolu
				if [ -f "$user_choice" ]; then
					new_path=$(cd "$(dirname "$user_choice")" && pwd)/$(basename "$user_choice")
				else
					new_path=$(cd "$user_choice" && pwd)
				fi
				# Redémarrer la surveillance avec le nouveau chemin
				exec "$0" "$new_path"
			else
				echo -e "${RED}Erreur: Le chemin '$user_choice' n'existe pas${NC}"
				echo -e "${YELLOW}Continuation de la surveillance du répertoire actuel...${NC}"
			fi
			;;
		esac
	fi
	echo -e "${YELLOW}----------------------------------------${NC}"
}

# Fonction pour surveiller les changements
watch_files() {
	local watch_path="$1"

	if [ -f "$watch_path" ]; then
		echo -e "${BLUE}Surveillance du fichier: ${watch_path}${NC}"
		echo -e "${YELLOW}Appuyez sur Ctrl+C pour arrêter${NC}"
		echo -e "${YELLOW}========================================${NC}"

		# Lancer la norminette une première fois
		run_norminette "$watch_path"

		# Surveiller un fichier spécifique
		if $FSWATCH_AVAILABLE; then
			echo -e "${GREEN}Utilisation de fswatch pour la surveillance...${NC}"
			fswatch -o "$watch_path" | while read num; do
				echo -e "${YELLOW}[$(date '+%H:%M:%S')] Changement détecté...${NC}"
				run_norminette "$watch_path"
			done
		elif command -v inotifywait &>/dev/null; then
			echo -e "${GREEN}Utilisation d'inotifywait pour la surveillance...${NC}"
			while inotifywait -e modify,create,delete "$watch_path" 2>/dev/null; do
				echo -e "${YELLOW}[$(date '+%H:%M:%S')] Changement détecté...${NC}"
				run_norminette "$watch_path"
			done
		else
			echo -e "${GREEN}Utilisation du mode polling (vérification toutes les 2 secondes)...${NC}"
			watch_file_with_polling "$watch_path"
		fi
	else
		echo -e "${BLUE}Surveillance des fichiers .c et .h dans: ${watch_path}${NC}"
		echo -e "${YELLOW}Appuyez sur Ctrl+C pour arrêter${NC}"
		echo -e "${YELLOW}========================================${NC}"

		# Lancer la norminette une première fois
		run_norminette "$watch_path"

		# Surveiller un répertoire
		if $FSWATCH_AVAILABLE; then
			echo -e "${GREEN}Utilisation de fswatch pour la surveillance...${NC}"
			fswatch -o "$watch_path" --include='.*\.(c|h)$' | while read num; do
				echo -e "${YELLOW}[$(date '+%H:%M:%S')] Changement détecté...${NC}"
				run_norminette "$watch_path"
			done
		elif command -v inotifywait &>/dev/null; then
			echo -e "${GREEN}Utilisation d'inotifywait pour la surveillance...${NC}"
			while inotifywait -r -e modify,create,delete --include='.*\.(c|h)$' "$watch_path" 2>/dev/null; do
				echo -e "${YELLOW}[$(date '+%H:%M:%S')] Changement détecté...${NC}"
				run_norminette "$watch_path"
			done
		else
			echo -e "${GREEN}Utilisation du mode polling (vérification toutes les 2 secondes)...${NC}"
			watch_with_polling "$watch_path"
		fi
	fi
}

# Fonction de surveillance par polling (fallback)
watch_with_polling() {
	local watch_path="$1"
	local last_check=$(date +%s)

	while true; do
		sleep 2

		# Chercher les fichiers modifiés depuis la dernière vérification
		if find "$watch_path" -name "*.c" -o -name "*.h" | xargs stat -f "%m %N" 2>/dev/null | while read mtime file; do
			if [ "$mtime" -gt "$last_check" ]; then
				echo -e "${YELLOW}[$(date '+%H:%M:%S')] Changement détecté dans: $(basename "$file")${NC}"
				run_norminette "$watch_path"
				break
			fi
		done; then
			last_check=$(date +%s)
		fi
	done
}

# Fonction de surveillance par polling pour un fichier spécifique (fallback)
watch_file_with_polling() {
	local watch_path="$1"
	local last_mtime=$(stat -f "%m" "$watch_path" 2>/dev/null)

	while true; do
		sleep 2

		# Vérifier si le fichier a été modifié
		local current_mtime=$(stat -f "%m" "$watch_path" 2>/dev/null)
		if [ "$current_mtime" -gt "$last_mtime" ]; then
			echo -e "${YELLOW}[$(date '+%H:%M:%S')] Changement détecté dans: $(basename "$watch_path")${NC}"
			run_norminette "$watch_path"
			last_mtime="$current_mtime"
		fi
	done
}

# Traitement des arguments
case "${1:-}" in
-h | --help)
	usage
	exit 0
	;;
"")
	# Aucun argument, utiliser le répertoire courant
	watch_path="."
	;;
*)
	# Chemin spécifié
	watch_path="$1"
	;;
esac

# Vérifier que le chemin existe
if [ ! -e "$watch_path" ]; then
	echo -e "${RED}Erreur: Le chemin '$watch_path' n'existe pas${NC}"
	exit 1
fi

# Convertir en chemin absolu
if [ -f "$watch_path" ]; then
	watch_path=$(cd "$(dirname "$watch_path")" && pwd)/$(basename "$watch_path")
else
	watch_path=$(cd "$watch_path" && pwd)
fi

# Démarrer la surveillance
trap 'echo -e "\n${YELLOW}Arrêt de la surveillance...${NC}"; exit 0' INT TERM

watch_files "$watch_path"
