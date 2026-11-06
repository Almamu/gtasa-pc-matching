#!/usr/bin/env bash
# Runs a command once one of the build slots is free, as the runners share 8 GB and a full assemble takes about 2.6 GB of it.
# The first slot is the lock pipelines used when there was only the one.
set -u
LOCKS=(/tmp/gtasa-build.lock /tmp/gtasa-build-2.lock)
BUSY=75

while true; do
    for lock in "${LOCKS[@]}"; do
        flock -n -E "$BUSY" "$lock" "$@"
        result=$?
        if [ "$result" != "$BUSY" ]; then
            exit "$result"
        fi
    done
    sleep 5
done
