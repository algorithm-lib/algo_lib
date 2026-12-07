#!/bin/bash
set -e
clang-format -i $(find . -type f \( -name "*.cpp" -o -name "*.hpp" \) -not -path "./build/*")
