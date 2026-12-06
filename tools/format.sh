#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# Copyright (c) the onvif-reference-emulator contributors
#
# Format all C++ sources tracked by git with the project's .clang-format.
#
#   tools/format.sh           rewrite files in place
#   tools/format.sh --check   only report badly formatted files (used by CI)
#
# Uses `clang-format` from PATH, or the binary named in $CLANG_FORMAT.
# The required version is pinned in tools/requirements-dev.txt.

set -euo pipefail

cd "$(git rev-parse --show-toplevel)"

clang_format="${CLANG_FORMAT:-clang-format}"
if ! command -v "$clang_format" >/dev/null 2>&1; then
    echo "error: '$clang_format' not found." >&2
    echo "Install it with: python3 -m pip install --user -r tools/requirements-dev.txt" >&2
    exit 1
fi

required="$(sed -n 's/^clang-format==//p' tools/requirements-dev.txt)"
actual="$("$clang_format" --version | grep -oE '[0-9]+\.[0-9]+\.[0-9]+' | head -n 1)"
if [[ "$actual" != "$required" ]]; then
    echo "warning: clang-format $actual found, but the project pins $required;" \
         "results may differ from CI." >&2
fi

# Tracked files plus new files not added to git yet; ignored files are skipped.
mapfile -t files < <(git ls-files --cached --others --exclude-standard '*.cpp' '*.hpp' '*.hpp.in')

if [[ "${1:-}" == "--check" ]]; then
    "$clang_format" --dry-run --Werror "${files[@]}"
    echo "All ${#files[@]} files are correctly formatted."
else
    "$clang_format" -i "${files[@]}"
    echo "Formatted ${#files[@]} files."
fi
