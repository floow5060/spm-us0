"""Refresh the US0 coverage pages from a trusted local build."""

import argparse
import json
from pathlib import Path
import subprocess
import sys
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parents[1]
START = "<!-- us0-progress:start -->"
END = "<!-- us0-progress:end -->"
CATEGORIES = ("total", "SPM", "SDK", "runtime", "middleware")
TITLES = ("Whole program", "SPM game code", "SDK", "Runtime", "Middleware")


def verified_data():
    def run(*args, capture=False):
        return subprocess.run(
            [sys.executable, "-B", *args], cwd=ROOT, check=True,
            stdout=subprocess.PIPE if capture else None, text=True,
        ).stdout

    run("us0.py", "diagnostics")
    run("verify.py")
    rows = run("tools/coverage_table.py", capture=True)
    metrics = json.loads((ROOT / ".us0/metrics.json").read_bytes())["groups"]
    return metrics, rows.strip()


def replace_block(path, body):
    text = path.read_text(encoding="utf-8")
    if text.count(START) != 1 or text.count(END) != 1 or text.index(START) > text.index(END):
        raise ValueError(f"Missing or ambiguous progress block in {path.name}")
    return text.split(START)[0] + START + "\n" + body + "\n" + END + text.split(END)[1]


def badge(label, value, color):
    left = 16 + 7 * len(label)
    right = 18 + 7 * len(value)
    width = left + right
    return f"""<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="22" role="img">
  <title>{escape(label)} {escape(value)}</title>
  <rect width="{width}" height="22" rx="4" fill="#24334b"/>
  <path fill="{color}" d="M{left} 0h{right-4}q4 0 4 4v14q0 4-4 4H{left}Z"/>
  <g fill="white" font-family="Verdana, sans-serif" font-size="11" text-anchor="middle">
    <text x="{left/2}" y="15">{escape(label)}</text>
    <text x="{left+right/2}" y="15">{escape(value)}</text>
  </g>
</svg>
"""


def coverage_map(game):
    total = game["total_bytes"]
    mapped = game["source_span_bytes"]
    strict = game["strict_bytes"]
    linked = game["linked_bytes"]
    segments = (
        ("Linked", linked, "#116960"),
        ("Other strict matches", strict - linked, "#3866ae"),
        ("Mapped, open", mapped - strict, "#c78018"),
        ("Unassigned", total - mapped, "#b8c5d6"),
    )
    lines = [
        '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 800 124" role="img">',
        '  <title>SPM code bytes by matching and mapping status</title>',
        '  <rect width="800" height="124" rx="8" fill="#f3f6fa"/>',
        '  <g font-family="Verdana, sans-serif" font-size="14" fill="#16293f">',
    ]
    offset = 0
    for i, (label, size, color) in enumerate(segments):
        width = 760 * size / total
        x = 20 + i * 192
        lines.extend([
            f'    <rect x="{20+offset:.3f}" y="18" width="{width:.3f}" height="26" fill="{color}"/>',
            f'    <rect x="{x}" y="62" width="12" height="12" fill="{color}"/>',
            f'    <text x="{x+18}" y="73">{label}</text>',
            f'    <text x="{x}" y="102" font-weight="bold">{size:,} bytes</text>',
        ])
        offset += width
    return "\n".join([*lines, "  </g>", "</svg>", ""])


def render(groups, rows):
    total = groups["total"]
    game = groups["SPM"]
    for field in ("total_bytes", "strict_bytes", "linked_bytes", "total_functions", "strict_functions"):
        if sum(groups[key][field] for key in CATEGORIES[1:]) != total[field]:
            raise ValueError(f"Category totals disagree for {field}")
    for key in CATEGORIES:
        g = groups[key]
        if g["provisional_bytes"] or not (
            0 <= g["linked_bytes"] <= g["strict_bytes"] <= g["source_span_bytes"] <= g["total_bytes"]
        ):
            raise ValueError(f"Unresolved or inconsistent coverage for {key}")

    outputs = {}
    badges = []
    for name, label, value, color in (
        ("overall", "Overall strict", f'{total["strict_within_percent"]:.2f}%', "#235696"),
        ("game", "SPM strict", f'{game["strict_within_percent"]:.2f}%', "#116960"),
        ("linked", "Overall linked", f'{total["linked_within_percent"]:.2f}%', "#69469b"),
        ("functions", "Strict functions", f'{total["strict_functions"]:,} / {total["total_functions"]:,}', "#40516b"),
    ):
        path = f"docs/progress/{name}.svg"
        outputs[path] = badge(label, value, color)
        badges.append(f"[![{label} {value}]({path})](docs/COVERAGE.md)")

    summary = [
        " ".join(badges), "",
        "The whole program includes game and library code. Each row uses its own byte total.", "",
        "| Code | Strict matched bytes | Strict coverage | Linked coverage |",
        "|---|---:|---:|---:|",
    ]
    for key, title in zip(CATEGORIES, TITLES):
        g = groups[key]
        summary.append(
            f'| {title} | {g["strict_bytes"]:,} / {g["total_bytes"]:,} '
            f'| {g["strict_within_percent"]:.6f}% | {g["linked_within_percent"]:.6f}% |'
        )
    summary.extend([
        "",
        f'Of {total["total_functions"]:,} functions, {total["strict_functions"]:,} match, '
        f'including {game["strict_functions"]:,} of {game["total_functions"]:,} game functions. '
        f'The build links {total["linked_bytes"]:,} bytes across {total["linked_functions"]:,} '
        'functions from complete source units. No provisional matches are counted.',
    ])
    mapped = game["source_span_bytes"]
    details = [
        "![Distribution of SPM game code, detailed below](progress/map.svg)", "",
        f'Of {game["total_bytes"]:,} game code bytes, {mapped:,} '
        f'({game["source_span_within_percent"]:.6f}%) are mapped to source units. '
        f'Of the {game["strict_bytes"]:,} strictly matched bytes, {game["linked_bytes"]:,} link '
        f'from source. The remaining **{game["total_bytes"]-mapped:,} unassigned bytes** count '
        'toward the game total but have no reliable subsystem assignment.', "",
        "Each row covers only the mapped part of a subsystem. A row can reach 100% while "
        "other functions in that subsystem remain unassigned.", "",
        "| Mapped subsystem | Mapped bytes | Strict bytes | Within mapped | Open bytes | Linked bytes |",
        "|---|---:|---:|---:|---:|---:|", rows,
    ]
    outputs["docs/progress/map.svg"] = coverage_map(game)
    outputs["README.md"] = replace_block(ROOT / "README.md", "\n".join(summary))
    outputs["docs/COVERAGE.md"] = replace_block(ROOT / "docs/COVERAGE.md", "\n".join(details))
    return outputs


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--check", action="store_true", help="fail if published figures are stale")
    mode.add_argument("--write", action="store_true", help="refresh the local badges, map and tables")
    args = parser.parse_args()
    outputs = render(*verified_data())
    stale = []
    for name, content in outputs.items():
        path = ROOT / name
        if not path.exists() or path.read_bytes() != content.encode("utf-8"):
            stale.append(name)
            if args.write:
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(content.encode("utf-8"))
    if stale and args.check:
        sys.exit("Stale coverage files: " + ", ".join(stale))
    print("Updated " + ", ".join(stale) if stale else "Coverage is current.")


if __name__ == "__main__":
    main()
