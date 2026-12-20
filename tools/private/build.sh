#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$(realpath -- "$0")")/../.."

case "${1:-}" in
    --arch-check)
        make assets
        cmake -S launcher -B workspace/arch-launcher -DCMAKE_BUILD_TYPE=Debug \
            -DTUXBLOX_SYSTEM_LIBS=ON -DTUXBLOX_SYSTEM_UI=ON
        cmake --build workspace/arch-launcher --parallel "${JOBS:-4}"
        ctest --test-dir workspace/arch-launcher --output-on-failure
        cmake -S studio-mcp -B workspace/arch-mcp -DCMAKE_BUILD_TYPE=Debug
        cmake --build workspace/arch-mcp --parallel "${JOBS:-4}"
        ctest --test-dir workspace/arch-mcp --output-on-failure
        bash compat/tuxblox/tests/run-tests.sh
        ;;
    "")
        if ! command -v podman >/dev/null; then
            printf '%s\n' 'The full upstream toolchain requires Podman.' >&2
            exit 1
        fi
        podman info >/dev/null
        if [ -n "$(git status --porcelain)" ]; then
            printf '%s\n' 'Commit the source and configuration before building a release candidate.' >&2
            exit 1
        fi
        git submodule update --init --jobs "${JOBS:-4}" -- shared
        git submodule update --init --recursive --jobs "${JOBS:-4}" -- shared/ui
        export TUXBLOX_DONT_INCREMENT_BUILD=1
        make shared-state launcher studio-mcp compat
        ;;
    *)
        printf 'Usage: %s [--arch-check]\n' "$0" >&2
        exit 2
        ;;
esac
