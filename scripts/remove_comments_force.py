#!/usr/bin/env python3
"""
More aggressive comment remover: overwrites .cpp/.h files in-place.
Preserves string and character literals. Keeps newlines inside block comments to preserve line numbers.
Use with care; no backups created.
"""
import sys, os
EXTS = ('.cpp', '.c', '.cc', '.h', '.hpp', '.ipp', '.inl')

def strip_comments(src: str) -> str:
    out = []
    i = 0
    n = len(src)
    state = 'NORMAL'  # NORMAL, SLASH, SINGLE, MULTI, DQUOTE, SQUOTE
    while i < n:
        ch = src[i]
        if state == 'NORMAL':
            if ch == '/':
                if i+1 < n:
                    nxt = src[i+1]
                    if nxt == '/':
                        i += 2
                        # skip until end of line
                        while i < n and src[i] != '\n':
                            i += 1
                        continue
                    elif nxt == '*':
                        i += 2
                        # preserve newlines
                        nl = 0
                        while i < n:
                            if src[i] == '\n':
                                nl += 1
                                i += 1
                            elif i+1 < n and src[i] == '*' and src[i+1] == '/':
                                i += 2
                                break
                            else:
                                i += 1
                        out.append('\n' * nl)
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
        elif state == 'DQUOTE':
            out.append(ch)
            if ch == '\\':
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
            # fallback
            out.append(ch)
            i += 1
    return ''.join(out)


def process_file(path):
    try:
        with open(path, 'r', encoding='utf-8', errors='replace') as f:
            src = f.read()
    except Exception as e:
        print(f"[skip] {path}: read error: {e}")
        return False
    new = strip_comments(src)
    if new != src:
        try:
            with open(path, 'w', encoding='utf-8', errors='replace') as f:
                f.write(new)
            print(f"[updated] {path}")
            return True
        except Exception as e:
            print(f"[error] {path}: write error: {e}")
            return False
    else:
        print(f"[unchanged] {path}")
        return False


def main(root):
    cnt = 0
    for dirpath, dirnames, filenames in os.walk(root):
        # skip .git and build
        if '.git' in dirpath.split(os.sep) or 'build' in dirpath.split(os.sep):
            continue
        for fn in filenames:
            if fn.lower().endswith(EXTS):
                full = os.path.join(dirpath, fn)
                if process_file(full):
                    cnt += 1
    print(f"Done. Files updated: {cnt}")

if __name__ == '__main__':
    root = sys.argv[1] if len(sys.argv) > 1 else '.'
    main(root)
