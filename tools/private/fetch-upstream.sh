#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$(realpath -- "$0")")/../.."
git fetch --prune upstream
git log --oneline HEAD..upstream/main
