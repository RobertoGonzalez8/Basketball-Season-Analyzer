#!/bin/bash
set -e
cd "$(dirname "$0")"
em++ web-src/stats_engine.cpp -O2 --no-entry -s MODULARIZE=1 -s EXPORT_NAME=createStatsEngine -s 'EXPORTED_FUNCTIONS=["_points","_valid_shots","_ratio","_efg","_ts"]' -o docs/engine.js
