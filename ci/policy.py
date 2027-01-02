"""Static review of inert byte strings. Never import, extract or run PR files."""
from collections import Counter
import hashlib
import re
from pathlib import Path
import sys
import unicodedata

ROOT = Path(__file__).absolute().parents[1]
sys.path.insert(0, str(ROOT / ".agents/skills/spm-us0-source-quality/scripts"))
import quality

MAX_FILE = 512 * 1024
MAX_FILES = 32
MAX_TOTAL = 2 * 1024 * 1024
MAIN_SYMBOLS = "config/US0/symbols.txt"
SPLIT_DIRS = {"config/US0/splits.txt": "src", "config/US0/relF/splits.txt": "rel"}
REL_HEADER = re.compile(r"include/rel/[A-Za-z0-9_-]+\.h")
SOURCE = re.compile(r"(?:src|rel|spm-headers/(?:include|decomp))/(?:[A-Za-z0-9_-]+/)*[A-Za-z0-9_-]+\.(?:c|cpp|h|hpp)")
NOTE = re.compile(r"notes/[a-z0-9_-]+\.md")
RESERVED = re.compile(r"(?i)(?:^|/)(?:con|prn|aux|nul|com\d|lpt\d)(?:[./]|$)")
BLOCK = {"assembly", "encoded-instructions", "conditional-match", "matching-trick",
         "forced-placement", "optimization-barrier"}
PATTERNS = {
    "script": r"(?im)^\s*(?:#!|@echo\s+off|powershell(?:\.exe)?\s|cmd(?:\.exe)?\s+/c)|<\s*(?:script|iframe|object|embed)\b|javascript\s*:",
    "payload": r"(?i)(?:\\x[0-9a-f]{2}\s*){12}|(?:\\[0-7]{3}){16}|(?:[a-z0-9+/_-]{160,}={0,2})|data:[^,\n]{0,80};base64|(?:0x[0-9a-f]{2,8}[ul]*\s*,\s*){24}|(?:\b\d{1,3}\s*,\s*){64}",
    "credential": r"(?i)-----BEGIN [^\n]*PRIVATE KEY|github_pat_[\w]{20}|gh[pousr]_\w{20}|(?:AKIA|ASIA)[A-Z0-9]{16}|\b(?:api[_-]?key|password|token|secret)\s*[:=]\s*['" + '"' + r"]?[a-z0-9+/_-]{12}",
    "result-claim": r"(?i)\b(?:matched_code|matched_percent|fuzzy_match_percent|strict_bytes|strict_percent|provisional_bytes|linked_bytes|linked_percent|total_code|verified_bytes)\b|\b(?:strict|overall|matched|linked|SPM-specific)\b[^\n]{0,32}\d+(?:\.\d+)?\s*%|\d+(?:\.\d+)?\s*%\s*(?:matched|linked|strict|verified)",
    "private-path": r"(?i)\b[a-z]:[\\/][^\\/\s]|/(?:home|Users)/[^/]+/|\\\\[A-Za-z0-9_-]+\\",
    "unsafe-include": r'(?im)^\s*#\s*(?:include_next|import|embed)\b|^\s*#\s*include\s*(?:[<"](?:[/\\]|[a-z]:|[^>"\n]*\.\.)|(?![ \t<"])\w)',
    "build-control": r"(?im)^\s*(?:#|%:)\s*(?:line|pragma\s+(?!once\b|pack\b)|(?:un)?def(?:ine)?\s+(?:SPM_US0|DECOMP_STATIC|VERSION_US0|BUILD_VERSION|SPM_ASSERT|SIZE_ASSERT|OFFSET_ASSERT|__MWERKS__)\b)|\b_Pragma\s*\(",
    "stack-padding": r"(?is)\bvolatile\s+(?:unsigned\s+)?(?:char|[us]\d+|int|float)\s+\w+\s*\[\s*(?:0x)?[0-9a-f]+\s*\]",
}
CHECKS = {k: re.compile(v) for k, v in PATTERNS.items()}
PROGRESS_FILES = {
    "README.md", "docs/COVERAGE.md", "docs/progress/overall.svg",
    "docs/progress/game.svg", "docs/progress/functions.svg",
    "docs/progress/linked.svg", "docs/progress/map.svg",
}
RELEASE_FILES = PROGRESS_FILES | {
    "configure.py", *SPLIT_DIRS, MAIN_SYMBOLS, "tools/coverage_table.py",
}
INLINE_DIRECTIVE = re.compile(
    r"(?m)^[ \t]*#pragma[ \t]+(?:dont_inline[ \t]+(?:on|reset)|auto_inline[ \t]+(?:off|reset))[ \t]*$"
)


def allowed(path, *, owner=False):
    if owner and path in RELEASE_FILES:
        return True
    if path.casefold().startswith("spm-headers/include/msl/") and path.casefold().endswith(("/stdarg.h", "/new", "/exception")):
        return False
    public = SOURCE.fullmatch(path) or NOTE.fullmatch(path)
    return bool((public or (owner and REL_HEADER.fullmatch(path)))
                and not RESERVED.search(path) and len(path) <= 180)


def file_limit(path, *, owner=False):
    return 4 * 1024 * 1024 if owner and path == MAIN_SYMBOLS else MAX_FILE


def decode(raw, *, limit=MAX_FILE):
    if not raw or len(raw) > limit or raw.startswith((b"MZ", b"\x7fELF", b"PK\x03\x04")):
        raise ValueError("invalid file size or executable signature")
    text = raw.decode("utf-8-sig")
    if any(unicodedata.category(c) in ("Cf", "Cc") and c not in "\r\n\t" for c in text):
        raise ValueError("control or hidden format character")
    if any(len(line) > 2048 for line in text.splitlines()):
        raise ValueError("oversized line")
    return text.replace("\r\n", "\n").replace("\r", "\n")


def removed_sources(path, before, after):
    """Only direct C units removed from the corresponding US0 split list."""
    directory = SPLIT_DIRS[path]

    def units(raw):
        return set(re.findall(r"^[ \t]*([A-Za-z0-9_-]+\.c)[ \t]*:", decode(raw), re.M))

    return {f"{directory}/{name}" for name in units(before) - units(after)}


# Only recognized flat integer tables qualify. Arbitrary dense data, even
# inside a declared array, stays blocked. Never exempt surrounding source.
TABLE = re.compile(
    r"(?m)^[ \t]*(?:static\s+)?const\s+(?:[us](?:8|16|32)|UINT8|int|unsigned(?:\s+char)?)\s+"
    r"[A-Za-z_]\w*\s*\[\s*(?:[1-9][0-9]{0,3})?\s*\]\s*=\s*\{"
    r"(?P<body>[^{};]{1,8192})\}\s*;"
)
INTEGER = re.compile(r"(?:0[xX][0-9a-fA-F]{1,8}|0|[1-9][0-9]{0,8})[uU]?")
JOINED = re.compile(r"(?i)(?:0x[0-9a-f]{2}){40}|(?:\\x[0-9a-f]{2}){20}|[a-z0-9+/]{300,}")


# RFCOMM CRC-8 values in libs/forecast/.../rfcomm/rfc_utils.c, in byte order.
# Require the complete table. The name of an array is never evidence.
RFCOMM_CRC8 = "e3478bb7e14296dca307b6f9b1e04bb09c95c0415ba156f0c3c3d425967db625"


def recognized_table(values):
    if len(values) == 256 and max(values) <= 255:
        if hashlib.sha256(bytes(values)).hexdigest() == RFCOMM_CRC8:
            return True
    step = values[1] - values[0]
    if not 0 < abs(step) <= 256 or max(values) > 65535:
        return False
    return all(b - a == step for a, b in zip(values, values[1:]))


def payload_view(text, result):
    # Avoid recognizing a declaration inside a string or comment. Replacing
    # tokens by spaces in the search view preserves the original offsets.
    view = quality.TOKENS.sub(lambda m: re.sub(r"[^\n]", " ", m.group()), text)
    parts = []
    end = 0
    for table in TABLE.finditer(view):
        start, stop = table.span("body")
        body = text[start:stop]
        fields = [v.strip() for v in body.strip().removesuffix(",").split(",")]
        if not 24 <= len(fields) <= 512 or not all(INTEGER.fullmatch(v) for v in fields):
            continue
        values = [int(v.rstrip("uU"), 0) for v in fields]
        prefix = bytes(v & 255 for v in values[:4])
        if prefix.startswith((b"MZ", b"PK", b"\x7fELF", b"RVZ")):
            result["payload", body] += 1
            continue
        if not recognized_table(values):
            continue
        result["lookup-table", body] += 1
        parts.append(text[end:start])
        parts.append(";")
        end = stop
    return "".join(parts) + text[end:]


def metric_mention(text, match):
    # Permit bare field names in prose only. Keep structured submissions,
    # assignments, numerical claims and percentages in the blocking lane.
    if not match.group().isidentifier():
        return False
    start = text.rfind("\n", 0, match.start()) + 1
    end = text.find("\n", match.end())
    line = text[start:end if end >= 0 else len(text)]
    return bool(re.fullmatch(r"[a-zA-Z _.,'()`-]+", line)
                and len(line.split()) >= 2)


def comparison_sites(text):
    # A C member access after '<' can look like the start of an HTML tag.
    # Never suppress a match inside a comment or literal.
    code = quality.TOKENS.sub(lambda m: re.sub(r"[^\n]", " ", m.group()), text)
    comparison = r"[\w)\]][ \t]+(<)[ \t]+(?:script|object)->[A-Za-z_]\w*"
    return {m.start(1) for m in re.finditer(comparison, code)}


def findings(text, code, *, owner=False):
    # Compare multiplicities including the actual line, never suppress by rule alone.
    text = re.sub(r"\\\n", "", text)
    rows = text.splitlines()
    result = Counter()
    if code:
        for i, rule in quality.inspect(text):
            result[rule, rows[i-1].strip()] += 1
    payload = payload_view(text, result) if code else text
    comparisons = comparison_sites(text) if owner and code else set()
    for rule, pattern in CHECKS.items():
        for match in pattern.finditer(payload if rule == "payload" else text):
            if rule == "script" and match.start() in comparisons:
                continue
            if rule == "result-claim" and not code and metric_mention(text, match):
                result["metric-mention", match.group()] += 1
                continue
            result[rule, match.group()] += 1
    if code and JOINED.search(re.sub(r'["\s,{}]+', "", payload)):
        result["payload", "joined"] += 1
    return result


def review(path, before, after, *, owner=False):
    if not allowed(path, owner=owner):
        return {"protected-path"}, set()
    try:
        limit = file_limit(path, owner=owner)
        old = decode(before, limit=limit) if before is not None else ""
        new = decode(after, limit=limit)
    except ValueError:
        return {"invalid-text-or-binary"}, set()
    code = bool(SOURCE.fullmatch(path) or REL_HEADER.fullmatch(path))
    current = findings(new, code, owner=owner)
    delta = current - findings(old, code, owner=owner)
    issues = {rule for rule, _ in delta}
    # Joined payloads must be rejected even when also present in the base.
    if current["payload", "joined"]:
        issues.add("payload")
    hard = issues & (BLOCK | set(CHECKS))
    if owner:
        # Published figures remain subject to independent local verification.
        if path in PROGRESS_FILES:
            hard.discard("result-claim")
        if code and "build-control" in hard:
            # Only the four MWCC inlining directives used by this project.
            def other_controls(text):
                text = INLINE_DIRECTIVE.sub("", text)
                return Counter(m.group() for m in CHECKS["build-control"].finditer(
                    re.sub(r"\\\n", "", text)))

            if not (other_controls(new) - other_controls(old)):
                hard.discard("build-control")
    return hard, issues - hard
