#!/bin/bash
# Version gate check: run the CMakeLists flag snippet under several project versions.
# Run from the repository root: bash tests/animation/video_mocap_flag_gate.sh
set -e
d=$(mktemp -d)
for v in 4.0.0 4.1.0 4.2.0 4.3.1; do
  printf 'cmake_minimum_required(VERSION 3.20)\nproject(T VERSION %s LANGUAGES NONE)\n' $v > $d/CMakeLists.txt
  sed -n '/^if(PROJECT_VERSION VERSION_GREATER_EQUAL 4.2.0)/,/^option(NEMI_VIDEO_MOCAP/p' CMakeLists.txt >> $d/CMakeLists.txt
  echo 'message(STATUS "NEMI_VIDEO_MOCAP=${NEMI_VIDEO_MOCAP}")' >> $d/CMakeLists.txt
  rm -rf $d/b; out=$(cmake -S $d -B $d/b 2>&1 | grep -o "NEMI_VIDEO_MOCAP=[A-Z]*")
  echo "version $v: $out"
  case $v in 4.0.0|4.1.0) [ "$out" = "NEMI_VIDEO_MOCAP=OFF" ];; *) [ "$out" = "NEMI_VIDEO_MOCAP=ON" ];; esac
done
rm -rf $d
