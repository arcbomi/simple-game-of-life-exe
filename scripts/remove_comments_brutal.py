#!/usr/bin/env python3
"""
Brutal comment remover: removes all //... and /*...*/ occurrences using regex.
This WILL remove comment-like text inside string literals. No backups.
"""
import sys,os,re
EXTS = ('.cpp','.c','.cc','.h','.hpp','.ipp','.inl')
pattern_single = re.compile(r'//.*')
pattern_block = re.compile(r'/\*.*?\*/', re.DOTALL)

def process(path):
    try:
        with open(path,'r',encoding='utf-8',errors='replace') as f:
            s=f.read()
    except Exception as e:
        print(f"[skip] {path}: {e}")
        return False
    s2 = pattern_block.sub('', s)
    s2 = pattern_single.sub('', s2)
    if s2!=s:
        with open(path,'w',encoding='utf-8',errors='replace') as f:
            f.write(s2)
        print(f"[updated] {path}")
        return True
    else:
        print(f"[unchanged] {path}")
        return False

count=0
root='.'
for dirpath,dirs,files in os.walk(root):
    if '.git' in dirpath.split(os.sep) or 'build' in dirpath.split(os.sep):
        continue
    for fn in files:
        if fn.lower().endswith(EXTS):
            p=os.path.join(dirpath,fn)
            if process(p): count+=1
print('Done. updated',count,'files')
