#!/bin/bash

echo "[Start] Uruchamianie ofiary Memcached..."
docker run -d \
  --name memcached_victim \
  --network host \
  memcached:1.5.6 \
  -u root -p 11211 -U 11211 -vv