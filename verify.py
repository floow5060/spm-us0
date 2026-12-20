"""Cross-check after python us0.py diagnostics.

Verify both outputs and all unlinked 100% instruction bodies outside relocation fields.
Check DOL direct branches and SDA, plus REL loader kinds and DOL imports. Local data
placements and paired high/low fields still require a real link. Run without -O.
"""

if not __debug__:
    raise RuntimeError("Enable assertions for the US0 audit")
import collections
import json
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile
d=Path('orig/US0/sys/main.dol').read_bytes()
def u(b):return int.from_bytes(b,'big')
def signed(w,n=16):return (w^(1<<(n-1)))-(1<<(n-1))
sections={s:(a,d[o:o+l]) for s,i in zip(['.text','extab','extabindex','.ctors','.dtors','.rodata','.data','.sdata','.sdata2'],[1,7,8,9,10,11,12,13,14]) for o,a,l in [(u(d[j+4*i:j+4*i+4]) for j in (0,72,144))]}
def loc(sec,start,n):
 a,b=sections[sec]
 return b[start-a:start-a+n] if start>=a else b''


build = Path("build/US0")
from tools.trusted_report import regenerate
report = regenerate()
units = [unit for unit in report["units"] if unit["metadata"].get("source_path")]
rel = Path("orig/US0/files/rel/relF/nlzss").read_bytes()
text = u(rel[84:88]) & ~3
assert (build / "main.dol").read_bytes() == Path("orig/US0/sys/main.dol").read_bytes()
assert (build / "relF/relF.rel").read_bytes() == rel


def imports(data):
    start, size = struct.unpack_from(">II", data, 40)
    sites = {}
    for entry in range(start, start + size, 8):
        module, pos = struct.unpack_from(">II", data, entry)
        section = offset = 0
        while True:
            delta, kind, target, value = struct.unpack_from(">HBBI", data, pos)
            pos += 8
            if kind == 203:
                break
            if kind == 202:
                section, offset = target, 0
                continue
            offset += delta
            if section == 1 and kind != 201:
                sites[offset] = module, kind, target, value
    return sites


sites = imports(rel)
known = {}
for line in Path("config/US0/symbols.txt").read_text().splitlines():
    if " = " in line and "scope:local" not in line:
        known[line.split()[0]] = int(line.split(":")[1].split(";")[0], 16)

# Reference-library calls provide candidate identities, not confirmed symbol labels.
provisional = json.loads(Path("libs/ogws/us0-references.json").read_text())
observed = set()
aliases = json.loads(Path("libs/forecast/us0-aliases.json").read_text())
metrics = collections.defaultdict(collections.Counter)


def credit(group, field, size):
    for category in (group, "total"):
        metrics[category][field + "_bytes"] += size
        metrics[category][field + "_functions"] += 1


# US0 only. Count the function records that objdiff uses for total_code, including
# auto units. Boundary provenance and attribution limits are in docs/COVERAGE.md.
def category(module, address):
    if module == "relF":
        return "SPM"
    assert module == "main"
    if 0x80004000 <= address < 0x800064E0:
        return "runtime"
    if 0x8001D9A0 <= address < 0x80252FE8:
        return "SPM"
    if 0x80252FE8 <= address < 0x80267588:
        return "runtime"
    if 0x80267588 <= address < 0x8029BEE0 or 0x802C9D64 <= address < 0x802E16F4:
        return "SDK"
    if 0x8029BEE0 <= address < 0x802C9D64 or 0x802E16F4 <= address < 0x80319180:
        return "middleware"
    raise ValueError(f"Outside the US0 attribution map at {address:#x}")


seen = set()
for item in report["units"]:
    module = item["metadata"]["module_name"]
    for fn in item.get("functions", []):
        address = int(fn["metadata"]["virtual_address"])
        size = int(fn["size"])
        group = category(module, address)
        assert category(module, address + size - 1) == group
        assert (module, address) not in seen
        seen.add((module, address))
        credit(group, "total", size)
        if item["metadata"].get("source_path"):
            credit(group, "source_span", size)
        if not fn["name"].startswith(("fn_", "func_", "unk_")):
            credit(group, "named", size)

counts = collections.Counter()
local_names = {
    int(l.split(":")[1].split(";")[0], 16): l.split()[0]
    for l in Path("config/US0/symbols.txt").read_text().splitlines()
    if " = .text:" in l and "scope:local" in l
}
targets = collections.defaultdict(set)
remaining = []
for unit in units:
    path = Path(unit["metadata"]["source_path"])
    module = unit["metadata"]["module_name"]
    stem = path.stem
    vendor = path.parts[:3] in (("libs", "ogws", "src"), ("libs", "forecast", "src"), ("libs", "petari", "src"))
    obj = (
        build
        / "src"
        / (
            Path(*path.parts[3:]).with_suffix(".o")
            if vendor
            else Path(stem + ".o")
        )
    )
    if not obj.exists():
        raise FileNotFoundError(obj)
    with obj.open("rb") as stream:
        elf = ELFFile(stream)
        table = elf.get_section_by_name(".symtab")
        functions = {
            s.name: s
            for s in table.iter_symbols()
            if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int)
        }
        refs = collections.defaultdict(list)
        for sec in elf.iter_sections():
            if sec["sh_type"] == "SHT_RELA":
                refs[sec["sh_info"]].extend(sec.iter_relocations())
        for fn in unit.get("functions", []):
            name = fn["name"]
            address = int(fn["metadata"]["virtual_address"])
            size = int(fn["size"])
            group = category(module, address)
            if fn.get("fuzzy_match_percent") != 100:
                remaining.append((stem, name, size, name in functions))
                continue
            counts["matched functions"] += 1
            credit(group, "matched", size)
            if unit["metadata"]["complete"]:
                credit(group, "linked", size)
                credit(group, "strict", size)
                counts["linked"] += size
                continue
            symbol = functions[name]
            assert size == symbol["st_size"], name
            k, start = symbol["st_shndx"], symbol["st_value"]
            raw = bytearray(elf.get_section(k).data()[start : start + size])
            orig = (
                loc(".text", address, size)
                if module == "main"
                else rel[text + address : text + address + size]
            )
            has_provisional = False
            for r in refs[k]:
                offset = r["r_offset"] - start
                if not 0 <= offset < size:
                    continue
                kind = r["r_info_type"]
                dest = table.get_symbol(r["r_info_sym"])
                w = u(orig[offset : offset + 4])
                mask = {
                    1: 0xFFFFFFFF,
                    4: 0xFFFF,
                    6: 0xFFFF,
                    10: 0x3FFFFFC,
                    109: 0x1FFFFF,
                }[kind]
                width = 2 if kind in (4, 6) else 4
                old = u(raw[offset : offset + width])
                original = u(orig[offset : offset + width])
                raw[offset : offset + width] = (
                    (old & ~mask) | (original & mask)
                ).to_bytes(width, "big")
                counts[module + " fixups"] += 1
                if module == "relF":
                    site = sites.get(address + offset)
                    if site:
                        mod, op, section, value = site
                        assert op == kind, (name, site, kind)
                        if mod == 0:
                            targets[dest.name].add(value - r["r_addend"])
                        counts["REL loader"] += 1
                    else:
                        assert kind == 10
                        target = address + offset + signed(w & mask, 26)
                        counts["local REL"] += 1
                if module == "main" and kind == 10:
                    target = address + offset + signed(w & mask, 26) - r["r_addend"]
                    key = aliases.get(dest.name, dest.name) if vendor else dest.name
                    if (
                        vendor
                        and kind == 10
                        and dest["st_shndx"] != "SHN_UNDEF"
                        and local_names.get(target) == key
                    ):
                        counts["confirmed local branches"] += 1
                    elif vendor and key in provisional and key not in known:
                        assert provisional[key] == target, (name, key, hex(target))
                        observed.add(key)
                        has_provisional = True
                    else:
                        targets[key].add(target)
                    counts["branches"] += 1
                if module == "main" and kind == 109:
                    reg = (w >> 16) & 31
                    base = {2: 0x80576280, 13: 0x80574F20}[reg]
                    target = base + signed(w & 65535) - r["r_addend"]
                    # A perfect instruction score can conceal a different literal.
                    section = dest["st_shndx"]
                    load_size = {32: 4, 34: 1, 40: 2, 42: 2, 48: 4, 50: 8}.get(w >> 26)
                    if isinstance(section, int) and load_size:
                        data = elf.get_section(section)
                        if data.name == ".sdata2":
                            pos = dest["st_value"] + r["r_addend"]
                            assert reg == 2 and 0 <= pos <= data.data_size - load_size, name
                            expected = loc(".sdata2", target + r["r_addend"], load_size)
                            fixes = [
                                fix for fix in refs[section]
                                if pos <= fix["r_offset"] < pos + load_size
                            ]
                            if fixes:
                                # GXInit's constant pointer to the 0x600-byte GX state.
                                fix, = fixes
                                state = table.get_symbol(fix["r_info_sym"])
                                assert load_size == 4 and fix["r_offset"] == pos
                                assert fix["r_info_type"] == 1 and fix["r_addend"] == 0
                                assert dest.name == "__GXData" and target == known[dest.name]
                                assert state.name == "gxData" and state["st_size"] == 0x600
                                assert elf.get_section(state["st_shndx"]).name == ".bss"
                                assert u(expected) == 0x805215A0
                                counts["GX state pointer loads"] += 1
                            else:
                                assert data.data()[pos : pos + load_size] == expected, (name, dest.name)
                                counts["SDA2 literal loads"] += 1
                    key = (
                        dest.name
                        if dest["st_shndx"] == "SHN_UNDEF"
                        else stem + "/" + dest.name
                    )
                    if vendor and key in provisional and key not in known:
                        assert provisional[key] == target, (name, key, hex(target))
                        observed.add(key)
                        has_provisional = True
                    else:
                        targets[key].add(target)
            if raw != orig:
                raise ValueError(f"Instruction difference in {name}")
            else:
                credit(group, "provisional" if has_provisional else "strict", size)
                if has_provisional:
                    counts["provisional call or SDA bodies"] += 1
                    counts["bytes with provisional call or SDA"] += size
                counts[module] += size
                counts["partial functions"] += 1
measures = report["measures"]
assert counts["linked"] == int(measures["complete_code"])
assert counts["matched functions"] == int(measures["matched_functions"])
assert sum(counts[k] for k in ("linked", "main", "relF")) == int(
    measures["matched_code"]
)
conflicts = {
    k: list(map(hex, v))
    for k, v in targets.items()
    if len(v) > 1 or (k in known and known[k] not in v)
}
unresolved = {
    k: hex(next(iter(v))) for k, v in targets.items() if k not in known and "/" not in k
}
print(dict(counts))
print("Provisional library references checked separately", len(observed))
print("Unused reference entries", sorted(set(provisional) - observed))
print("Conflicting targets", conflicts)
print("Unidentified external targets", unresolved)
print(
    "Unmatched bytes with same-name compiled functions, including stubs",
    sum(row[2] for row in remaining if row[3]),
)
if conflicts or unresolved:
    raise ValueError("Review relocation destinations")

denominator = int(measures["total_code"])
for category, row in metrics.items():
    for field in ("matched", "strict", "provisional", "linked", "source_span", "named"):
        key = field + "_bytes"
        row.setdefault(key, 0)
        row.setdefault(field + "_functions", 0)
        row[field + "_percent"] = round(100 * row[key] / denominator, 6)
        row[field + "_within_percent"] = round(100 * row[key] / row["total_bytes"], 6)
    for suffix in ("_bytes", "_functions"):
        assert row["matched" + suffix] == row["strict" + suffix] + row["provisional" + suffix]
        assert row["linked" + suffix] <= row["strict" + suffix]
    print(category, {k: v for k, v in row.items() if k.endswith("_percent")})
assert metrics["total"]["total_bytes"] == denominator == 3537380
assert metrics["total"]["total_functions"] == int(measures["total_functions"])
assert metrics["total"]["matched_bytes"] == int(measures["matched_code"])
assert observed == set(provisional), "Stale provisional identities"
output = Path(".us0/metrics.json")
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps({"total_code": denominator, "groups": metrics}, indent=2) + "\n")
