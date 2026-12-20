"""Read-only US0 C/C++ review hints. No rewriting and no implicit build."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).absolute().parents[4]
REPO = ROOT
DEFAULTS = [REPO / p for p in ("src", "rel", "spm-headers/include", "libs")]
SUFFIX = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp", ".inl"}
SKIP = {".git", ".us0", "build", "orig", "__pycache__", ".agents"}
TOKENS = re.compile(r"""//[^\n]*|/\*.*?(?:\*/|\Z)|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
RULES = {
    "address": r"\b0[xX](?:8[01]|9[0-3]|[Cc][01])[\da-fA-F]{6}[uUlL]*\b",
    "offset": r"(?:\(\s*(?:u8|s8|char|void|unsigned char)\s*\*+\s*\)\s*\w+|\b(?:ptr|base|addr|wp|this)\b)\s*[+-]\s*(?:0[xX]\w+|[1-9]\d+)|\*\s*\([^();]*\*+\s*\)\s*\([^;\n]*[+-]\s*(?:0[xX]\w+|\d+)",
    "assembly": r"\b(?:asm|__asm__?|ASM_FUNC|INCLUDE_ASM|GLOBAL_ASM)\b",
    "compiler-control": r"#\s*pragma\s+(?:optimization|optimize|inline|sym|push|pop|force_active|dont_inline)\b|\b(?:__attribute__|__declspec|__forceinline)\b",
    "pseudocode": r"\b(?:iVar\d+|uVar\d+|local_[\da-fA-F]+|param_\d+|in_[rf]\d+|unaff_\w+|extraout_\w+|LAB_[\da-fA-F]+|CONCAT\d+|undefined[1248]|r(?:[0-9]|[12]\d|3[01])|f(?:[0-9]|[12]\d|3[01])|temp\d+|tmp\d+)\b",
    "casts": r"\(\s*(?:[A-Za-z_]\w*\s*\**)\s*\)\s*\(\s*(?:[us]\d+|int|void|float|double|char|\w+\s*\*)\s*\**\s*\)\s*[\w*(]|(?:reinterpret_cast|const_cast)\s*<",
    "flow": r"\bgoto\b|\bif\s*\(\s*(?:0|1|false|true)\s*\)|\?[^:;\n]*\?",
    "matching-trick": r"\b(?:dummy\d*|fakeMatch\w*|forceMatch\w*|unkStriped|MATCHING_HACK)\b",
}
# Hints are for human review. See docs/SCREENING.md for the narrower PR policy.
RULES.update({
    "stack-shaping": r"\b(?:volatile|register)\b|\b(?:pad|unused|trash|stack|dummy)\w*\s*\[",
    "optimization-barrier": r"\b(?:__builtin_unreachable|__builtin_expect|__assume|__noinline__|__sync_synchronize)\b|#\s*pragma\s+(?:scheduling|peephole|push|pop|global_optimizer|function_align|pool_data)\b",
    "forced-placement": r"\b(?:__section__|__declspec|__attribute__|FORCE_(?:DATA|ACTIVE|RODATA)|COMPILER_STRIP_GATE|SECTION_(?:TEXT|DATA))\b",
    "encoded-instructions": r"\b(?:INCBIN|ASM_INCLUDE|__emit|__opcode|asm_func|ASM_PPC|__asm__)\b|\.(?:incbin|long|4byte)\b",
    "conditional-match": r"#\s*(?:if|elif|ifdef|ifndef|define)\b.*\b(?:NON_MATCHING|FAKEMATCH|MATCHING|MATCHING_HACK|DECOMP_HACK)\b",
    "self-assignment": r"^\s*([a-zA-Z_]\w*)\s*=\s*\1\s*;",
    "opaque-operation": r"\b(?:reinterpret_cast|__builtin_alloca|alloca)\b|(?:\^|\||\+|-)\s*0\s*[;)]",
})
RULES = {k: re.compile(v) for k,v in RULES.items()}
NOTE = re.compile(r"\b(?:hack|workaround|force (?:a )?(?:match|codegen)|to match|to add string|matching trick|for ordering|fake match)\b",re.I)


# Recognized declaration annotations still receive the compiler-control hint.
# A section, code-generation directive, compound or unknown attribute stays blocked.
DECLARATION = re.compile(
    r"\b(?:__attribute__\s*\(\(\s*(?:packed|unused|nothrow|noreturn|warn_unused_result|"
    r"aligned\s*\(\s*(?:1|2|4|8|16|32|64)\s*\))\s*\)\)"
    r"|__declspec\s*\(\s*(?:noreturn|align\s*\(\s*(?:1|2|4|8|16|32|64)\s*\))\s*\))"
)


def inspect(source):
    hints = set()
    def mask(m):
        text = m.group()
        if text.startswith("/"):
            for hit in NOTE.finditer(text):
                hints.add((1 + source.count("\n",0,m.start()+hit.start()),"matching-note"))
        return re.sub(r"[^\n]", " ", text)
    lines = TOKENS.sub(mask,source).splitlines()
    for number,line in enumerate(lines,1):
        for key,pattern in RULES.items():
            subject = DECLARATION.sub(" ", line) if key == "forced-placement" else line
            if pattern.search(subject):
                hints.add((number,key))
    return sorted(hints)


def collect(paths):
    result = set()
    for p in paths:
        if not p.exists():
            raise ValueError(f"Missing path {p}")
        for f in ([p] if p.is_file() else p.rglob("*")):
            extensionless = f.name in {"cctype", "cerrno", "climits", "cmath", "cstdarg", "cstddef",
                                       "cstdio", "cstdlib", "cstring", "cwchar", "new", "exception"}
            if (f.suffix.lower() not in SUFFIX and not extensionless) or SKIP.intersection(f.parts) or not f.is_file():
                continue
            result.add(f.absolute())
    if not result:
        raise ValueError("No C/C++ sources selected")
    return sorted(result)


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="*",type=Path)
    parser.add_argument("--json",action="store_true",help="Print a machine-readable review inventory")
    parser.add_argument("--details",action="store_true",help="Print path, line and review category")
    args = parser.parse_args(argv)
    try:
        files = collect(args.paths or DEFAULTS)
        findings = []
        for f in files:
            path = f.relative_to(ROOT) if ROOT in f.parents else f
            for line,rule in inspect(f.read_text(encoding="utf-8-sig")):
                findings.append(dict(file=path.as_posix(),line=line,rule=rule))
    except (OSError,ValueError) as err:
        parser.error(str(err))
    counts = dict(sorted(Counter(r["rule"] for r in findings).items()))
    if args.json:
        print(json.dumps(dict(files=len(files),counts=counts,findings=findings),indent=2))
    else:
        print(f"{len(files)} files, {len(findings)} review flags. Manual review required for interpretation.")
        for rule,count in counts.items():
            print(f"{rule:20} {count}")
        if args.details:
            for r in findings:
                print("{file}:{line}  {rule}".format(**r))


if __name__=="__main__":
    main(sys.argv[2:] if sys.argv[1:2] and sys.argv[1].lower()=="quality" else sys.argv[1:])
