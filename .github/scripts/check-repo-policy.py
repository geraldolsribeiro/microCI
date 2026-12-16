#!/usr/bin/env python3
"""Repository policy checks for microCI.

Runs as the `policy` job of .github/workflows/policy.yml, which is the
check that must pass on *every* push (it is not affected by the
docs-only skip of c-cpp.yml).

Checks:
  1. every workflow file parses as YAML
  2. every job declares timeout-minutes (no 6h hangs)
  3. Changelog.md: every version section has a link definition and the
     sections are in descending order
  4. include/MicroCI.hpp version matches the newest changelog section
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
failures: list[str] = []


def fail(msg: str) -> None:
    failures.append(msg)


# --- 1/2: workflow sanity ---------------------------------------------------
try:
    import yaml  # provided by actions/setup-python; guard for local runs
except ImportError:
    yaml = None

workflows = sorted((ROOT / ".github" / "workflows").glob("*.yml"))
for wf in workflows:
    if yaml is None:
        print(f"[skip] PyYAML unavailable; cannot parse {wf.name}")
        continue
    try:
        data = yaml.safe_load(wf.read_text(encoding="utf-8"))
    except Exception as exc:  # noqa: BLE001
        fail(f"{wf.name}: invalid YAML ({exc})")
        continue
    jobs = data.get("jobs") or {}
    if not jobs:
        fail(f"{wf.name}: workflow has no jobs")
    for name, job in jobs.items():
        if not isinstance(job, dict):
            continue
        if "timeout-minutes" not in job:
            fail(f"{wf.name}: job '{name}' is missing timeout-minutes")

# --- 3: changelog structure -------------------------------------------------
changelog = (ROOT / "Changelog.md").read_text(encoding="utf-8")
header_re = re.compile(r"^## \[v?(\d+\.\d+\.\d+)\](?: - (\d{4}-\d{2}-\d{2}))?$", re.M)
headers = header_re.findall(changelog)
if not re.search(r"^\[Unreleased\]: ", changelog, re.M):
    fail("Changelog.md: missing '[Unreleased]' link definition")

seen: list[tuple[str, str | None]] = []
for version, date in headers:
    if not re.search(rf"^\[v?{re.escape(version)}\]: ", changelog, re.M):
        fail(f"Changelog.md: section [{version}] has no link definition")
    seen.append((version, date))


def vtuple(v: str) -> tuple[int, ...]:
    return tuple(int(x) for x in v.split("."))


versions = [v for v, _ in seen]
if versions != sorted(versions, key=vtuple, reverse=True):
    fail("Changelog.md: version sections are not in descending order")

# --- 4: source version matches changelog ------------------------------------
microci_hpp = (ROOT / "include" / "MicroCI.hpp").read_text(encoding="utf-8")
m = re.search(r'microCI_version\s+"([\d.]+)"', microci_hpp)
if not m:
    fail("include/MicroCI.hpp: microCI_version not found")
elif versions:
    newest = versions[0]
    if m.group(1) != newest and newest != "0.0.0":
        # acceptable only while an Unreleased section already carries the bump
        unreleased = changelog.split("## [Unreleased]")[1].split("## [")[0]
        if f"[{m.group(1)}]" not in unreleased:
            fail(
                f"version mismatch: microCI_version={m.group(1)} but newest "
                f"changelog section is [{newest}]"
            )

if failures:
    print("Policy check FAILED:")
    for f_ in failures:
        print(f"  - {f_}")
    sys.exit(1)
print(f"Policy check OK ({len(workflows)} workflows, {len(versions)} changelog sections)")