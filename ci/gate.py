"""GitHub-hosted gate. Never materialize PR files or trust PR-generated results."""
import base64
import hashlib
import json
import os
from pathlib import Path
import re
import sys
import urllib.error
import urllib.request

sys.path.insert(0, str(Path(__file__).absolute().parent))
import policy

LABEL = "ready-for-review"
CONTEXT = "us0/screen"
PROJECT = "floow5060/spm-us0"
OWNER_ID = 81764013


def owner_update(event, pr):
    """Require the project owner's own PR, same-repository head and matching event."""
    repo = event.get("repository") or {}
    repo_id = repo.get("id")
    if (repo.get("full_name") != PROJECT or not repo_id or
            (repo.get("owner") or {}).get("id") != OWNER_ID or
            (event.get("sender") or {}).get("id") != OWNER_ID or
            (pr.get("user") or {}).get("id") != OWNER_ID):
        return False
    # A maintainer action on a contributor PR never changes its policy.
    # Require both the webhook and the current GitHub API view of the same ref.
    original = event["pull_request"]
    return (event["action"] in {"opened", "synchronize", "reopened", "ready_for_review"}
            and original["head"].get("ref") == pr["head"].get("ref")
            and bool(pr["head"].get("ref"))
            and all((side.get("repo") or {}).get("id") == repo_id
                    for side in (original["head"], pr["head"], pr["base"])))


def oid(value):
    if not isinstance(value, str) or not re.fullmatch("[0-9a-f]{40}", value):
        raise ValueError("invalid Git object identity")
    return value


class Direct(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *args):
        raise ValueError("unexpected redirect")


def api(path, method="GET", body=None):
    repo = os.environ["GITHUB_REPOSITORY"]
    url = "https://api.github.com/repos/" + repo + "/" + path
    req = urllib.request.Request(url, method=method, headers={
        "Authorization": "Bearer " + os.environ["GH_TOKEN"],
        "User-Agent": "spm-us0-review",
        "Accept": "application/vnd.github+json",
        "Content-Type": "application/json",
    }, data=None if body is None else json.dumps(body).encode())
    try:
        response = urllib.request.build_opener(Direct()).open(req, timeout=20)
    except urllib.error.HTTPError as error:
        # Only the operation and numeric status are safe to publish.
        if not (method == "DELETE" and error.code == 404):
            print("GitHub API", method, path.split("/", 1)[0], error.code)
        raise
    with response as res:
        data = res.read(8_000_001)
        if len(data) > 8_000_000:
            raise ValueError("oversized API response")
        return json.loads(data) if data else None


def inventory(commit, request):
    root = oid(request("git/commits/" + oid(commit))["tree"]["sha"])
    reply = request("git/trees/" + root + "?recursive=1")
    if reply["truncated"] or reply["sha"] != root:
        raise ValueError("incomplete tree")
    entries = {}
    folded = set()
    for item in reply["tree"]:
        path = item["path"]
        if path.casefold() in folded or not path.isascii():
            raise ValueError("ambiguous path")
        folded.add(path.casefold())
        if item["type"] == "tree" and item["mode"] == "040000":
            continue
        if item["type"] != "blob" or item["mode"] != "100644":
            raise ValueError("executable, link or unsupported Git object")
        entries[path] = (oid(item["sha"]), item["size"])
    return entries


def load_blob(entry, request):
    sha, size = entry
    data = request("git/blobs/" + oid(sha))
    if data["encoding"] != "base64" or data["sha"] != sha:
        raise ValueError("unsupported blob response")
    raw = base64.b64decode("".join(data["content"].split()), validate=True)
    actual = hashlib.sha1(b"blob %d\0" % len(raw) + raw).hexdigest()
    if size != len(raw) or actual != sha:
        raise ValueError("inconsistent blob")
    return raw


def screen(base, head, request=api, *, owner=False):
    compare = request(f"compare/{oid(base)}...{oid(head)}?per_page=1")
    if compare["merge_base_commit"]["sha"] != base or compare["status"] != "ahead":
        raise ValueError("update branch against current main")
    old, new = inventory(base, request), inventory(head, request)
    paths = sorted(p for p in set(old) | set(new) if old.get(p) != new.get(p))
    if not paths or (not owner and len(paths) > policy.MAX_FILES):
        raise ValueError("empty or oversized change")
    deleted = set(old) - set(new)
    if (deleted and not owner) or any(not policy.allowed(p, owner=owner) for p in paths):
        raise ValueError("protected path or deletion")
    sizes = [(p, tree[p][1]) for tree in (old, new) for p in paths if p in tree]
    if (any(not 1 <= size <= policy.file_limit(p, owner=owner) for p, size in sizes) or
            (not owner and sum(size for _, size in sizes) > policy.MAX_TOTAL)):
        raise ValueError("change exceeds limits")
    blocked = False
    removed_units = set()
    for p in paths:
        if p in deleted:
            continue
        before = load_blob(old[p], request) if p in old else None
        after = load_blob(new[p], request)
        hard, hints = policy.review(p, before, after, owner=owner)
        if owner and not hard and before is not None and p in policy.SPLIT_DIRS:
            removed_units.update(policy.removed_sources(p, before, after))
        # No blob text, PR body, exception details or unvalidated path enters logs.
        print(p, "block", sorted(hard), "review", sorted(hints))
        blocked |= bool(hard)
    if not deleted.issubset(removed_units):
        raise ValueError("protected path or deletion")
    for p in sorted(deleted):
        print(p, "removed from US0 splits")
    if blocked:
        raise ValueError("policy violation")


def gate(mode, event, trusted, passed=False, request=api):
    number = int(event["number"])
    head = oid(event["pull_request"]["head"]["sha"])
    oid(trusted)

    def current():
        pr = request(f"pulls/{number}")
        if pr["head"]["sha"] != head:
            raise ValueError("superseded head")
        return pr

    def eligible(pr):
        return (pr["state"] == "open" and not pr["draft"] and
                pr["base"]["ref"] == "main" and pr["base"]["sha"] == trusted
                and event["action"] != "closed")

    def remove():
        try:
            request(f"issues/{number}/labels/{LABEL}", "DELETE")
        except urllib.error.HTTPError as error:
            if error.code != 404:
                raise

    def status(state):
        request("statuses/" + head, "POST", {"state": state, "context": CONTEXT,
                "description": "Static policy only. Independent review required."})

    pr = current()
    if mode == "screen":
        if not eligible(pr):
            raise ValueError("not a current reviewable PR against main")
        owner = owner_update(event, pr)
        print("Review policy:", "owner release" if owner else "contributor")
        screen(trusted, head, request, owner=owner)
        return
    if mode not in ("start", "finish"):
        raise ValueError("invalid mode")
    # Only the two metadata jobs receive write permissions.
    remove()
    if mode == "start":
        status("pending" if eligible(pr) else "failure")
        return
    if not passed or not eligible(pr):
        status("failure")
        return
    try:
        # Keep the status pending until the label has been applied successfully.
        request(f"issues/{number}/labels", "POST", {"labels": [LABEL]})
        if not eligible(current()):
            raise ValueError("stale PR")
        status("success")
        if not eligible(current()):
            raise ValueError("changed during publication")
    except Exception:
        remove()
        status("failure")
        raise


if __name__ == "__main__":
    try:
        gate(sys.argv[1], json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text()),
             os.environ["GITHUB_SHA"], os.getenv("SCREEN_RESULT") == "success")
    except Exception as error:
        print("Gate failed closed.", type(error).__name__)
        if type(error) is ValueError and str(error) in {
            "protected path or deletion", "update branch against current main",
            "change exceeds limits", "not a current reviewable PR against main",
            "executable, link or unsupported Git object", "ambiguous path",
            "empty or oversized change", "superseded head",
        }:
            print(str(error))
        sys.exit(1)
