#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
umask 077
cd "$(dirname "$(realpath -- "$0")")/../.."
if [[ $# -ne 1 || "$1" != /* ]]; then
    printf 'Usage: %s /absolute/path/to/new-install\n' "$0" >&2
    exit 2
fi
dest=${1%/}
if [[ -z "$dest" || -e "$dest" || -L "$dest" ]]; then
    printf '%s\n' 'Choose a new installation directory.' >&2
    exit 1
fi

source_dir=build/native
for part in TuxBloxLauncher studio-mcp compat/main; do
    if [[ ! -x "$source_dir/$part" ]]; then
        printf 'Missing built component %s\n' "$part" >&2
        exit 1
    fi
done

mkdir -m 700 -- "$dest"
cp -a -- "$source_dir"/{TuxBloxLauncher,studio-mcp,compat} "$dest/"
install -m 644 LICENSE "$dest/LICENSE"
install -m 755 tools/private/diagnostics.py "$dest/tuxblox-diagnostics"
mkdir -m 700 -- "$dest/runtime" "$dest/logs"
: > "$dest/.tuxblox-staging"
"$dest/TuxBloxLauncher" --version
"$dest/compat/main" --version
"$dest/studio-mcp" --version
