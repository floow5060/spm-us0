"""Windows US0 helper. Run python us0.py from the repository root. All artifacts stay local."""
import argparse
import csv
from datetime import datetime
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess as sp
import sys

ROOT = Path(__file__).absolute().parent
BUILD = Path("build/US0")
ORIG = Path("orig/US0")
RVZ = ORIG / "R8PE01.rvz"
PAIRS = [
    (ORIG / "sys/main.dol", BUILD / "main.dol", "4669c63d8365dfdced78e5c1518fe2a3f915a0c6"),
    (ORIG / "files/rel/relF/nlzss", BUILD / "relF/relF.rel", "bcbc0bcd790d8399a5778507e949574441fe56a7"),
]
NM = "build/binutils/powerpc-eabi-nm.exe"
GUI = Path("build/tools/objdiff.exe")


def digest(path, algorithm="sha256"):
    h = hashlib.new(algorithm)
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def output(*args):
    return sp.check_output(args, encoding="utf-8", errors="replace").strip()


def run(*args, log=None):
    if log is None:
        sp.run(args, check=True)
        return
    with log.open("a", encoding="utf-8") as out:
        print(">", sp.list2cmdline([str(a) for a in args]), file=out)
        with sp.Popen(args, stdout=sp.PIPE, stderr=sp.STDOUT, text=True,
                      encoding="utf-8", errors="replace") as proc:
            for line in proc.stdout:
                print(line, end="")
                out.write(line)
        if proc.returncode:
            raise sp.CalledProcessError(proc.returncode, args)


def check_inputs():
    for name, expected in json.loads(Path("private-headers.json").read_text()).items():
        if not Path(name).is_file() or hashlib.sha256(Path(name).read_bytes().replace(b"\r\n", b"\n")).hexdigest() != expected:
            raise ValueError(f"Missing or unexpected local header {name}. See README setup.")
    for tool in ("tools/dtk.exe", "tools/objdiff-cli.exe", "tools/sjiswrap.exe",
                 "binutils/powerpc-eabi-nm.exe", "compilers/GC/3.0a5.2/mwldeppc.exe"):
        if not (Path("build") / tool).is_file():
            raise ValueError(f"Supply build/{tool} before configuring. See README setup.")
    # Allow offline builds from DTK's cached inputs, even without the working RVZ.
    for src, _, expected in PAIRS:
        if src.exists() and digest(src, "sha1") != expected:
            raise ValueError(f"Unexpected US0 input hash for {src}")
        if not src.exists() and not RVZ.is_file():
            raise ValueError(f"Missing {src} and {RVZ}")
    if RVZ.exists():
        with RVZ.open("rb") as f:
            header = f.read(0x74)
        if (header[:4] != b"RVZ\x01" or header[0x58:0x60] != b"R8PE01\0\0"
                or header[0x70:0x74] != bytes.fromhex("5D1C9EA3")):
            raise ValueError("Expected R8PE01 disc index 0, revision 0")


def configure(log, force):
    # Always select US0.
    graph = Path("build.ninja")
    if (force or not graph.exists() or not Path("objdiff.json").exists()
            or "configure_args = --version US0" not in graph.read_text(encoding="utf-8").splitlines()):
        run(sys.executable, "configure.py", "--version", "US0", log=log)


def nm(path, *flags):
    return {line.split()[-1] for line in output(NM, *flags, path).splitlines() if line.strip()}


def write_csv(path, columns, rows):
    with path.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.writer(stream)
        writer.writerow(columns)
        writer.writerows(rows)


def audit_symbols(folder, report):
    main = BUILD / "main.elf"
    imports = nm(BUILD / "relF/relF.plf", "-u")
    absent = imports - nm(main, "-g", "--defined-only")
    undefined = nm(main, "-u")
    stats = {"main_undefined": sorted(undefined), "relF_imports": len(imports),
             "relF_missing_from_main": sorted(absent)}
    write_csv(folder / "imports.csv", ["relF_import", "defined_in_main"],
              ((name, name not in absent) for name in sorted(imports)))

    placeholders, differences = [], []
    for module, config in [("main", "symbols.txt"), ("relF", "relF/symbols.txt")]:
        functions = {}
        counts = {"functions": 0, "fn_placeholders": 0, "lbl_placeholders": 0}
        for line in (Path("config/US0") / config).read_text(encoding="utf-8").splitlines():
            match = re.match(r"(\S+) = (\S+):(0x\w+); // type:(\w+)", line)
            if not match:
                continue
            name, section, address, kind = match.groups()
            if kind == "function":
                functions[int(address, 16)] = name
                counts["functions"] += 1
            if kind == "function" and re.fullmatch(r"fn_(?:1_)?[0-9A-Fa-f]+", name):
                counts["fn_placeholders"] += 1
            elif kind == "object" and name.startswith("lbl_"):
                counts["lbl_placeholders"] += 1
            else:
                continue
            placeholders.append((module, kind, section, address, name))
        actual = {int(fn["metadata"]["virtual_address"]): fn["name"]
                  for unit in report["units"] if unit["name"].startswith(module + "/")
                  for fn in unit.get("functions", [])}
        for addr in sorted(functions.keys() | actual.keys()):
            left, right = functions.get(addr), actual.get(addr)
            if left != right:
                reason = "address suffix" if left and right == f"{left}_{addr:X}" else "review"
                differences.append((module, f"0x{addr:08X}", left, right, reason))
        counts["report_addresses"] = len(actual)
        counts["config_only_addresses"] = len(functions.keys() - actual.keys())
        counts["report_only_addresses"] = len(actual.keys() - functions.keys())
        stats[module] = counts
    write_csv(folder / "placeholders.csv", ["module", "type", "section", "address_or_offset", "symbol"],
              placeholders)
    write_csv(folder / "name-differences.csv", ["module", "address_or_offset", "config", "objdiff", "reason"],
              differences)
    stats["address_suffixes"] = sum(row[-1] == "address suffix" for row in differences)
    stats["other_differences"] = len(differences) - stats["address_suffixes"]
    return stats


def diagnostics(folder, log):
    run("ninja", "diff", log=log)
    # DTK can emit symbol size errors with a successful process exit.
    errors = [line for line in log.read_text(encoding="utf-8").splitlines()
              if line.lstrip().startswith("ERROR ")]
    if errors:
        raise ValueError(f"{len(errors)} error messages in {log}. First error was {errors[0]}")
    report = json.loads((BUILD / "report.json").read_text(encoding="utf-8"))
    symbols = audit_symbols(folder, report)
    tools = [GUI, Path("build/tools/objdiff-cli.exe"), Path("build/tools/sjiswrap.exe"),
             Path("build/tools/dtk.exe"), Path(NM), Path("build/binutils/powerpc-eabi-as.exe"),
             Path("build/compilers/GC/3.0a3/mwcceppc.exe"),
             Path("build/compilers/GC/3.0a5.2/mwcceppc.exe"),
             Path("build/compilers/GC/3.0a5.2/mwldeppc.exe")]
    summary = {
        "timestamp": datetime.now().astimezone().isoformat(),
        "target": "R8PE01 US0", "commit": output("git", "rev-parse", "HEAD") if Path(".git").exists() else "source snapshot",
        "git_status": output("git", "status", "--porcelain") if Path(".git").exists() else None,
        "python": sys.version, "ninja": output("ninja", "--version"),
        "dtk": output("build/tools/dtk.exe", "--version"),
        "objdiff": output("build/tools/objdiff-cli.exe", "--version"),
        "tools_sha256": {p.as_posix(): digest(p) if p.exists() else None for p in tools},
        "rvz_copy_sha256": digest(RVZ) if RVZ.exists() else None,
        "sha1": {p.as_posix(): digest(p, "sha1") for src, dst, _ in PAIRS for p in (src, dst)},
        "build": "passed", "dol_diff": "passed", "measures": report["measures"],
        "categories": report["categories"], "symbols": symbols,
        "complete_units": [u["name"] for u in report["units"] if u["metadata"].get("complete")],
        "report_sha256": digest(BUILD / "report.json"),
    }
    (folder / "summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    shutil.copyfile(BUILD / "report.json", folder / "report.json")
    print(json.dumps(symbols, indent=2))
    if symbols["main_undefined"] or symbols["relF_missing_from_main"]:
        raise ValueError("Unresolved references. See summary.json")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["build", "progress", "diagnostics", "objdiff", "changes"])
    action = parser.parse_args().action
    os.chdir(ROOT)
    log = None
    if action == "diagnostics":
        folder = Path(".us0") / datetime.now().strftime("%Y%m%d-%H%M%S-%f")
        folder.mkdir(parents=True)
        print(f"Diagnostics: {folder.absolute()}", flush=True)
        log = folder / "build.log"
    try:
        check_inputs()
        configure(log, action == "build")
        if action in ("progress", "changes"):
            run("ninja", "build/US0/report.json")
            run(sys.executable, "configure.py", "progress", "--version", "US0")
            if action == "changes":
                run("ninja", "changes")
            return
        if action == "objdiff":
            run("ninja", "all_source")
            sp.Popen([GUI.absolute(), "--project-dir", ROOT])
            return
        run("ninja", "all_source", "progress", log=log)
        for src, dst, expected in PAIRS:
            if digest(src, "sha1") != expected or digest(dst, "sha1") != expected:
                raise ValueError(f"US0 SHA-1 check failed for {src} or {dst}")
            print(f"Verified {dst}  {expected}")
        if action == "diagnostics":
            diagnostics(folder, log)
    except (OSError, ValueError, sp.CalledProcessError) as error:
        if log:
            with log.open("a", encoding="utf-8") as out:
                print(f"FAILED: {error}", file=out)
        sys.exit(f"US0: {error}")


if __name__ == "__main__":
    main()
