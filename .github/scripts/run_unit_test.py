#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os
import sys
import subprocess
import shutil
import glob
import json
from pathlib import Path

import requests
import asyncio
import re
from typing import List


def parse_memory_log(lines: List[str]) -> str:
    """
    Extrait uniquement la partie rapport de fuite de mémoire.
    Pour Valgrind, commence à 'ERROR SUMMARY:'.
    Pour leaks, commence à 'leaks Report Version:'.
    """
    parsed = []
    capture = False
    for line in lines:
        if not capture:
            if (
                line.startswith("Process ")
                or "ERROR SUMMARY:" in line
                or "leaks Report Version:" in line
            ):
                capture = True
        if capture:
            parsed.append(line)
    return "".join(parsed).strip()


# === CONFIGURATION ===

TEST_BIN_DIR = "test_bin"
LOG_DIR = "logs"
NORM_DIRS = ["src", "includes"]
MAKE_TARGET = "ci-test"
ENV_FILE = ".env"

# === COULEURS TERMINAL ===

BLACK = "\033[0;30m"
RED = "\033[0;31m"
GREEN = "\033[0;32m"
YELLOW = "\033[0;33m"
BLUE = "\033[0;34m"
MAGENTA = "\033[0;35m"
CYAN = "\033[0;36m"
WHITE = "\033[0;37m"
LIGHT_YELLOW = "\033[1;93m"
LIGHT_RED = "\033[1;91m"
LIGHT_MAGENTA = "\033[1;95m"
RESET = "\033[0m"


def fetch_sub_title():
    try:
        commit_hash = (
            subprocess.check_output(
                ["git", "rev-parse", "--short", "HEAD"], stderr=subprocess.DEVNULL
            )
            .decode()
            .strip()
        )
        commit_msg = (
            subprocess.check_output(
                ["git", "log", "-1", "--pretty=%s"], stderr=subprocess.DEVNULL
            )
            .decode()
            .strip()
        )
        return f"{commit_hash} – {commit_msg}"
    except subprocess.CalledProcessError:
        return "Manual run"


def send_status_error(error_message):
    subtitle = fetch_sub_title()
    print(f"{MAGENTA}🛠️ Erreur envoyée à ci-status.{RESET}")
    payload = {
        "embeds": [
            {
                "title": "🚨 Erreur CI – Résumé non envoyé",
                "description": f"**{subtitle}**\n\n{error_message}",
                "color": 16753920,
            }
        ]
    }
    webhook = os.environ.get("WEBHOOK_STATUS")
    if webhook:
        requests.post(
            webhook, json=payload, headers={"Content-Type": "application/json"}
        )


def send_log(file_path, hook_env_var):
    url = os.environ.get(hook_env_var, "")
    if not url:
        print(
            f"{YELLOW}⚠️ {hook_env_var} non configuré, skip envoi de {file_path}{RESET}"
        )
        return
    print(f"{CYAN}📎 Envoi de {file_path} via {hook_env_var}...{RESET}")
    with open(file_path, "rb") as f:
        requests.post(
            url,
            files={"file": f},
            data={
                "payload_json": json.dumps(
                    {
                        "username": "CI Bot",
                        "content": f"📄 Résultat de {Path(file_path).name}",
                    }
                )
            },
        )


def check_dependencies():
    deps = ["git", "norminette", "curl", "awk", "grep", "sed", "tee"]
    for cmd in deps:
        if shutil.which(cmd) is None:
            print(
                f"{LIGHT_RED}❌ Error: {cmd} is not installed. Please install it before running CI.{RESET}"
            )
            send_status_error(f"Dependency {cmd} not found.")
            sys.exit(1)


def check_test_binaries():
    if not os.path.isdir(TEST_BIN_DIR):
        print(f"{LIGHT_RED}❌ Test binary directory {TEST_BIN_DIR} not found.{RESET}")
        send_status_error(f"Directory {TEST_BIN_DIR} not found.")
        sys.exit(1)
    bins = glob.glob(os.path.join(TEST_BIN_DIR, "*"))
    if not bins:
        print(f"{LIGHT_RED}❌ No test binaries found in {TEST_BIN_DIR}.{RESET}")
        send_status_error(f"No test binaries found in {TEST_BIN_DIR}.")
        sys.exit(1)


def load_env():
    for var in ["WEBHOOK_TEST", "WEBHOOK_STATUS", "WEBHOOK_VALGRIND", "WEBHOOK_NORM"]:
        os.environ.setdefault(var, "")

    script_root = Path(__file__).resolve().parent.parent.parent
    possible_env = [Path(ENV_FILE), script_root / ENV_FILE]
    for env_path in possible_env:
        if env_path.is_file():
            with open(env_path) as f:
                for line in f:
                    if "=" not in line:
                        continue
                    key, val = line.strip().split("=", 1)
                    if key in os.environ and not os.environ[key]:
                        os.environ[key] = val
            break


def prepare_environment():
    os.makedirs(LOG_DIR, exist_ok=True)
    for f in Path(LOG_DIR).glob("*.log"):
        f.unlink()
    print(f"{CYAN}[1/6]🔨 Compilation des tests...{RESET}")
    try:
        subprocess.run(["make", MAKE_TARGET], check=True)
    except subprocess.CalledProcessError:
        print(f"{LIGHT_YELLOW}❌ Échec compilation des tests{RESET}")
        sys.exit(1)


def extract_summary_from_log(log_file):
    passed = total = 0
    with open(log_file) as f:
        lines = f.readlines()
    for i, line in enumerate(lines):
        if "===== Résumé =====" in line:
            next_line = lines[i + 1] if i + 1 < len(lines) else ""
            nums = re.findall(r"\d+", next_line)
            if len(nums) >= 1:
                passed = int(nums[0])
            if len(nums) >= 2:
                total = int(nums[1])
            else:
                total = passed
            break
    return passed, total


# --- Async test execution ---
async def run_single_test(bin_path):
    test_name = Path(bin_path).name
    log_path = os.path.join(LOG_DIR, f"{test_name}.log")
    print(f"{CYAN}[2/6] 🧪 Lancement asynchrone de {test_name}{RESET}")
    proc = await asyncio.create_subprocess_exec(
        bin_path, stdout=asyncio.subprocess.PIPE, stderr=asyncio.subprocess.STDOUT
    )
    raw_stdout, _ = await proc.communicate()
    cleaned = "\n".join(
        line
        for line in raw_stdout.decode().splitlines()
        if not line.startswith(("Total:", "✅ Réussis:", "❌ Échecs:"))
    )
    with open(log_path, "w") as f:
        f.write(cleaned)
    send_log(log_path, "WEBHOOK_TEST")
    return extract_summary_from_log(log_path)


async def run_tests_async():
    total = passed = 0
    tasks = []
    for bin_path in sorted(glob.glob(os.path.join(TEST_BIN_DIR, "*"))):
        tasks.append(run_single_test(bin_path))
    results = await asyncio.gather(*tasks)
    for p_passed, p_total in results:
        passed += p_passed
        total += p_total
    return passed, total


def run_tests():
    return asyncio.run(run_tests_async())


def run_norm_checks():
    status = "OK"
    for d in NORM_DIRS:
        if not os.path.isdir(d):
            print(
                f"{YELLOW}⚠️ Directory {d} does not exist, skipping norm check.{RESET}"
            )
            continue
        log_path = os.path.join(LOG_DIR, f"norm_{d}.log")
        print(f"{CYAN}[3/6] 📝 Vérification norme sur {d}{RESET}")
        ret = subprocess.run(
            ["norminette", d], stdout=open(log_path, "w"), stderr=subprocess.STDOUT
        )
        if ret.returncode != 0:
            status = "KO"
        send_log(log_path, "WEBHOOK_NORM")
    return status


ILLEGAL_FUNCS = [
    "puts",
    "strncmp",
    "strcmp",
    "strcat",
    "strchr",
    "strrchr",
    "strlen",
    "strlcpy",
    "strlcat",
    "strnstr",
    "toupper",
    "tolower",
    "atoi",
    "atol",
    "calloc",
    "isalnum",
    "isalpha",
    "isascii",
    "isblank",
    "isspace",
    "isdigit",
    "isprint",
    "bzero",
    "memcmp",
    "memset",
    "memcpy",
    "memchr",
    "memmove",
]


def run_symbol_checks():
    status = "OK"
    found_all = []
    for bin_path in sorted(glob.glob(os.path.join(TEST_BIN_DIR, "*"))):
        name = Path(bin_path).name
        log_path = os.path.join(LOG_DIR, f"symbols_{name}.log")
        print(f"{CYAN}[4/6] ⛔ Vérification fonctions interdits sur {name}{RESET}")
        try:
            nm_output = subprocess.check_output(
                ["nm", "--undefined-only", bin_path],
                text=True,
                stderr=subprocess.DEVNULL,
            )
        except subprocess.CalledProcessError:
            nm_output = ""
        found = [f for f in ILLEGAL_FUNCS if re.search(rf"\\b{f}\\b", nm_output)]
        found_all.extend(found)
        with open(log_path, "w") as f:
            if found:
                status = "KO"
                f.write("Fonctions interdites détectées: " + ", ".join(found) + "\n\n")
                f.write(nm_output)
            else:
                f.write("✅ Aucune fonction interdite détectée\n")
        send_log(log_path, "WEBHOOK_STATUS")
    return status, found_all


def run_valgrind_checks():
    status = "OK"
    valgrind_path = shutil.which("valgrind")
    leaks_path = shutil.which("leaks")
    if not valgrind_path and not leaks_path:
        print(
            f"{LIGHT_RED}❌ Aucun outil de détection de fuites (valgrind ou leaks) n’est installé.{RESET}"
        )
        send_status_error("Ni valgrind ni leaks ne sont installés.")
        sys.exit(1)
    use_valgrind = bool(valgrind_path)
    if not use_valgrind:
        print(
            f"{YELLOW}⚠️ valgrind non disponible, fallback vers leaks --atExit --list{RESET}"
        )
    for bin_path in sorted(glob.glob(os.path.join(TEST_BIN_DIR, "*"))):
        name = Path(bin_path).name
        log_prefix = "valgrind" if use_valgrind else "leaks"
        log_path = os.path.join(LOG_DIR, f"{log_prefix}_{name}.log")
        if use_valgrind:
            print(f"{CYAN}[5/6] 💀 Valgrind sur {name}{RESET}")

            cmd = [
                valgrind_path,
                "--leak-check=full",
                "--error-exitcode=1",
                f"--log-file={log_path}",
                bin_path,
            ]
            ret = subprocess.run(cmd)
        else:
            print(f"{CYAN}[6/6] 💧 Leaks sur {name}{RESET}")
            cmd = [leaks_path, "--atExit", "--list", "--", bin_path]
            ret = subprocess.run(
                cmd, stdout=open(log_path, "w"), stderr=subprocess.STDOUT
            )
        if ret.returncode != 0:
            status = "KO"
        with open(log_path) as f:
            raw_lines = f.readlines()
        parsed_log = parse_memory_log(raw_lines)
        with open(log_path, "w") as f:
            f.write(parsed_log if parsed_log else "".join(raw_lines))
        send_log(log_path, "WEBHOOK_VALGRIND")
    return status


def collect_fail_details():
    details = []
    for log in Path(LOG_DIR).glob("*.log"):
        with open(log) as f:
            header = None
            for line in f:
                if line.startswith("----- ") and line.endswith(" -----\n"):
                    header = line.strip()
                if "FAIL:" in line and header:
                    details.append(header)
                    details.append(line.strip())
    return "\n".join(details)


def generate_summary_json(
    subtitle,
    total,
    passed,
    norm_status,
    symbol_status,
    symbol_found,
    val_status,
    failure_details,
):
    color = 16711680 if (total - passed) > 0 else 65280
    norm_indicator = "🟢" if norm_status == "OK" else "🔴"
    symbol_indicator = "🟢" if symbol_status == "OK" else "🔴"
    valgrind_indicator = "🟢" if val_status == "OK" else "🔴"

    desc_lines = [
        f"**{subtitle}**",
        "",
        f"{norm_indicator} **Norme:** {norm_status}",
        f"{symbol_indicator} **Fonction interdites:** {symbol_status}",
    ]
    if symbol_status == "KO" and symbol_found:
        desc_lines.append("Fonctions interdites :")
        for func in symbol_found:
            desc_lines.append(f"- {func}")
    desc_lines.append(f"{valgrind_indicator} **Valgrind:** {val_status}")
    if failure_details:
        desc_lines.append(failure_details)
    description = "\n".join(desc_lines)
    embed = {
        "title": "📋 Résultat des tests unitaires",
        "description": description,
        "color": color,
    }
    return {"embeds": [embed]}


def send_combined_logs():
    combined = os.path.join(LOG_DIR, "combined.log")
    with open(combined, "w") as outf:
        for log in sorted(Path(LOG_DIR).glob("*.log")):
            with open(log) as inf:
                outf.write(inf.read())
    send_log(combined, "WEBHOOK_STATUS")


def send_summary(passed, total, norm_status, symbol_status, symbol_found, val_status):
    subtitle = fetch_sub_title()
    failure_details = collect_fail_details()
    payload = generate_summary_json(
        subtitle,
        total,
        passed,
        norm_status,
        symbol_status,
        symbol_found,
        val_status,
        failure_details,
    )

    if not os.environ.get("WEBHOOK_TEST"):
        print(f"{LIGHT_RED}❌ Aucun webhook Discord défini. Abandon de l'envoi.{RESET}")
        send_status_error("Aucun webhook de test n’est défini. Résumé non envoyé.")
        return

    if not os.environ.get("WEBHOOK_STATUS"):
        print(
            f"{YELLOW}⚠️ WEBHOOK_STATUS non configuré, skip résumé et log complet{RESET}"
        )
        return

    print(f"{CYAN}[5/6] 📤 Envoi du résumé à Discord...{RESET}")
    resp = requests.post(
        os.environ["WEBHOOK_STATUS"],
        json=payload,
        headers={"Content-Type": "application/json"},
    )
    if resp.status_code != 204:
        print(f"{LIGHT_RED}❌ Envoi échoué. Code HTTP: {resp.status_code}{RESET}")
    else:
        print("✅ Résumé envoyé à Discord.")
    send_combined_logs()


def check_webhook():
    if not os.environ.get("WEBHOOK_TEST"):
        print(
            f"{LIGHT_RED}❌ ERROR: WEBHOOK_TEST n’est pas défini. Merci de le passer en secret CI ou dans .env.{RESET}"
        )
        sys.exit(1)
    if not os.environ.get("WEBHOOK_STATUS"):
        print(
            f"{YELLOW}⚠️ Warning: WEBHOOK_STATUS non défini ; les erreurs de status ne seront pas envoyées.{RESET}"
        )


def main():
    project_root = Path(__file__).resolve().parent.parent.parent
    os.chdir(project_root)
    check_dependencies()
    load_env()
    check_webhook()
    check_test_binaries()
    prepare_environment()
    passed, total = run_tests()
    norm_status = run_norm_checks()
    symbol_status, symbol_found = run_symbol_checks()
    val_status = run_valgrind_checks()
    send_summary(passed, total, norm_status, symbol_status, symbol_found, val_status)


if __name__ == "__main__":
    main()
