"""Fail closed when required Studio Preview acceptance was absent or skipped."""
import argparse
from pathlib import Path
import sys
import xml.etree.ElementTree as ET

REQUIRED = (
    "studio_preview_gpu",
    "studio_preview_sessions",
    "studio_preview_readback",
    "studio_preview_map_scope",
    "studio_preview_asset_audit",
    "studio_preview_asset_versions",
    "studio_preview_installed_package",
    "studio_preview_package_scopes",
    "studio_preview_web_owners",
    "studio_preview_input",
    "studio_scene_shortcut_input",
    "studio_scene_edit_input",
    "studio_scene_navigation_input",
    "studio_scene_capture_generation",
    "studio_scene_input_queue",
    "studio_scene_input_source_contract",
)


def violations(root, required=REQUIRED):
    errors = []
    if root.tag not in ("testsuite", "testsuites"):
        return ["not a JUnit report"]
    cases = {}
    for case in root.iter("testcase"):
        cases.setdefault(case.get("name"), []).append(case)
    for name in required:
        matches = cases.get(name, [])
        if len(matches) != 1:
            errors.append(f"{name}: expected one result, found {len(matches)}")
            continue
        case = matches[0]
        if case.get("status") != "run" or any(
            case.find(tag) is not None for tag in ("failure", "error", "skipped")
        ):
            errors.append(f"{name}: not passed")
    return errors


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("--contracts-only", action="store_true",
                        help="CI contract gate only; excludes GPU and cannot certify full acceptance")
    args = parser.parse_args(argv)
    required = tuple(name for name in REQUIRED if name != "studio_preview_gpu") if args.contracts_only else REQUIRED
    try:
        errors = violations(ET.parse(args.report).getroot(), required)
    except (OSError, ET.ParseError) as exc:
        errors = [f"cannot read report: {exc}"]
    if errors:
        for error in errors:
            print(error, file=sys.stderr)
        return 1
    scope = "CI contracts only (GPU not verified)" if args.contracts_only else "required CTest results"
    print(f"Studio Preview {scope}: {len(required)}/{len(required)} PASS (manual acceptance still required)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
