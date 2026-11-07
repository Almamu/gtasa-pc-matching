#!/usr/bin/env python3
"""Pushes a batch to main as it lands: the newest commit batch.py has finished, once build and try-func --all pass here.

batch-publish.py BATCH_CHECKOUT    run from a second checkout, as it moves between commits, alongside `batch.py next`

It closes each pull request as its commit goes, unless it moved after being squashed, and stops at the first failure with
nothing pushed. What it did is in BATCH_CHECKOUT/build/publish.log.
"""
import json, os, re, subprocess, sys, time
BATCH = os.path.abspath(sys.argv[1]); STATE = BATCH + "/build/batch.json"; LOG = BATCH + "/build/publish.log"
def log(m):
    open(LOG, "a").write(time.strftime("%H:%M ") + m + "\n")
def sh(*a, check=True):
    r = subprocess.run(a, capture_output=True, text=True)
    if check and r.returncode: log("FAILED " + " ".join(a) + "\n" + r.stdout[-400:] + r.stderr[-400:]); sys.exit(1)
    return r
BRANCH = json.load(open(STATE))["branch"]
while True:
    s = json.load(open(STATE))
    sh("git", "fetch", "-q", "origin", "main")
    lines = sh("git", "log", "--reverse", "origin/main..refs/heads/" + BRANCH, "--format=%H %s").stdout.strip().split("\n")
    ready = [n for n in s["done"] if n != s["stopped"]]
    pick = None
    for l in lines:
        if not l: continue
        m = re.search(r"\(#(\d+)\)$", l)
        if m and int(m.group(1)) not in ready: break
        if m: pick = l.split()[0]
    if pick:
        sh("git", "switch", "-q", "--detach", pick)
        out = sh("python3", "tools/build.py", check=False)
        if (out.stdout + out.stderr).strip().split("\n")[-1] != "matches":
            log("STOP " + pick[:8] + " doesn't match\n" + (out.stdout + out.stderr)[-600:]); sys.exit(1)
        out = sh("python3", "tools/try-func.py", "--all", check=False)
        if (out.stdout + out.stderr).strip().split("\n")[-1] != "0 failed":
            log("STOP " + pick[:8] + " try-func --all\n" + (out.stdout + out.stderr)[-600:]); sys.exit(1)
        out = sh("python3", "tools/build.py", "--nonmatching", "--link-only", check=False)
        if out.returncode:
            log("STOP " + pick[:8] + " the non-matching link\n" + (out.stdout + out.stderr)[-600:]); sys.exit(1)
        subjects = sh("git", "log", "origin/main.." + pick, "--format=%s").stdout
        sh("git", "fetch", "-q", "origin", "main")
        if sh("git", "merge-base", "--is-ancestor", "origin/main", pick, check=False).returncode:
            log("STOP main moved past " + pick[:8]); sys.exit(1)
        sh("git", "push", "-q", "origin", pick + ":refs/heads/main")
        for n in re.findall(r"\(#(\d+)\)$", subjects, re.M):
            v = json.loads(sh("gh", "pr", "view", n, "--json", "headRefOid,headRefName,state").stdout)
            ref = sh("git", "rev-parse", "refs/remotes/pr/" + n).stdout.strip()
            if v["state"] == "OPEN" and v["headRefOid"] == ref:
                sh("gh", "pr", "close", n); sh("git", "push", "-q", "origin", "--delete", v["headRefName"], check=False); log("landed #" + n)
            else:
                log("left open #" + n + ", it moved or isn't open")
        log("pushed " + pick[:8])
        continue
    if not s["queue"] and not s["stopped"]:
        log("caught up"); sys.exit(0)
    time.sleep(45)
