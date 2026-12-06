#!/bin/bash
# Run from the root of a checkout, with PY set to a Python 3.10 or 3.12 interpreter with PyYAML (the vendored tree-sitter
# has no build for 3.11). Runs the unit tests beside the Python tools: tools/naming_coverage/tests and
# tools/data_coverage/tests. Each suite runs even when another fails, so one run shows every broken suite.
set -u
: "${PY:?set PY to a Python 3.10 or 3.12 interpreter with PyYAML}"
failures=0
for suite in tools/naming_coverage/tests tools/data_coverage/tests; do
    if "$PY" -m unittest discover -s "$suite" -t .; then
        echo "ok   $suite"
    else
        echo "FAIL $suite"
        failures=$((failures + 1))
    fi
done
[ "$failures" -eq 0 ] && echo "all python unit tests passed"
[ "$failures" -eq 0 ]
