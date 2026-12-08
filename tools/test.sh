#!/usr/bin/env bash
# Unit tests for the logic that needs no camera: the toggle rule in jni/display.h and the C1 watcher rules in
# jni/watch.h. Host C compiler only.
set -euo pipefail
cd "$(dirname "$0")/.."
rm -rf out/test && mkdir -p out/test
"${CC:-cc}" -std=c11 -Wall -Werror -o out/test/display_test test/display_test.c
out/test/display_test
"${CC:-cc}" -std=c11 -Wall -Werror -o out/test/watch_test test/watch_test.c
out/test/watch_test
