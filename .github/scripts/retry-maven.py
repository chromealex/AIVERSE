"""Retry a Gradle build on a Maven Central rate limit, and once on a file that Gradle may only remember as missing."""
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time


RATE_LIMIT = re.compile(
    rb"Could not (?:GET|HEAD) 'https://repo[.]maven[.]apache[.]org/maven2/"
    rb"[^']+'[.] Received status code 429 from server"
)
# Gradle remembers for 24 hours that a repository had no such file and fails without asking again. CI keeps
# that memory in the Gradle cache, so one short fault of a Maven server breaks every run of the next day.
MISSING_FILE = re.compile(rb"Could not find \S+[.](?:aar|jar) \([^()\s]+:[^()\s]+:[^()\s]+\)[.]")


def forget_missing_files():
    """Drop what Gradle knows about repositories; the downloaded files stay."""
    home = Path(os.environ.get("GRADLE_USER_HOME") or Path.home() / ".gradle")
    for metadata in (home / "caches" / "modules-2").glob("metadata-*"):
        shutil.rmtree(metadata, ignore_errors=True)


def run(command):
    delays = [60, 180]
    asked_again = False
    env = dict(os.environ)
    while True:
        throttled = missing = False
        with subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env) as child:
            for line in child.stdout:
                sys.stdout.buffer.write(line)
                sys.stdout.buffer.flush()
                if RATE_LIMIT.search(line):
                    throttled = True
                if MISSING_FILE.search(line):
                    missing = True
        if child.returncode <= 0:
            return child.returncode
        if throttled and delays:
            delay = delays.pop(0)
            print(f"Maven Central HTTP 429. Retrying Android build in {delay}s.", flush=True)
            time.sleep(delay)
        elif missing and not throttled and not asked_again:
            asked_again = True
            print("A Maven file is missing. Asking the server again without Gradle's memory of it.", flush=True)
            forget_missing_files()
            # The daemon of the failed build still holds that memory: do not use it again.
            env["GRADLE_OPTS"] = (env.get("GRADLE_OPTS", "") + " -Dorg.gradle.daemon=false").strip()
        else:
            return child.returncode


if __name__ == "__main__":
    sys.exit(run(sys.argv[1:]))
