#!/usr/bin/env bash

CONFIG="${1:-release}"

case "$CONFIG" in
    release)
        ENGINE="./bin/giorgix"
        ;;
    debug|sanitize)
        ENGINE="./bin/$CONFIG/giorgix"
        ;;
    *)
        echo "Usage: $0 [debug|release|sanitize]" >&2
        exit 1
        ;;
esac

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ ! -x "$SCRIPT_DIR/$ENGINE" ]]; then
    echo "Engine not found: $ENGINE" >&2
    echo "Run 'make CONFIG=$CONFIG' first." >&2
    exit 1
fi

exec xboard -soundProgram "" \
    -fcp "bash -c '$ENGINE > >(tee /dev/tty) 2> >(tee /dev/tty >&2)'" \
    -fd "$SCRIPT_DIR"
