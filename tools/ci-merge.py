#!/usr/bin/env python3
"""Squashes a pull request into main once the verify pipeline has passed it, closes its issues and starts the report on main.

usage: ci-merge.py

Takes GH_TOKEN, GITHUB_REPOSITORY, PR_NUMBER and HEAD_SHA from the environment. It leaves alone a draft, a pull request that
has moved on since it was checked, and one that changes anything verify doesn't check, as it runs main's tools and workflows
whatever a pull request does to them, so a pass says nothing about those: they're for the maintainer to merge.
"""
import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request

API = "https://api.github.com"
CLOSING_ISSUES = """query($owner: String!, $name: String!, $number: Int!) {
  repository(owner: $owner, name: $name) {
    pullRequest(number: $number) { closingIssuesReferences(first: 50) { nodes { number } } }
  }
}"""
CHECKED = ("src/", "asm/", "docs/", "config/matched/", "config/aliases/", "config/labels/")
PAGE_SIZE = 100
REPORT = "report.yml"


def request(method, path, body=None):
    return call(method, f"{API}/repos/{os.environ['GITHUB_REPOSITORY']}/{path}", body)


def call(method, url, body=None):
    data = json.dumps(body).encode() if body is not None else None
    prepared = urllib.request.Request(url, data, method=method, headers={
        "Authorization": f"Bearer {os.environ['GH_TOKEN']}",
        "Accept": "application/vnd.github+json",
        "User-Agent": "gtasa-pc-matching ci-merge",
    })
    with urllib.request.urlopen(prepared, timeout=60) as response:
        text = response.read()
    return json.loads(text) if text else None


def closing_issues(number):
    """What the pull request says it closes, as GitHub read it. It doesn't act on that for a workflow's token."""
    owner, name = os.environ["GITHUB_REPOSITORY"].split("/")
    query = {"query": CLOSING_ISSUES, "variables": {"owner": owner, "name": name, "number": number}}
    result = call("POST", f"{API}/graphql", query)
    return [issue["number"] for issue in result["data"]["repository"]["pullRequest"]["closingIssuesReferences"]["nodes"]]


def changed_paths(number):
    page = 1
    while True:
        files = request("GET", f"pulls/{number}/files?per_page={PAGE_SIZE}&page={page}")
        for entry in files:
            yield entry["filename"]
            if "previous_filename" in entry:
                yield entry["previous_filename"]
        if len(files) < PAGE_SIZE:
            return
        page += 1


def main():
    number = int(os.environ["PR_NUMBER"])
    pull = request("GET", f"pulls/{number}")
    if pull["draft"] or pull["state"] != "open":
        print("not merging: it's a draft, or it isn't open")
        return
    if pull["head"]["sha"] != os.environ["HEAD_SHA"]:
        print("not merging: it has moved on since it was checked")
        return
    unchecked = sorted({path for path in changed_paths(number) if not path.startswith(CHECKED)})
    if unchecked:
        print("left for the maintainer, as verify doesn't check these:")
        print("\n".join(f"  {path}" for path in unchecked[:20]))
        return
    request("PUT", f"pulls/{number}/merge", {
        "merge_method": "squash", "sha": pull["head"]["sha"], "commit_title": f"{pull['title']} (#{number})",
    })
    print(f"merged #{number}")
    for issue in closing_issues(number):
        request("PATCH", f"issues/{issue}", {"state": "closed", "state_reason": "completed"})
        print(f"closed #{issue}")
    if pull["head"]["repo"] and pull["head"]["repo"]["full_name"] == os.environ["GITHUB_REPOSITORY"]:
        request("DELETE", f"git/refs/heads/{urllib.parse.quote(pull['head']['ref'])}")
    # pushes made with a workflow's token don't start workflows, and this one is what reports progress
    request("POST", f"actions/workflows/{REPORT}/dispatches", {"ref": "main"})


if __name__ == "__main__":
    try:
        main()
    except urllib.error.HTTPError as error:
        # 405 is a conflict with main, which needs main merged into the branch
        sys.exit(f"::error::{error.code} from GitHub: {error.read()[:300].decode(errors='replace')}")
