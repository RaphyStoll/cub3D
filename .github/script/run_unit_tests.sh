#!/bin/bash
set -euo pipefail

cd "$(git rev-parse --show-toplevel)" || exit 1

### === CONFIGURATION ===

# Dossiers
TEST_BIN_DIR="test_bin"
LOG_DIR="logs"

# Directories to check with norminette (modifiable)
NORM_DIRS=(src includes)

# Makefile
MAKE_TARGET="ci-test"

# Env file path (optionnel)
ENV_FILE=".env"

### === COULEURS TERMINAL ===

BLACK="\033[0;30m"
RED="\033[0;31m"
GREEN="\033[0;32m"
YELLOW="\033[0;33m"
BLUE="\033[0;34m"
MAGENTA="\033[0;35m"
CYAN="\033[0;36m"
WHITE="\033[0;37m"
LIGHT_GRAY="\033[1;90m"
LIGHT_RED="\033[1;91m"
LIGHT_GREEN="\033[1;92m"
LIGHT_YELLOW="\033[1;93m"
LIGHT_BLUE="\033[1;94m"
LIGHT_MAGENTA="\033[1;95m"
LIGHT_CYAN="\033[1;96m"
LIGHT_WHITE="\033[1;97m"
RESET="\033[0m"
BOLD="\033[1m"
FAINT="\033[2m"
ITALIC="\033[3m"
UNDERLINE="\033[4m"
BLINK="\033[5m"
RAPID_BLINK="\033[6m"
REVERSE="\033[7m"
CROSSED="\033[9m"
NC="\033[0m"

### === FONCTIONS ===

fetch_sub_title() {
	if git rev-parse --git-dir >/dev/null 2>&1; then
		COMMIT_HASH=$(git rev-parse --short HEAD)
		COMMIT_MSG=$(git log -1 --pretty=%s)
		echo "$COMMIT_HASH – $COMMIT_MSG"
	else
		echo "Manual run"
	fi
}

send_status_error() {
	local error_message="$1"
	local subtitle=$(fetch_sub_title)
	echo -e "${MAGENTA}🛠️ Erreur envoyée à ci-status.${RESET}"
	local status_json=$(
		cat <<EOF
{
  "embeds": [{
    "title": "🚨 Erreur CI – Résumé non envoyé",
    "description": "**$subtitle**\\n\\n$error_message",
    "color": 16753920
  }]
}
EOF
	)
	if [ -n "${WEBHOOK_STATUS:-}" ]; then
		curl -s -H "Content-Type: application/json" -X POST -d "$status_json" "${WEBHOOK_STATUS:-}" >/dev/null
	fi
}

send_log() {
	local file="$1"
	local hook_var="$2"
	local url="${!hook_var}"
	if [ -z "${!hook_var:-}" ]; then
		echo -e "${LIGHT_YELLOW}⚠️ $hook_var non configuré, skip envoi de $file${RESET}"
		return
	fi
	echo -e "${CYAN}📎 Envoi de $file via $hook_var...${RESET}"
	curl -s -X POST "$url" \
		-F "file=@$file" \
		-F "payload_json={\"username\":\"CI Bot\",\"content\":\"📄 Résultat de $(basename "$file")\"}"
}

check_dependencies() {
	local deps=(git norminette valgrind curl awk grep sed tee)
	for cmd in "${deps[@]}"; do
		if ! command -v "$cmd" >/dev/null 2>&1; then
			echo -e "${LIGHT_RED}❌ Error: $cmd is not installed. Please install it before running CI.${RESET}"
			send_status_error "Dependency $cmd not found."
			exit 1
		fi
	done
}

check_test_binaries() {
	if [ ! -d "$TEST_BIN_DIR" ]; then
		echo -e "${LIGHT_RED}❌ Test binary directory $TEST_BIN_DIR not found.${RESET}"
		send_status_error "Directory $TEST_BIN_DIR not found."
		exit 1
	fi
	shopt -s nullglob
	local bins=("$TEST_BIN_DIR"/*)
	shopt -u nullglob
	if [ ${#bins[@]} -eq 0 ]; then
		echo -e "${LIGHT_RED}❌ No test binaries found in $TEST_BIN_DIR.${RESET}"
		send_status_error "No test binaries found in $TEST_BIN_DIR."
		exit 1
	fi
}

load_env() {
	# Ensure hooks are defined (empty if not set)
	WEBHOOK_TEST="${WEBHOOK_TEST:-}"
	WEBHOOK_STATUS="${WEBHOOK_STATUS:-}"
	WEBHOOK_VALGRIND="${WEBHOOK_VALGRIND:-}"
	WEBHOOK_NORM="${WEBHOOK_NORM:-}"
	if [ -f "$ENV_FILE" ]; then
		while IFS='=' read -r key val; do
			case "$key" in
			WEBHOOK_TEST)
				if [ -z "$WEBHOOK_TEST" ]; then
					WEBHOOK_TEST="$val"
				fi
				;;
			WEBHOOK_STATUS)
				if [ -z "$WEBHOOK_STATUS" ]; then
					WEBHOOK_STATUS="$val"
				fi
				;;
			WEBHOOK_VALGRIND)
				if [ -z "$WEBHOOK_VALGRIND" ]; then
					WEBHOOK_VALGRIND="$val"
				fi
				;;
			WEBHOOK_NORM)
				if [ -z "$WEBHOOK_NORM" ]; then
					WEBHOOK_NORM="$val"
				fi
				;;
			esac
		done < <(grep -E '^(WEBHOOK_TEST|WEBHOOK_VALGRIND|WEBHOOK_NORM|WEBHOOK_STATUS)=' "$ENV_FILE")
	fi

	export WEBHOOK_TEST WEBHOOK_STATUS WEBHOOK_VALGRIND WEBHOOK_NORM
}

prepare_environment() {
	mkdir -p "$LOG_DIR"
	rm -f "$LOG_DIR"/*.log
	echo -e "${CYAN}[1/5]🔨 Compilation des tests...${RESET}"
	make "$MAKE_TARGET" || {
		echo -e "${LIGHT_YELLOW}❌ Échec compilation des tests${RESET}"
		exit 1
	}
}

run_tests() {
	total=0
	passed=0

	for bin in "$TEST_BIN_DIR"/*; do
		test_name=$(basename "$bin")
		log_file="$LOG_DIR/$test_name.log"
		echo -e "${CYAN}[2/5] 🧪 Lancement de $test_name ${RESET}"

		"$bin" 2>&1 | tee "$log_file" | grep -vE '^Total:|^✅ Réussis:|^❌ Échecs:' >"$log_file.cleaned"
		mv "$log_file.cleaned" "$log_file"

		send_log "$log_file" WEBHOOK_TEST

		if grep -q "KO 🔴" "$log_file"; then
			status="KO"
		else
			status="OK"
		fi

		extract_summary_from_log "$log_file"
		total=$((total + test_total))
		passed=$((passed + test_passed))
	done
}

extract_summary_from_log() {
	local log_file="$1"
	local summary_start
	summary_start=$(grep -n "===== Résumé =====" "$log_file" | cut -d: -f1)

	if [ -n "$summary_start" ]; then
		local success_line fail_line
		success_line=$(sed -n "$((summary_start + 1))p" "$log_file")
		fail_line=$(sed -n "$((summary_start + 2))p" "$log_file")

		test_passed=$(echo "$success_line" | awk '{print $2}' || echo 0)
		test_total=$(echo "$success_line" | awk '{print $4}' || echo 0)
		test_failed=$(echo "$fail_line" | awk '{print $2}' || echo 0)
	else
		test_passed=0
		test_total=0
		test_failed=0
	fi
}

run_norm_checks() {
	NORM_STATUS="OK"
	for dir in "${NORM_DIRS[@]}"; do
		if [ ! -d "$dir" ]; then
			echo -e "${LIGHT_YELLOW}⚠️ Directory $dir does not exist, skipping norm check.${RESET}"
			continue
		fi
		log="$LOG_DIR/norm_${dir}.log"
		echo -e "${CYAN}[3/5] 📝 Vérification norme sur $dir${RESET}"
		norminette "$dir" >"$log" 2>&1 || NORM_STATUS="KO"
		send_log "$log" WEBHOOK_NORM
	done
}

run_valgrind_checks() {
	VALGRIND_STATUS="OK"
	for bin in "$TEST_BIN_DIR"/*; do
		test_name=$(basename "$bin")
		log="$LOG_DIR/valgrind_${test_name}.log"
		echo -e "${CYAN}[4/5] 💀 Valgrind sur $test_name${RESET}"
		valgrind --leak-check=full --error-exitcode=1 "$bin" >"$log" 2>&1 || VALGRIND_STATUS="KO"
		send_log "$log" WEBHOOK_VALGRIND
	done
}

generate_summary_json() {
	JSON=$(
		cat <<EOF
{
  "embeds": [
    {
      "title": "📋 Résultat des tests unitaires",
      "description": "**$SUBTITLE**\\n\\n**Total:** $total\\n**✅ Réussis:** $passed\\n**❌ Échecs:** $failed\\n**Norme:** $NORM_STATUS\\n**Valgrind:** $VALGRIND_STATUS$EXTRA_MSG",
      "color": $COLOR
    }
  ]
}
EOF
	)
	echo -e "${LIGHT_MAGENTA}🔎 Aperçu JSON:\n$JSON${RESET}"
}

send_combined_logs() {
	local combined="$LOG_DIR/combined.log"
	cat "$LOG_DIR"/*.log >"$combined"
	send_log "$combined" WEBHOOK_STATUS
}

collect_fail_details() {
	awk '
    /^----- .* -----$/ { header = $0 }
    / > FAIL:/ { print header; print $0 }
  ' "$LOG_DIR"/*.log || true
}

send_summary() {
	total=${total:-0}
	passed=${passed:-0}
	failed=$((total - passed))
	COLOR=$((failed > 0 ? 16711680 : 65280))

	FAILURE_DETAILS=$(collect_fail_details)
	if [ -n "$FAILURE_DETAILS" ]; then
		EXTRA_MSG=$(printf '%s\n' "$FAILURE_DETAILS" | awk '{printf "\\n%s", $0}')
	else
		EXTRA_MSG=""
	fi

	SUBTITLE=$(fetch_sub_title)

	generate_summary_json

	if [ -z "${WEBHOOK_TEST:-}" ]; then
		echo -e "${LIGHT_RED}❌ Aucun webhook Discord défini. Abandon de l'envoi.${RESET}"
		send_status_error "Aucun webhook de test n'est défini. Résumé non envoyé."
		return
	fi

	if [ -z "${WEBHOOK_STATUS:-}" ]; then
		echo -e "${LIGHT_YELLOW}⚠️ WEBHOOK_STATUS non configuré, skip résumé et log complet${RESET}"
		return
	fi

	if [[ -z "${JSON//[[:space:]]/}" ]]; then
		echo -e "${LIGHT_RED}❌ JSON vide, rien à envoyer.${RESET}"
		send_status_error "Le résumé JSON est vide. Aucune donnée n’a été envoyée au webhook."
		return
	fi

	echo -e "${CYAN}[5/5] 📤 Envoi du résumé à Discord...${RESET}"
	echo -e "${MAGENTA}Contenu JSON généré :\n$JSON\n${RESET}"
	RESPONSE=$(curl -s -o /dev/null -w "%{http_code}" -H "Content-Type: application/json" \
		-X POST \
		-d "$JSON" \
		"$WEBHOOK_STATUS")

	if ! [[ "$RESPONSE" =~ ^[0-9]+$ ]] || [ "$RESPONSE" -ne 204 ]; then
		echo -e "${LIGHT_RED}❌ Envoi échoué. Code HTTP: $RESPONSE${RESET}"
	else
		echo "✅ Résumé envoyé à Discord."
	fi

	send_combined_logs
}

check_webhook() {
	if [ -z "${WEBHOOK_TEST:-}" ]; then
		printf "${LIGHT_RED}❌ ERROR: WEBHOOK_TEST n’est pas défini. Merci de le passer en secret CI ou dans .env.${RESET}"
		exit 1
	fi

	# Webhook de statut facultatif
	if [ -z "${WEBHOOK_STATUS:-}" ]; then
		printf "${LIGHT_YELLOW}⚠️ Warning: WEBHOOK_STATUS non défini ; les erreurs de status ne seront pas envoyées.${RESET}"
	fi

}

### === EXECUTION PRINCIPALE ===

main() {
	echo -e "${CYAN} starting ... ${RESET}"
	check_dependencies
	load_env
	check_webhook
	check_test_binaries
	prepare_environment
	run_tests
	run_norm_checks
	run_valgrind_checks
	send_summary
}

main "$@"
