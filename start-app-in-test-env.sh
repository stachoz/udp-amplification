#!/bin/bash

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$PROJECT_ROOT/cmake-build-debug"

echo "--- Starting Vulnerable Services ---"
docker compose -f "$PROJECT_ROOT/docker/docker-compose.yml" up -d

echo "--- Building ddos application ---"
cmake --build "$BUILD_DIR" --target ddos -- -j 4

if [ $? -eq 0 ]; then
    echo "--- Build Successful ---"
    echo "--- Running ddos executable ---"
    "$BUILD_DIR/ddos" -s 172.19.0.2 -e 172.19.0.6
else
    echo "--- Build Failed ---"
    exit 1
fi