"""Local verification only. Run after a clean build of reviewed inputs."""
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile

REFERENCES = {
    "sys/main.dol": "4669c63d8365dfdced78e5c1518fe2a3f915a0c6",
    "files/rel/relF/nlzss": "bcbc0bcd790d8399a5778507e949574441fe56a7",
}


def compare(cached, fresh):
    if cached != fresh:
        raise ValueError("Build report differs from independently regenerated objdiff output")
    return fresh


def regenerate():
    for name, digest in REFERENCES.items():
        if hashlib.sha1((Path("orig/US0") / name).read_bytes()).hexdigest() != digest:
            raise ValueError("Unexpected US0 input")
    cached = json.loads(Path("build/US0/report.json").read_bytes())
    with tempfile.TemporaryDirectory(dir="build") as directory:
        out = Path(directory) / "independent.json"
        subprocess.run(["build/tools/objdiff-cli.exe", "report", "generate", "-o", str(out)],
                       check=True)
        return compare(cached, json.loads(out.read_bytes()))
