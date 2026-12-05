#!/usr/bin/env bash
# Memory-aware default for compile parallelism (macOS Bash 3.2 / Linux).
# Prints min(logical CPUs, floor((available RAM - reserve) / per-job peak)), at least 1.
#
#   AIVERSE_BUILD_JOB_MEMORY_MB   peak resident memory budgeted per compile job (default below,
#                                 measured with tools/buildmem/tu_memory.py, see
#                                 docs/agents/contracts/build-testing.md "Build memory")
#   AIVERSE_BUILD_MEMORY_RESERVE_MB  memory left for the system and other programs (default 2048)
#   --verbose                     explain the choice on stderr
#
# "Available" is what the OS can hand out without swapping: MemAvailable on Linux; free +
# inactive + speculative pages on macOS. A second build already running lowers it,
# so two builds started one after the other share the machine instead of each taking every core.
set -u
PER_JOB_MB="${AIVERSE_BUILD_JOB_MEMORY_MB:-2048}"
RESERVE_MB="${AIVERSE_BUILD_MEMORY_RESERVE_MB:-2048}"
VERBOSE=0
[ "${1:-}" = "--verbose" ] && VERBOSE=1

cpus=""
avail_mb=""
case "$(uname -s)" in
    Darwin)
        cpus="$(sysctl -n hw.ncpu 2>/dev/null)"
        page="$(sysctl -n hw.pagesize 2>/dev/null)"
        stats="$(vm_stat 2>/dev/null)"
        if [ -n "$page" ] && [ -n "$stats" ]; then
            pages=$(printf '%s\n' "$stats" | awk -F: '
                /^Pages free/ || /^Pages inactive/ || /^Pages speculative/ {
                    gsub(/[^0-9]/, "", $2); s += $2 }
                END { print s + 0 }')
            avail_mb=$(( pages * page / 1048576 ))
        fi
        ;;
    Linux)
        cpus="$(getconf _NPROCESSORS_ONLN 2>/dev/null || nproc 2>/dev/null)"
        avail_mb=$(awk '/^MemAvailable:/ { print int($2 / 1024) }' /proc/meminfo 2>/dev/null)
        ;;
    *)
        cpus="$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo "${NUMBER_OF_PROCESSORS:-}")"
        ;;
esac
case "$cpus" in ''|*[!0-9]*) cpus=4 ;; esac
case "$PER_JOB_MB" in ''|*[!0-9]*|0) PER_JOB_MB=2048 ;; esac
case "$RESERVE_MB" in ''|*[!0-9]*) RESERVE_MB=2048 ;; esac

jobs=$cpus
by_mem=""
case "$avail_mb" in
    ''|*[!0-9]*) ;;
    *)
        usable=$(( avail_mb - RESERVE_MB ))
        [ "$usable" -lt 0 ] && usable=0
        by_mem=$(( usable / PER_JOB_MB ))
        [ "$by_mem" -lt "$jobs" ] && jobs=$by_mem
        ;;
esac
[ "$jobs" -lt 1 ] && jobs=1
if [ "$VERBOSE" = 1 ]; then
    printf 'build jobs: %s (cpus %s, available %s MB, reserve %s MB, %s MB per job%s)\n' \
        "$jobs" "$cpus" "${avail_mb:-unknown}" "$RESERVE_MB" "$PER_JOB_MB" \
        "${by_mem:+, memory allows $by_mem}" >&2
fi
echo "$jobs"
