#!/usr/bin/env python3
"""Lands open pull requests as one commit each on a local branch, for a single push to main.

batch.py start BRANCH        make BRANCH from origin/main and write the queue, oldest first
batch.py next                squash the next pull request on; stops at a conflict or a build that doesn't match
batch.py continue            after fixing the tree by hand: commit what's staged for the stopped pull request, and build
batch.py skip WHY            leave the stopped pull request out
batch.py status              what's done and what's left

State is in build/batch.json. Run it from the root of the checkout holding BRANCH. Commits end with what's in $BATCH_TRAILER,
if anything. Nothing here pushes: that, and closing what landed, are the maintainer's, after the checks in docs/workflow.md.
"""
import json, os, re, subprocess, sys
STATE = os.path.join("build", "batch.json")
ALLOWED = ("src/", "asm/", "docs/", "config/matched/", "config/aliases/", "config/labels/")
TRAILER = os.environ.get("BATCH_TRAILER", "")
def sh(*a, check=True):
    r = subprocess.run(a, capture_output=True, text=True)
    if check and r.returncode: sys.exit(f"{' '.join(a)}\n{r.stdout}{r.stderr}")
    return r
def load(): return json.load(open(STATE))
def save(s): json.dump(s, open(STATE, "w"), indent=1)
def view(n):
    return json.loads(sh("gh", "pr", "view", str(n), "--json", "title,body,headRefOid,headRefName,commits,author").stdout)
def build():
    r = sh("python3", "tools/build.py", check=False)
    if (r.stdout + r.stderr).strip().split("\n")[-1] != "matches":
        return False, (r.stdout + r.stderr)[-1500:]
    # a constant going to the wrong copy can match and still fail here
    r = sh("python3", "tools/try-func.py", "--all", check=False)
    if (r.stdout + r.stderr).strip().split("\n")[-1] != "0 failed":
        return False, (r.stdout + r.stderr)[-1500:]
    r = sh("python3", "tools/build.py", "--nonmatching", "--link-only", check=False)
    return r.returncode == 0, (r.stdout + r.stderr)[-1500:]
def commit(n, p):
    last = p["commits"][-1]["authors"][0]
    links = sorted(set(re.findall(r"\b(?:Closes|Refs) #\d+", p["body"] or "", re.I)))
    msg = f"{p['title']} (#{n})\n\n" + ("\n".join(links) + "\n\n" if links else "") + TRAILER
    msg = msg.strip() + "\n"
    who = f"{last['name']} <{last['email']}>"
    # commits made with no git identity still belong to whoever opened it
    if last["email"] == "nobody@localhost":
        login = p["author"]["login"]
        who = f"{login} <{sh('gh', 'api', f'users/{login}', '-q', '.id').stdout.strip()}+{login}@users.noreply.github.com>"
    sh("git", "commit", "-q", "--author", who, "-m", msg)
def land(s, n, p):
    commit(n, p)
    ok, tail = build()
    s["done"].append(n); s["queue"].remove(n); s["stopped"] = None if ok else n; save(s)
    if not ok:
        print(f"#{n} committed but the build doesn't match: fix, `git commit --amend --no-edit`, then `continue`\n{tail}"); sys.exit(1)
    print(f"#{n} landed, matches")
cmd = sys.argv[1] if len(sys.argv) > 1 else "status"
if cmd == "start":
    sh("git", "fetch", "-q", "origin", "main", "+refs/pull/*/head:refs/remotes/pr/*")
    sh("git", "switch", "-q", "--no-track", "-c", sys.argv[2], "origin/main")
    prs = json.loads(sh("gh", "pr", "list", "--limit", "120", "--json", "number,isDraft").stdout)
    queue, skipped = [], {}
    for p in sorted(prs, key=lambda p: p["number"]):
        n = p["number"]
        # gh refuses diffs of more than 300 files
        files = sh("git", "diff", "--name-only", f"origin/main...refs/remotes/pr/{n}").stdout.split()
        bad = [f for f in files if not f.startswith(ALLOWED)]
        if p["isDraft"]: skipped[n] = "draft"
        elif bad: skipped[n] = "changes " + bad[0]
        else: queue.append(n)
    save({"branch": sys.argv[2], "queue": queue, "done": [], "skipped": skipped, "stopped": None}); print(len(queue), "queued; left out:", skipped)
elif cmd == "next":
    s = load()
    if s["stopped"]: sys.exit(f"#{s['stopped']} is stopped: `continue` or `skip`")
    while s["queue"]:
        n = s["queue"][0]; p = view(n)
        sh("git", "fetch", "-q", "origin", f"+refs/pull/{n}/head:refs/remotes/pr/{n}")
        r = sh("git", "merge", "--squash", f"refs/remotes/pr/{n}", check=False)
        u = sh("git", "diff", "--name-only", "--diff-filter=U").stdout.split()
        if u:
            s["stopped"] = n; save(s); print(f"#{n} conflicts:", *u); sys.exit(2)
        if r.returncode: sys.exit(r.stdout + r.stderr)
        if not sh("git", "diff", "--cached", "--name-only").stdout.strip():
            s["skipped"][str(n)] = "nothing left to land"; s["queue"].remove(n); save(s); print(f"#{n} nothing left"); continue
        land(s, n, p)
    print("queue empty")
elif cmd == "continue":
    s = load(); n = s["stopped"]
    if n in s["queue"]:
        s["stopped"] = None; land(s, n, view(n))
    else:
        ok, tail = build(); s["stopped"] = None if ok else n; save(s); print("matches" if ok else tail); sys.exit(0 if ok else 1)
elif cmd == "skip":
    s = load(); n = s["stopped"]
    sh("git", "reset", "-q", "--hard", "HEAD")
    if n in s["queue"]: s["queue"].remove(n)
    s["skipped"][str(n)] = " ".join(sys.argv[2:]); s["stopped"] = None; save(s); print("skipped", n)
else:
    s = load(); print("done", len(s["done"]), "left", len(s["queue"]), "stopped", s["stopped"]); print("skipped", s["skipped"])
