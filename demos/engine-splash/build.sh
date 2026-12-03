#!/usr/bin/env bash
set -eu
out="${1:?pass an external output directory}"
mkdir -p "$out"
em++ -std=c++20 -Oz -fexceptions -I. engine/core/Fixed.cpp engine/data/Json.cpp \
  engine/splash/SplashData.cpp demos/engine-splash/main.cpp --no-entry -sENVIRONMENT=web -o "$out/index.js"
cp demos/engine-splash/index.html engine/assets/branding/splash_engine.png "$out/"
