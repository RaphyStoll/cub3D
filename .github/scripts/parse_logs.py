#!/usr/bin/env python3
import os
import sys
import json
import re
import subprocess


def parse_test_log(path):
    """
    Extrait pour un log de test :
      - test_passed, test_total, test_failed
      - statut global ✅/❌
    """
    name = os.path.splitext(os.path.basename(path))[0]
    with open(path, encoding="utf-8") as f:
        lines = f.readlines()

    # repérer la section "===== Résumé ====="
    for idx, line in enumerate(lines):
        if "===== Résumé =====" in line:
            # lignes suivantes : succès puis échecs
            success = lines[idx + 1].strip()
            failure = lines[idx + 2].strip()
            # ✅ 1 / 7 → passed=1, total=7
            m = re.search(r"✅\s*(\d+)\s*/\s*(\d+)", success)
            p = int(m.group(1)) if m else 0
            t = int(m.group(2)) if m else 0
            # ❌ 6 → failed=6
            m2 = re.search(r"❌\s*(\d+)", failure)
            f = int(m2.group(1)) if m2 else (t - p)
            status = "✅" if f == 0 else "❌"
            return {"name": name, "status": status, "passed": p, "total": t}
    # si pas de résumé trouvé
    return {"name": name, "status": "❌", "passed": 0, "total": 0}


def parse_norm_logs(log_dir):
    """
    Pour chaque norm_<dir>.log :
      - si le fichier est vide ⇒ OK
      - sinon ⇒ KO
    """
    results = []
    for fn in sorted(os.listdir(log_dir)):
        if fn.startswith("norm_") and fn.endswith(".log"):
            dir_name = fn[len("norm_") : -4]
            path = os.path.join(log_dir, fn)
            empty = os.stat(path).st_size == 0
            status = "✅" if empty else "❌"
            results.append({"name": f"Norme {dir_name}", "status": status})
    return results


def parse_valgrind_logs(log_dir):
    """
    Pour chaque valgrind_<test>.log :
      - cherche ERROR SUMMARY: X errors
      - X=0 ⇒ ✅, sinon ⇒ ❌
      - fallback si pas trouvé ⇒ ❌ si non vide
    """
    results = []
    err_re = re.compile(r"ERROR SUMMARY:\s*(\d+)\s+errors?")
    for fn in sorted(os.listdir(log_dir)):
        if fn.startswith("valgrind_") and fn.endswith(".log"):
            test = fn[len("valgrind_") : -4]
            path = os.path.join(log_dir, fn)
            status = None
            with open(path, encoding="utf-8") as f:
                for line in f:
                    m = err_re.search(line)
                    if m:
                        status = "✅" if int(m.group(1)) == 0 else "❌"
                        break
            if status is None:
                # pas de summary ⇒ on considère OK si vide, sinon KO
                status = "✅" if os.stat(path).st_size == 0 else "❌"
            results.append({"name": f"Valgrind {test}", "status": status})
    return results


def main():
    def usage():
        print(f"Usage: {sys.argv[0]} [<logs_dir>]")
        sys.exit(1)

    if len(sys.argv) > 2:
        usage()

    if len(sys.argv) == 2:
        log_dir = sys.argv[1]
    else:
        # Determine repository root; fall back to current directory
        try:
            repo_root = (
                subprocess.check_output(
                    ["git", "rev-parse", "--show-toplevel"], stderr=subprocess.DEVNULL
                )
                .decode()
                .strip()
            )
        except subprocess.CalledProcessError:
            repo_root = os.getcwd()
        log_dir = os.path.join(repo_root, "logs")

    # 1) Tests unitaires
    tests = []
    for fn in sorted(os.listdir(log_dir)):
        if not fn.endswith(".log"):
            continue
        if fn.startswith(("norm_", "valgrind_", "combined")):
            continue
        tests.append(parse_test_log(os.path.join(log_dir, fn)))

    # 2) Norme
    norms = parse_norm_logs(log_dir)
    # 3) Valgrind
    valgrinds = parse_valgrind_logs(log_dir)

    # 4) Construction de l'embed Discord
    fields = []
    for entry in tests:
        fields.append({"name": entry["name"], "value": entry["status"], "inline": True})
    for entry in norms + valgrinds:
        fields.append({"name": entry["name"], "value": entry["status"], "inline": True})

    payload = {"embeds": [{"title": "📋 CI Summary", "fields": fields}]}

    print(json.dumps(payload, ensure_ascii=False))


if __name__ == "__main__":
    main()
