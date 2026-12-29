#!/bin/bash
# compare.sh TOOLS WORK PROJECT MAP [SEED] [STEPS]: one map in the old and in the new match; MAP from the folder of the project (maps/m.json).
# TOOLS is the folder that build.sh made. Several at once: `xargs -P 4`.
name=$(echo "$3.$4" | tr -c 'A-Za-z0-9.\n' _ | tail -c 90); out=$2/$name; mkdir -p "$2"
timeout 1200 "$1/old_match" "$3" "$4" "${5:-7}" "$out" "${6:-120}" > "$out.txt" 2>&1
[ $? -le 1 ] || { echo "$name NOT RUN: the old program stopped or took over 20 minutes"; exit 1; }
timeout 1200 "$1/compare" "$out" | sed "s|^$2/||"; [ "${PIPESTATUS[0]}" = 0 ] || { echo "$name NOT RUN: the new program stopped"; exit 1; }
