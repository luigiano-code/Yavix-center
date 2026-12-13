#!/bin/bash

while true; do
    ./game &
    PID=$!

    sleep 0.1

    kill "$PID" 2>/dev/null
    wait "$PID" 2>/dev/null
done
