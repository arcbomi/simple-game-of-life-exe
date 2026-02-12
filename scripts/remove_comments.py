#!/usr/bin/env python3
"""
remove_comments.py

Recursively remove C/C++ comments (// line and /* block */) from .cpp and .h files
while preserving string literals, character literals and raw string literals. By default
it edits files in-place and creates a .bak backup. Use --dry-run to preview changes.

Usage:
    python scripts/remove_comments.py [path] [--exts ".cpp,.h"] [--dry-run] [--no-backup]

Notes:
- This script attempts to preserve line breaks for block comments so line numbering remains useful.
- Raw string literals (R"delim(...)delim") are supported.
"""
from __future__ import annotations
import argparse
import os
import sys
from pathlib import Path


def remove_comments_from_text(src: str) -> str:
    """Remove C/C++ comments from src and return cleaned text.

    Keeps string literals (single and double quoted), char literals, and raw string literals intact.
    For block comments (/* */) we preserve any newlines inside the comment to keep line numbers.
    For line comments (//) we remove up to the end of line but keep the newline.
    """
    i = 0
    n = len(src)
    out_chars = []
    STATE_NORMAL = 0
    STATE_SL_COMMENT = 1
    STATE_ML_COMMENT = 2
    STATE_STRING = 3
    STATE_CHAR = 4
    STATE_RAWSTRING = 5

    state = STATE_NORMAL
    string_quote = ''
    raw_delim = ''
    raw_close = ''

    while i < n:
        ch = src[i]

        if state == STATE_NORMAL:
            if ch == '/':
                # Potential comment
                if i + 1 < n:
                    nxt = src[i+1]
                    if nxt == '/':
                        state = STATE_SL_COMMENT
                        i += 2
                        continue
                    elif nxt == '*':
                        state = STATE_ML_COMMENT
                        i += 2
                        # For block comment, we will preserve newlines but skip other chars
                        continue
                    else:
                        out_chars.append(ch)
                        i += 1
                        continue
                else:
                    out_chars.append(ch)
                    i += 1
                    continue
            elif ch == '"' or ch == "'":
                # Start of string or char literal
                if ch == '"':
                    state = STATE_STRING
                    string_quote = '"'
                else:
                    state = STATE_CHAR
                    string_quote = "'"
                out_chars.append(ch)
                i += 1
                continue
            elif ch == 'R':
                # Potential raw string literal: R"delim(... )delim"
                if i + 1 < n and src[i+1] == '"':
                    # Find '(' after the opening quote to capture the delimiter
                    j = i + 2
                    while j < n and src[j] != '(':
                        j += 1
                    if j < n and src[j] == '(':
                        # delimiter is between i+2 and j
                        raw_delim = src[i+2:j]
                        raw_close = ')' + raw_delim + '"'
                        state = STATE_RAWSTRING
                        # copy the leading R"delim(
                        out_chars.extend(src[i:j+1])
                        i = j + 1
                        continue
                    else:
                        # not a raw string, just copy 'R'
                        out_chars.append(ch)
                        i += 1
                        continue
                else:
                    out_chars.append(ch)
                    i += 1
                    continue
            else:
                out_chars.append(ch)
                i += 1
                continue

        elif state == STATE_SL_COMMENT:
            # Skip until end of line, then emit the newline and go back to normal
            if ch == '\n':
                out_chars.append(ch)
                state = STATE_NORMAL
            i += 1
            continue

        elif state == STATE_ML_COMMENT:
            # Skip until closing */. Preserve newlines
            if ch == '*' and (i + 1) < n and src[i+1] == '/':
                i += 2
                state = STATE_NORMAL
                continue
            else:
                if ch == '\n':
                    out_chars.append('\n')
                # else drop the char (replace with nothing)
                i += 1
                continue

        elif state == STATE_STRING or state == STATE_CHAR:
            out_chars.append(ch)
            if ch == '\\':
                # Escape sequence, copy next char too to avoid ending prematurely
                if i + 1 < n:
                    out_chars.append(src[i+1])
                    i += 2
                    continue
                else:
                    i += 1
                    continue
            elif ch == string_quote:
                state = STATE_NORMAL
                string_quote = ''
                i += 1
                continue
            else:
                i += 1
                continue

        elif state == STATE_RAWSTRING:
            # Copy until we encounter the raw_close sequence
            if src.startswith(raw_close, i):
                # copy raw_close and return to normal
                out_chars.extend(raw_close)
                i += len(raw_close)
                state = STATE_NORMAL
                raw_delim = ''
                raw_close = ''
                continue
            else:
                # copy char as-is (raw strings can contain anything including newlines)
                out_chars.append(ch)
                i += 1
                continue

    return ''.join(out_chars)


def process_file(path: Path, inplace: bool = True, backup: bool = True) -> bool:
    text = path.read_text(encoding='utf-8', errors='replace')
    new_text = remove_comments_from_text(text)
    if new_text == text:
        return False
    if inplace:
        if backup:
            bak = path.with_suffix(path.suffix + '.bak')
            bak.write_text(text, encoding='utf-8')
        path.write_text(new_text, encoding='utf-8')
    return True


def find_files(root: Path, exts: list[str]) -> list[Path]:
    res = []
    for p in root.rglob('*'):
        if p.is_file() and p.suffix in exts:
            # skip build/ directories
            if any(part.lower() in ('build', 'bin', 'out') for part in p.parts):
                continue
            res.append(p)
    return res


def main(argv=None):
    parser = argparse.ArgumentParser(description='Remove C/C++ comments from .cpp/.h files')
    parser.add_argument('path', nargs='?', default='.', help='Root directory to process')
    parser.add_argument('--exts', default='.cpp,.h', help='Comma-separated extensions to process')
    parser.add_argument('--dry-run', action='store_true', help='Do not modify files; just list files that would change')
    parser.add_argument('--no-backup', action='store_true', help='Do not keep .bak backups')
    args = parser.parse_args(argv)

    root = Path(args.path).resolve()
    exts = [e if e.startswith('.') else '.' + e for e in args.exts.split(',')]
    files = find_files(root, exts)
    changed = []
    for f in files:
        try:
            modified = process_file(f, inplace=not args.dry_run, backup=not args.no_backup)
            if modified:
                changed.append(str(f))
                print(('DRY ' if args.dry_run else 'MODIFIED') + ': ' + str(f))
        except Exception as e:
            print('ERROR processing', f, e)
    print('Files changed:', len(changed))
    return 0


if __name__ == '__main__':
    sys.exit(main())
