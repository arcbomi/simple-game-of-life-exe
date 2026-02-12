#!/usr/bin/env python3
"""
Simple script to remove C/C++ comments from .cpp and .h files recursively.
Overwrites files in place (no backups). Use git to manage history/backups.

Usage: python scripts/remove_comments.py [root_dir]
If root_dir is omitted, current directory is used.
"""
import sys
import os

EXTS = ('.cpp', '.h', '.hpp', '.c', '.cc')


def strip_comments(src: str) -> str:
    """Remove // and /* */ comments from source code while preserving
    string and character literals. Newlines inside block comments are
    preserved so line numbers remain aligned."""
    n = len(src)
    i = 0
    out = []
    state = 'NORMAL'
    # states: NORMAL, SLASH, SINGLE, MULTI, DQUOTE, SQUOTE
    while i < n:
        ch = src[i]
        if state == 'NORMAL':
            if ch == '/':
                # lookahead
                if i + 1 < n:
                    nxt = src[i+1]
                    if nxt == '/':
                        i += 2
                        state = 'SINGLE'
                        continue
                    elif nxt == '*':
                        i += 2
                        state = 'MULTI'
                        # count newlines inside to preserve them
                        nl_count = 0
                        while i < n:
                            if src[i] == '\n':
                                nl_count += 1
                                i += 1
                            elif i+1 < n and src[i] == '*' and src[i+1] == '/':
                                i += 2
                                break
                            else:
                                i += 1
                        # preserve newlines
                        out.append('\n' * nl_count)
                        state = 'NORMAL'
                        continue
                    else:
                        out.append(ch)
                        i += 1
                        continue
                else:
                    out.append(ch)
                    i += 1
                    continue
            elif ch == '"':
                out.append(ch)
                i += 1
                state = 'DQUOTE'
                continue
            elif ch == "'":
                out.append(ch)
                i += 1
                state = 'SQUOTE'
                continue
            else:
                out.append(ch)
                i += 1
                continue
        elif state == 'SINGLE':
            # skip until end of line
            if ch == '\n':
                out.append(ch)
                state = 'NORMAL'
            i += 1
            continue
        elif state == 'MULTI':
            # shouldn't reach here because MULTI is handled inline, but keep guard
            if i+1 < n and ch == '*' and src[i+1] == '/':
                i += 2
                state = 'NORMAL'
            else:
                out.append(ch)
                i += 1
            continue
        elif state == 'DQUOTE':
            out.append(ch)
            if ch == '\\':
                # escape, copy next char as well
                if i+1 < n:
                    out.append(src[i+1])
                    i += 2
                else:
                    i += 1
            elif ch == '"':
                i += 1
                state = 'NORMAL'
            else:
                i += 1
            continue
        elif state == 'SQUOTE':
            out.append(ch)
            if ch == '\\':
                if i+1 < n:
                    out.append(src[i+1])
                    i += 2
                else:
                    i += 1
            elif ch == "'":
                i += 1
                state = 'NORMAL'
            else:
                i += 1
            continue
        else:
            # unknown state, copy char
            out.append(ch)
            i += 1
    return ''.join(out)


def process_file(path: str) -> bool:
    try:
        with open(path, 'r', encoding='utf-8', errors='replace') as f:
            src = f.read()
    except Exception as e:
        print(f"[skip] {path} (read error: {e})")
        return False
    new = strip_comments(src)
    if new != src:
        try:
            with open(path, 'w', encoding='utf-8', errors='replace') as f:
                f.write(new)
            print(f"[updated] {path}")
            return True
        except Exception as e:
            print(f"[error] {path} (write error: {e})")
            return False
    else:
        print(f"[unchanged] {path}")
        return False


def main(root: str):
    count = 0
    for dirpath, dirnames, filenames in os.walk(root):
        # skip .git and build directories
        if '.git' in dirpath.split(os.sep):
            continue
        if 'build' in dirpath.split(os.sep):
            continue
        for fn in filenames:
            if fn.lower().endswith(EXTS):
                full = os.path.join(dirpath, fn)
                if process_file(full):
                    count += 1
    print(f"Done. Files updated: {count}")


if __name__ == '__main__':
    root = sys.argv[1] if len(sys.argv) > 1 else '.'
    print("Removing C/C++ comments in-place (no backups). Use git to track changes.)")
    main(root)
