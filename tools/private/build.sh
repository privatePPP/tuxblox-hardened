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
        # Pango's offline build takes fontconfig 2.15.0 from its Meson subproject, which is not a submodule.
        fontconfig=shared/ui/submodules/pango/subprojects/fontconfig
        fontconfig_commit=72b9a48f57de6204d99ce1c217b5609ee92ece9b
        if [ "$(git -C "$fontconfig" rev-parse --verify --quiet HEAD 2>/dev/null)" != "$fontconfig_commit" ] ||
            [ "$(git -C "$fontconfig" rev-parse --show-toplevel)" != "$(realpath "$fontconfig")" ]; then
            git init --quiet "$fontconfig"
            git -C "$fontconfig" fetch --quiet --depth 1 \
                https://gitlab.freedesktop.org/fontconfig/fontconfig.git "$fontconfig_commit"
            git -C "$fontconfig" checkout --quiet --detach "$fontconfig_commit"
        fi
        export TUXBLOX_DONT_INCREMENT_BUILD=1
        make shared-state launcher studio-mcp compat
        ;;
    *)
        printf 'Usage: %s [--arch-check]\n' "$0" >&2
        exit 2
        ;;
esac
