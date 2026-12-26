#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 code/verify.py
echo "RUN OK"
