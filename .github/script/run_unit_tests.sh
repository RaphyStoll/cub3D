#!/bin/bash

cd "$(git rev-parse --show-toplevel)" || exit 1

### === CONFIGURATION ===

# Dossiers
TEST_BIN_DIR="test_bin"
LOG_DIR="logs"
SUMMARY_FILE="summary.json"
FAILED_LIST="failed_tests.tmp"

# Makefile
MAKE_TARGET="ci-test"

# Env file path (optionnel)
ENV_FILE=".env"

# Webhooks
if [ -z "$WEBHOOK_TEST" ]; then
	echo -e "${LIGHT_YELLOW}Error: WEBHOOK_TEST n’est pas défini. Veuillez le mettre dans .env ou en variable d'environnement.${RESET}"
	exit 1
fi

if [ -z "$WEBHOOK_STATUS" ]; then
	echo -e "${LIGHT_YELLOW}Warning: WEBHOOK_STATUS n’est pas défini ; les erreurs de status ne seront pas envoyées.${RESET}"
fi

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
	if [ -n "$WEBHOOK_STATUS" ]; then
		curl -s -H "Content-Type: application/json" -X POST -d "$status_json" "$WEBHOOK_STATUS" >/dev/null
	fi
}

load_env() {
	if [ -f "$ENV_FILE" ]; then
		export $(grep -v '^' "$ENV_FILE" | grep -E 'WEBHOOK_TEST|WEBHOOK_STATUS' | xargs)
	fi
}

prepare_environment() {
	mkdir -p "$LOG_DIR"
	rm -f "$LOG_DIR"/*.log "$SUMMARY_FILE" "$FAILED_LIST"
	echo -e "${CYAN}[1/3]🔨 Compilation des tests...${RESET}"
	make "$MAKE_TARGET" || {
		echo -e "${LIGHT_YELLOW}❌ Échec compilation des tests${RESET}"
		exit 1
	}
}

run_tests() {
	echo "[" >"$SUMMARY_FILE"
	first=1
	total=0
	passed=0

	for bin in "$TEST_BIN_DIR"/*; do
		test_name=$(basename "$bin")
		log_file="$LOG_DIR/$test_name.log"
		echo -e "${CYAN}[2/3] 🧪 Lancement de $test_name ${RESET}"

		"$bin" 2>&1 | tee "$log_file" | grep -vE '^Total:|^✅ Réussis:|^❌ Échecs:' >"$log_file.cleaned"
		mv "$log_file.cleaned" "$log_file"

		if grep -q "KO 🔴" "$log_file"; then
			status="KO"
		else
			status="OK"
		fi

		extract_summary_from_log "$log_file"
		total=$((total + test_total))
		passed=$((passed + test_passed))

		[ $first -eq 0 ] && echo "," >>"$SUMMARY_FILE"
		first=0
		echo "  { \"test\": \"$test_name\", \"status\": \"$status\" }" >>"$SUMMARY_FILE"
	done

	echo "]" >>"$SUMMARY_FILE"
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

generate_summary_json() {
	JSON=$(
		cat <<EOF
{
  "embeds": [
    {
      "title": "📋 Résultat des tests unitaires",
      "description": "**$SUBTITLE**\\n\\n**Total:** $total\n**✅ Réussis:** $passed\n**❌ Échecs:** $failed$EXTRA_MSG",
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

	echo -e "${CYAN}📎 Envoi du log complet à Discord...${RESET}"
	curl -s -X POST "$WEBHOOK_TEST" \
		-F "file=@$combined" \
		-F "payload_json={\"username\":\"CI Bot\",\"content\":\"📄 Journal complet des tests en pièce jointe.\"}" \
		>/dev/null
	echo -e "${CYAN}✅ Log complet envoyé.${RESET}"
}

collect_fail_details() {
	awk '
    /^ft_[^ ]+:/ {
      fn = $0
      if (getline && $0 ~ /^ > FAIL:/) {
        print fn
        print $0
      }
    }
  ' "$LOG_DIR"/*.log || true
}

send_discord_summary() {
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

	if [ -z "$WEBHOOK_TEST" ]; then
		echo -e "${LIGHT_RED}❌ Aucun webhook Discord défini. Abandon de l'envoi.${RESET}"
		send_status_error "Aucun webhook de test n'est défini. Résumé non envoyé."
		return
	fi

	if [[ -z "${JSON//[[:space:]]/}" ]]; then
		echo -e "${LIGHT_RED}❌ JSON vide, rien à envoyer.${RESET}"
		send_status_error "Le résumé JSON est vide. Aucune donnée n’a été envoyée au webhook."
		return
	fi

	echo -e "${CYAN}[3/3] 📤 Envoi du résumé à Discord...${RESET}"
	echo -e "${MAGENTA}Contenu JSON généré :\n$JSON\n${RESET}"
	RESPONSE=$(curl -s -o /dev/null -w "%{http_code}" -H "Content-Type: application/json" \
		-X POST \
		-d "$JSON" \
		"$WEBHOOK_TEST")

	if ! [[ "$RESPONSE" =~ ^[0-9]+$ ]] || [ "$RESPONSE" -ne 204 ]; then
		echo -e "${LIGHT_RED}❌ Envoi échoué. Code HTTP: $RESPONSE${RESET}"
	else
		echo "✅ Résumé envoyé à Discord."
	fi

	send_combined_logs
}

### === EXECUTION PRINCIPALE ===

load_env
prepare_environment
run_tests
send_discord_summary
