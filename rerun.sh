#!/bin/bash
set -e
ctest --test-dir build --rerun-failed --output-on-failure
