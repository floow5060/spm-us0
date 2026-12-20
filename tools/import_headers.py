"""Check and copy three private dependencies from an authorized local source tree."""
import argparse
import hashlib
import json
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("checkout", type=Path)
source = parser.parse_args().checkout
root = Path(__file__).absolute().parents[1]
pending = {}
for path, digest in json.loads((root / "private-headers.json").read_text()).items():
    raw = (source / path).read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(raw).hexdigest() != digest:
        raise SystemExit(f"Unexpected header identity at {path}")
    target = root / path
    if target.exists():
        if target.read_bytes().replace(b"\r\n", b"\n") != raw:
            raise SystemExit(f"Refusing to overwrite {path}")
    else:
        pending[target] = raw
for target, data in pending.items():
    with target.open("xb") as file:
        file.write(data)
print("Local headers verified")
