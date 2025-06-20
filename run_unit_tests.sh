#!/bin/bash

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


# changer pour secret un jour ou pas
if [ -f .env ]; then
  export $(grep -v '^#' .env | xargs)
fi

TEST_BIN_DIR="test_bin"
LOG_DIR="logs"
WEBHOOK_URL="$WEBHOOK_TEST"
SUMMARY_FILE="summary.json"



mkdir -p "$LOG_DIR"
rm -f "$LOG_DIR"/*.log "$SUMMARY_FILE"

echo -e "${CYAN}[1/3]🔨 Compilation des tests...${RESET}"
make tests || { echo -e "${LIGHT_YELLOW}❌ Échec compilation des tests${RESET}"; exit 1; }

FAILED_LIST="failed_tests.tmp"
rm -f "$FAILED_LIST"

echo "[" > "$SUMMARY_FILE"
first=1
total=0
passed=0

for bin in "$TEST_BIN_DIR"/*; do
  test_name=$(basename "$bin")
  log_file="$LOG_DIR/$test_name.log"
  echo -e "${CYAN}[2/3] 🧪 Lancement de $test_name ${RESET}"

  "$bin" > "$log_file" 2>> "$FAILED_LIST"
  if grep -q "KO 🔴" "$log_file"; then
    status="KO"
  else
    status="OK"
    passed=$((passed+1))
  fi

  [ $first -eq 0 ] && echo "," >> "$SUMMARY_FILE"
  first=0
  total=$((total+1))

  echo "  { \"test\": \"$test_name\", \"status\": \"$status\" }" >> "$SUMMARY_FILE"
done

echo "]" >> "$SUMMARY_FILE"

failed=$((total - passed))

if [ -s "$FAILED_LIST" ]; then
  FAILED_LINES=$(jq -Rs '.' "$FAILED_LIST" | sed 's/^"//' | sed 's/"$//' | sed 's/\\n/\\n/g')
  EXTRA_MSG="\\n$FAILED_LINES"
else
  EXTRA_MSG=""
fi

# Format Discord Embed
JSON=$(cat <<EOF
{
  "embeds": [
    {
      "title": "📋 Résultat des tests unitaires",
      "description": "**Total:** $total\n**✅ Réussis:** $passed\n**❌ Échecs:** $failed$EXTRA_MSG",
      "color": $((failed > 0 ? 0xFF0000 : 0x00FF00))
    }
  ]
}
EOF
)

echo -e "${CYAN}[3/3] 📤 Envoi du résumé à Discord...${RESET}"
RESPONSE=$(curl -s -o /dev/null -w "%{http_code}" -H "Content-Type: application/json" \
     -X POST \
     -d "$JSON" \
     "$WEBHOOK_URL")

if [ "$RESPONSE" -ne 204 ]; then
  echo -e "${LIGHT_RED}❌ Envoi échoué. Code HTTP: $RESPONSE${RESET}"
else
  echo "✅ Résumé envoyé à Discord."
fi