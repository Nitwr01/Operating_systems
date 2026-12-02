#!/bin/bash
# Assignment - Practice: Create and Manage a Linux Process
echo "Starting process..."

# TODO 1: Start sleep 60 in the background
sleep 60 &

# TODO 2: Store the process PID using $!
PID=$!

echo "Process PID: $PID"

# TODO 3: Check whether the process is running
if ps -p "$PID" > /dev/null; then
    echo "Process $PID is running."
    ps -p "$PID" -o pid,stat,cmd
else
    echo "Process $PID is NOT running."
fi

# TODO 4: Stop the process using kill -TERM
echo "Stopping process $PID with SIGTERM..."
kill -TERM "$PID"

sleep 1

# TODO 5: Check whether the process has stopped
if ps -p "$PID" > /dev/null; then
    echo "Process $PID is still running."
else
    echo "Process $PID has been stopped successfully."
fi
