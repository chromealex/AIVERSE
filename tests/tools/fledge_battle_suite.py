"""Run the 21 deterministic battle tests in a locked Fledge test package."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_sources, stage_host

# Preserve all test bodies, including native UDP and the long mobile profiles.
# Only label the selected tests in the temporary package. The compiler runs
# tests from imported modules too, including unrelated machine-specific tests.
CASES = {
    "system/ways": {
        "secure_handshake_and_both_directions": "encrypted, both directions",
        "secure_rejects_unadmitted_tickets_and_garbage": "no ticket for this server, and strangers",
        "secure_drops_replays_and_survives_nat_rebinding": "repeated packets, and a phone that changes its network",
        "secure_stream_tolerates_mobile_loss": "a stream over a bad mobile link",
        "secure_ping_for_server_selection": "how far a server is",
        "secure_real_udp_on_loopback": None,
    },
    "system/match_host": {
        "hosted_allocation_validation_and_admission": "who may play in a hosted match",
        "hosted_restore_confirms_only_the_input_delay_prefix": "a match goes on from a checkpoint",
        "hosted_recovery_needs_both_checksums_even_after_timeout": "a checkpoint needs the sums of both",
        "hosted_lease_expires_while_a_player_is_disconnected": "a match whose owner is silent",
        "battle_control_requests_are_signed_fresh_and_unique": "requests are signed, new and in time",
    },
    "modules/battle_mobile": {
        "crypto_aead_detects_tampering": None,
        "ticket_opens_only_with_the_server_key_and_in_time": None,
        "hero_input_is_one_command_scheme": None,
        "correction_smoother_blends_and_snaps": None,
        "hosted_battles_on_a_bad_mobile_link": None,
        "hosted_battle_survives_suspend_and_network_change": None,
        "hosted_battle_reports_desync": None,
        "battle_join_by_ticket_payload_and_compat": None,
    },
    "modules/battle_outcome": {
        "hosted_rts_topdown_battle_agrees_on_the_outcome": None,
        "rts_outcome_freezes_at_the_result_tick": None,
    },
}
PREFIX = "nemi_battle_tests."


def stage_tests(folder, templates):
    names = [name for cases in CASES.values() for name in cases]
    if len(set(names)) != 21 or len(names) != 21:
        raise ValueError("expected 21 unique battle tests")
    original = ROOT / "tests/net_mobile/battle_tests.cpp"
    if original.is_file():
        source = original.read_text(encoding="utf-8")
        if sorted(re.findall(r"^TEST\((\w+)\)", source, re.M)) != sorted(names):
            raise ValueError("update CASES to match the native battle suite")
    project = templates.resolve() / "topdown_arena"
    if not (project / "game.json").is_file():
        raise ValueError("topdown_arena must be installed for the native battle comparison")
    stage(project, folder)
    groups = {}
    for group, tests in CASES.items():
        path = ROOT / "tests/fledge" / (group + "_test.fdg")
        code = path.read_text(encoding="utf-8")
        for native, label in tests.items():
            marker = f'test "{label or native}" {{'
            if code.count(marker) != 1:
                raise ValueError(f"{group}: missing or duplicate {native}")
            code = code.replace(marker, f'test "{PREFIX}{native}" {{')
        target = folder / path.name
        target.write_text(code, encoding="utf-8")
        groups[target.name] = len(tests)
    return groups


def passed(report, count):
    return report.get("ok") is True and report.get("passed") == count and report.get("failed") == 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--templates", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    args = parser.parse_args()
    compiler = args.compiler.resolve()
    expected = (ENGINE / "generated/VERSION").read_text(encoding="utf-8").strip()
    if subprocess.check_output([compiler, "--version"], text=True).strip() != expected:
        raise SystemExit("use the compiler in engine/fledge/generated/VERSION")
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work, prefix="battle-suite-") as tmp:
        folder = Path(tmp)
        stage_sources(folder)
        stage_host(folder, "server")
        for name in ("fledge.toml", "fledge.lock"):
            shutil.copyfile(ENGINE / name, folder / name)
        groups = stage_tests(folder, args.templates)
        env = dict(os.environ, TMPDIR=tmp, CPATH=str(ROOT))
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, env=env, check=True)
        failed = []
        for source, count in groups.items():
            print(f"{source} ({count} cases)", flush=True)
            result = subprocess.run([compiler, "test", "--filter", PREFIX, source],
                                    cwd=folder, env=env, text=True, stdout=subprocess.PIPE)
            print(result.stdout, end="")
            lines = result.stdout.splitlines()
            if result.returncode or not lines or not passed(json.loads(lines[-1]), count):
                failed.append(source)
        if failed:
            raise SystemExit("incomplete or failed battle cases in " + ", ".join(failed))



if __name__ == "__main__":
    main()
