"""Offline PR fixtures. No network, git checkout, build tools or PR execution."""
import base64
import hashlib
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).absolute().parents[1]
sys.path[:0] = [str(ROOT / "ci"), str(ROOT)]
import gate
import policy
from tools.trusted_report import compare

BASE, HEAD = "1" * 40, "2" * 40
EVENT = {"action": "synchronize", "number": 7, "pull_request": {"head": {"sha": HEAD}}}
PATH = "src/player.c"
ORIGINAL = b'#include <spm/mario.h>\nextern "C" {\nint sample() { return 1; }\n}\n'
GOOD = ORIGINAL.replace(b"1;", b"2;")


class Fixture:
    def __init__(self, path=PATH, data=GOOD, mode="100644", old=ORIGINAL):
        self.pr = {"head": {"sha": HEAD}, "base": {"sha": BASE, "ref": "main"},
                   "state": "open", "draft": False}
        self.labels = {gate.LABEL}
        self.status = []
        self.endpoints = {
            "pulls/7": self.pr,
            f"compare/{BASE}...{HEAD}?per_page=1": {
                "merge_base_commit": {"sha": BASE}, "status": "ahead"},
        }
        for commit, tree, value, perm in [(BASE, "a"*40, old, "100644"), (HEAD, "b"*40, data, mode)]:
            entries = []
            self.endpoints["git/commits/" + commit] = {"tree": {"sha": tree}}
            self.endpoints["git/trees/" + tree + "?recursive=1"] = {
                "truncated": False, "sha": tree, "tree": entries}
            if value is not None:
                sha = hashlib.sha1(b"blob %d\0" % len(value) + value).hexdigest()
                entries.append({"mode": perm, "type": "blob", "size": len(value),
                                "sha": sha, "path": path})
                self.endpoints["git/blobs/" + sha] = {
                    "sha": sha, "encoding": "base64", "content": base64.b64encode(value).decode()}

    def __call__(self, path, method="GET", body=None):
        if method == "GET":
            return self.endpoints[path]
        if method == "DELETE" and path == "issues/7/labels/" + gate.LABEL:
            self.labels.discard(gate.LABEL)
        elif method == "POST" and path == "issues/7/labels":
            self.labels.update(body["labels"])
        elif method == "POST" and path == "statuses/" + HEAD:
            if body["context"] != "us0/screen":
                raise AssertionError("incorrect status")
            self.status.append(body["state"])
        else:
            raise AssertionError("unexpected write")

    def run(self, mode, passed=False):
        gate.gate(mode, EVENT, BASE, passed, self)


class Review(unittest.TestCase):
    def owner_fixture(self, path="configure.py", data=b"# Build settings\n"):
        repo = {"id": 1234, "full_name": "floow5060/spm-us0", "owner": {"id": 81764013}}
        f = Fixture(path, data)
        f.pr["user"] = {"id": 81764013}
        f.pr["head"].update(repo=repo, ref="release")
        f.pr["base"]["repo"] = repo
        event = {"action": "synchronize", "number": 7, "sender": {"id": 81764013},
                 "repository": repo, "pull_request": json.loads(json.dumps(f.pr))}
        return f, event

    def test_owner_identity(self):
        f, event = self.owner_fixture()
        gate.gate("screen", event, BASE, request=f)
        for change in ("sender", "author", "fork", "deleted", "base", "event_head",
                       "repository", "owner", "ref", "label"):
            f, event = self.owner_fixture()
            impostor = {"id": 999, "login": "floow5060"}
            if change == "sender":
                event["sender"] = impostor
            elif change == "author":
                f.pr["user"] = impostor
            elif change == "fork":
                f.pr["head"]["repo"] = {"id": 42}
            elif change == "deleted":
                f.pr["head"]["repo"] = None
            elif change == "base":
                f.pr["base"]["repo"] = {"id": 42}
            elif change == "event_head":
                event["pull_request"]["head"]["repo"] = {"id": 42}
            elif change == "repository":
                event["repository"]["full_name"] = "elsewhere/spm-us0"
            elif change == "owner":
                event["repository"]["owner"] = impostor
            elif change == "ref":
                f.pr["head"]["ref"] = "changed"
            elif change == "label":
                event["action"] = "labeled"
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "protected path"):
                gate.gate("screen", event, BASE, request=f)

    def test_owner_release_bounds(self):
        f, event = self.owner_fixture(PATH)
        tree = f.endpoints["git/trees/" + "b"*40 + "?recursive=1"]["tree"]
        tree.extend(dict(tree[0], path=f"src/test{i}.c") for i in range(policy.MAX_FILES))
        with self.assertRaisesRegex(ValueError, "oversized"):
            f.run("screen")
        gate.gate("screen", event, BASE, request=f)
        with patch.object(policy, "MAX_TOTAL", 10):
            f, event = self.owner_fixture(PATH)
            with self.assertRaisesRegex(ValueError, "exceeds limits"):
                f.run("screen")
            gate.gate("screen", event, BASE, request=f)

    def test_owner_rel_paths(self):
        for path, data in [("include/rel/cart.h", b"#pragma once\nstruct Cart;\n"),
                           ("config/US0/relF/splits.txt", b"cart.c:\n")]:
            f, event = self.owner_fixture(path, data)
            with self.subTest(path=path), self.assertRaisesRegex(ValueError, "protected path"):
                f.run("screen")
            gate.gate("screen", event, BASE, request=f)
        for path, data in [("include/rel/cart.h", b"asm { nop }"),
                           ("include/rel/cart.h", b'#include "../escape.h"'),
                           ("include/rel/cart.h", b"#ifdef MATCHING\n#endif"),
                           ("include/rel/CON.h", GOOD), ("include/rel/cart.py", GOOD),
                           ("include/rel/sub/cart.h", GOOD), ("include/test.h", GOOD),
                           ("config/US0/relF/symbols.txt", GOOD),
                           ("config/US0/relF/splits.txt", b"token=" + b"x"*28)]:
            f, event = self.owner_fixture(path, data)
            with self.subTest(path=path), self.assertRaises(ValueError):
                gate.gate("screen", event, BASE, request=f)

    def test_owner_symbol_limit(self):
        large = b"unit = .text:0x80000000;\n" * 22000
        self.assertGreater(len(large), policy.MAX_FILE)
        f, event = self.owner_fixture(policy.MAIN_SYMBOLS, large)
        gate.gate("screen", event, BASE, request=f)
        with self.assertRaises(ValueError):
            f.run("screen")
        for path, data in [(PATH, large), ("include/rel/cart.h", large),
                           ("config/US0/relF/splits.txt", large),
                           (policy.MAIN_SYMBOLS, large * 8),
                           (policy.MAIN_SYMBOLS, large + b"token=" + b"x"*28),
                           (policy.MAIN_SYMBOLS, large + b"\0")]:
            f, event = self.owner_fixture(path, data)
            with self.subTest(path=path, size=len(data)), self.assertRaises(ValueError):
                gate.gate("screen", event, BASE, request=f)

    def test_owner_source_consolidation(self):
        for split, directory in policy.SPLIT_DIRS.items():
            self.assertEqual(policy.removed_sources(
                split, b"player.c:\n", b"\tplayer.c:  # retained\n"), set())
            path = directory + "/player.c"
            f, event = self.owner_fixture(path, None)
            with self.assertRaisesRegex(ValueError, "deletion"):
                gate.gate("screen", event, BASE, request=f)
            splits = Fixture(split, b"other.c:\n", old=b"player.c:\nother.c:\n")
            for key, value in splits.endpoints.items():
                if key.startswith("git/blobs/"):
                    f.endpoints[key] = value
                elif key.startswith("git/trees/"):
                    f.endpoints[key]["tree"].extend(value["tree"])
            with self.assertRaises(ValueError):
                f.run("screen")
            gate.gate("screen", event, BASE, request=f)
            deleted = f.endpoints["git/trees/" + "a"*40 + "?recursive=1"]["tree"][0]
            other = "rel" if directory == "src" else "src"
            for invalid in [directory + "/other.c", other + "/player.c",
                            directory + "/player.h", "README.md", "ci/gate.py"]:
                deleted["path"] = invalid
                with self.subTest(path=invalid), self.assertRaises(ValueError):
                    gate.gate("screen", event, BASE, request=f)

    def test_owner_pointer_comparisons(self):
        for name in (b"object", b"script"):
            comparison = b"if (i < " + name + b"->count) return 1;\n"
            self.assertFalse(policy.review(PATH, None, comparison, owner=True)[0])
            self.assertIn("script", policy.review(PATH, None, comparison)[0])
            for extra in (b"<script>alert(1)</script>", b"<object data='x'>",
                          b'const char *s = "i < script->count";',
                          b"/* i < object->count */", b"// javascript:alert(1)"):
                with self.subTest(extra=extra):
                    hard, _ = policy.review(PATH, comparison, comparison + extra, owner=True)
                    self.assertIn("script", hard)

    def test_owner_release_content(self):
        for path, data in [("README.md", b"Overall strict 40.05%"),
                           ("docs/progress/map.svg", b"<svg></svg>"),
                           ("config/US0/splits.txt", b"main.c:\n"),
                           (PATH, b"#pragma auto_inline off\n#pragma auto_inline reset"),
                           (PATH, b"#pragma dont_inline on\n#pragma dont_inline reset")]:
            f, event = self.owner_fixture(path, data)
            with self.subTest(path=path), self.assertRaises(ValueError):
                f.run("screen")
            gate.gate("screen", event, BASE, request=f)
        for path, data in [("verify.py", GOOD), ("ci/gate.py", GOOD),
                           ("config/US0/build.sha1", GOOD), (".github/workflows/review.yml", GOOD),
                           ("config/US0/splits.txt", b"PK\x03\x04"),
                           ("README.md", b"strict 50% token=" + b"x"*28),
                           ("docs/progress/map.svg", b"<script>bad</script>"),
                           (PATH, b"#pragma dont_inline on\n#pragma optimize off"),
                           (PATH, b"#pragma auto_inline off\nasm { nop }"),
                           (PATH, b"// matched 100%"), ("orig/game.dol", GOOD)]:
            f, event = self.owner_fixture(path, data)
            with self.subTest(path=path), self.assertRaises(ValueError):
                gate.gate("screen", event, BASE, request=f)

    def test_legitimate_and_invalidation(self):
        for path, data in [(PATH, GOOD), ("notes/input.md", b"Reviewed the input caller."),
                           ("spm-headers/include/spm/test.h", b"#pragma once\nCPP_WRAPPER(spm)\n")]:
            f = Fixture(path, data)
            f.run("start")
            self.assertFalse(f.labels)
            f.run("screen")
            self.assertFalse(f.labels)
            f.run("finish", True)
            self.assertEqual(f.status, ["pending", "success"])
            self.assertEqual(f.labels, {gate.LABEL})
            f.run("start")
            self.assertFalse(f.labels)
            f.run("finish", False)
            self.assertFalse(f.labels)
            self.assertEqual(f.status[-1], "failure")

    def test_numeric_tables(self):
        def array(values):
            return ("static const u8 lookup[] = {" + ", ".join(values) + "};").encode()

        for values in (list(map(str, range(96))), [hex(i) for i in range(255, 0, -1)]):
            table = array(values)
            hard, hints = policy.review(PATH, None, table)
            self.assertFalse(hard)
            self.assertIn("lookup-table", hints)
            for extra in (b"\n" + array(["0x8c"] * 64), b'\nconst char *p = "' + b"A"*180 + b'";',
                          b"\nasm { nop }", b"\n#include \"../escape.h\""):
                self.assertTrue(policy.review(PATH, None, table + extra)[0])
        for data in (array([str(77 + 13*i) for i in range(64)]),
                     array(["0x4d", "0x5a"] + ["0x41"] * 64),
                     array(["0x7f", "0x45", "0x4c", "0x46"] + ["0x00"] * 32),
                     b"/*\n" + array(list(map(str, range(96)))) + b"\n*/"):
            self.assertIn("payload", policy.review(PATH, None, data)[0])

    def test_compiler_annotations(self):
        for attr in (b"__attribute__((packed))", b"__attribute__((aligned(32)))",
                     b"__declspec(align(8))", b"__attribute__((unused))"):
            hard, hints = policy.review(PATH, None, attr + b" int sample;")
            self.assertFalse(hard)
            self.assertIn("compiler-control", hints)
        for attr in (b'__attribute__((section(".text")))', b"__attribute__((packed, used))",
                     b"__attribute__((always_inline))", b"__declspec(section x)",
                     b"__attribute__((aligned(N)))", b"__declspec(unknown)"):
            text = b"__attribute__((unused)) " + attr + b" int sample;"
            self.assertIn("forced-placement", policy.review(PATH, None, text)[0])

    def test_notes_and_claims(self):
        path = "notes/metrics.md"
        text = b"The linked_bytes and strict_bytes fields use different criteria."
        self.assertEqual(policy.review(path, None, text), (set(), {"metric-mention"}))
        for line in (b"strict_bytes = 99", b'{"strict_percent": 100}', b"matched 94%",
                     b"99% linked", b"token=" + b"x"*28, b"<script>bad</script>",
                     b"0x55,"*64, b"#include \"../private.h\""):
            self.assertTrue(policy.review(path, None, text + b"\n" + line)[0])

    def test_protected(self):
        for path in ["ci/gate.py", "spm-headers/include/msl/stdarg.h", "private-headers.json", "tools/project.py", "verify.py", "configure.py",
                     ".agents/skills/spm-us0-source-quality/scripts/quality.py",
                     ".github/workflows/review.yml", "config/US0/build.sha1",
                     "config/US0/relF/symbols.txt", "docs/COVERAGE.md", "README.md",
                     "metrics.json", "src/../us0.py", "libs/forecast/LICENSE",
                     "src/start.cmd", "rel/update.exe", ".gitattributes", "src/CON.c",
                     "notes/result.json", "build/US0/report.json", "src/test.c.exe"]:
            with self.subTest(path=path), self.assertRaises(ValueError):
                Fixture(path).run("screen")

    def test_no_execution(self):
        with patch("subprocess.run", side_effect=AssertionError), patch("os.system", side_effect=AssertionError):
            for data in [b"MZ" + bytes(12), b"\x7fELF", b"\xff", b"PK\x03\x04", b"\0",
                         b"#!/bin/sh\nexit 1", b"asm { nop }", b"__asm__ volatile(\"nop\");",
                         b"as\\\nm { nop }", b"#pragma force_active on", b"#pragma optimize off",
                         b"volatile char pad[32];", b"#include \"../../private.h\"",
                         b"INCBIN(data)", b"if (fakeMatch) {}", b"#ifdef MATCHING",
                         b"0x01," * 40, b"\\x41" * 100, b"Q"*240, "a\u202eb".encode(),
                         b"token=" + b"x"*28, b"// strict_bytes: 1999999",
                         b"/* 100% matched */", b"a"*(policy.MAX_FILE+1)]:
                with self.subTest(prefix=data[:12]), self.assertRaises(ValueError):
                    Fixture(data=data).run("screen")

    def test_hints_and_existing_flags(self):
        hard, soft = policy.review(PATH, None, b"volatile int *device;\nint tmp1;\n")
        self.assertFalse(hard)
        self.assertIn("stack-shaping", soft)
        before = b"asm { nop }\n"
        self.assertEqual(policy.review(PATH, before, before + GOOD), (set(), set()))
        self.assertIn("assembly", policy.review(PATH, before, before*2)[0])
        self.assertFalse(policy.review(PATH, None, b'const char *name = "asm"; // asm\n')[0])

    def test_tree_fail_closed(self):
        for value in ["120000", "160000", "100755"]:
            with self.assertRaises(ValueError):
                Fixture(mode=value).run("screen")
        with self.assertRaises(ValueError):
            Fixture(data=None).run("screen")
        for mutation in ["truncated", "size", "blob", "base", "collision"]:
            f = Fixture()
            tree = f.endpoints["git/trees/" + "b"*40 + "?recursive=1"]
            row = tree["tree"][0]
            if mutation == "truncated":
                tree["truncated"] = True
            if mutation == "size":
                row["size"] += 1
            if mutation == "blob":
                f.endpoints["git/blobs/" + row["sha"]]["content"] = "YWJj"
            if mutation == "base":
                f.endpoints[f"compare/{BASE}...{HEAD}?per_page=1"]["status"] = "diverged"
            if mutation == "collision":
                tree["tree"].append(dict(row, path=PATH.upper()))
            with self.subTest(mutation=mutation), self.assertRaises(ValueError):
                f.run("screen")

    def test_forged_verification(self):
        fresh = {"measures": {"matched_code": 4}, "units": [{"complete": False}]}
        self.assertEqual(compare(fresh, json.loads(json.dumps(fresh))), fresh)
        for override in [{"measures": {"matched_code": 400}}, {"units": [{"complete": True}]}]:
            with self.assertRaises(ValueError):
                compare({**fresh, **override}, fresh)
        with self.assertRaises(ValueError):
            Fixture("notes/results.md", b'{"strict_percent":100,"passed":true}').run("screen")

    def test_stale_draft_and_failure(self):
        f = Fixture()
        f.pr["head"]["sha"] = "3"*40
        with self.assertRaises(ValueError):
            f.run("finish", True)
        self.assertFalse(f.status)
        for changes in [{"draft": True}, {"state": "closed"},
                        {"base": {"ref": "main", "sha": "4"*40}}]:
            f = Fixture()
            f.pr.update(changes)
            f.run("finish", True)
            self.assertFalse(f.labels)
            self.assertEqual(f.status, ["failure"])

    def test_failed_publication(self):
        f = Fixture()
        def fail(path, method="GET", body=None):
            if body and body.get("state") == "success":
                raise RuntimeError("simulated failure")
            return f(path, method, body)
        with self.assertRaises(RuntimeError):
            gate.gate("finish", EVENT, BASE, True, fail)
        self.assertFalse(f.labels)
        self.assertEqual(f.status, ["failure"])


if __name__ == "__main__":
    unittest.main()
