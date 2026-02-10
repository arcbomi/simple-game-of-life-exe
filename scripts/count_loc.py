#!/usr/bin/env python3
"""Count non-empty, non-comment lines in C/C++ source files under given directories.

Usage: python scripts/count_loc.py [--dirs src include] [--ext .c .cpp .h .hpp]

By default scans `src` and `include` under the repository root.
Handles // line comments and /* ... */ block comments. Keeps code that shares a
line with a trailing comment (counts that line).
"""
import argparse
import os
import sys
from pathlib import Path

CPP_EXTS = {'.c', '.cc', '.cpp', '.cxx', '.h', '.hh', '.hpp', '.hxx'}


def strip_comments(text: str) -> str:
    """Return text with C/C++ comments removed but preserving newlines.
    Implements a small state machine that respects string and char literals so
    that comment markers inside quotes are ignored.
    """
    out = []
    i = 0
    n = len(text)
    state = 'NORMAL'  # NORMAL, LINE_COMMENT, BLOCK_COMMENT, STRING, CHAR
    string_delim = None
    while i < n:
        ch = text[i]
        nxt = text[i+1] if i+1 < n else ''
        if state == 'NORMAL':
            if ch == '/' and nxt == '/':
                state = 'LINE_COMMENT'
                i += 2
                continue
            elif ch == '/' and nxt == '*':
                state = 'BLOCK_COMMENT'
                i += 2
                continue
            elif ch == '"' or ch == "'":
                state = 'STRING'
                string_delim = ch
                out.append(ch)
                i += 1
                continue
            else:
                out.append(ch)
                i += 1
                continue
        elif state == 'LINE_COMMENT':
            # skip until newline (but keep the newline)
            if ch == '\n':
                out.append(ch)
                state = 'NORMAL'
            i += 1
            continue
        elif state == 'BLOCK_COMMENT':
            # skip until */
            if ch == '*' and nxt == '/':
                state = 'NORMAL'
                i += 2
            else:
                # preserve newlines inside block comments so line numbers remain
                if ch == '\n':
                    out.append(ch)
                i += 1
            continue
        elif state == 'STRING':
            out.append(ch)
            if ch == '\\':
                # escape next char (if any)
                if i+1 < n:
                    out.append(text[i+1])
                    i += 2
                    continue
                else:
                    i += 1
                    continue
            elif ch == string_delim:
                state = 'NORMAL'
                string_delim = None
            i += 1
            continue
    return ''.join(out)


def count_code_lines(path: Path) -> int:
    try:
        text = path.read_text(encoding='utf-8', errors='ignore')
    except Exception as e:
        print(f"Warning: failed to read {path}: {e}", file=sys.stderr)
        return 0
    stripped = strip_comments(text)
    lines = stripped.splitlines()
    cnt = 0
    for ln in lines:
        if ln.strip():
            cnt += 1
    return cnt


def find_files(dirs, exts):
    for d in dirs:
        p = Path(d)
        if not p.exists():
            continue
        for root, _, files in os.walk(p):
            for fn in files:
                fext = Path(fn).suffix.lower()
                if exts and fext not in exts:
                    continue
                yield Path(root) / fn


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dirs', nargs='*', default=['src', 'include'], help='Directories to scan')
    ap.add_argument('--ext', nargs='*', default=list(CPP_EXTS), help='File extensions to include (with dot)')
    ap.add_argument('--quiet', action='store_true')
    args = ap.parse_args()

    exts = set(e.lower() for e in args.ext)
    files = list(find_files(args.dirs, exts))
    total = 0
    per_file = []
    for f in sorted(files):
        cnt = count_code_lines(f)
        per_file.append((f, cnt))
        total += cnt
    if not args.quiet:
        print(f"Scanned {len(per_file)} files in: {', '.join(args.dirs)}\n")
        for f, c in per_file:
            # try to print a path relative to cwd, fall back to absolute
            try:
                disp = f.relative_to(Path.cwd())
            except Exception:
                disp = f
            print(f"{disp}: {c}")
        print('\nTotal non-blank, non-comment lines: {}'.format(total))
    else:
        print(total)


if __name__ == '__main__':
    main()
