import os
matches=set()
for root,dirs,files in os.walk('.'):
    if '.git' in root.split(os.sep) or 'build' in root.split(os.sep):
        continue
    for f in files:
        if f.endswith(('.cpp','.c','.cc','.h','.hpp','.ipp','.inl')):
            p=os.path.join(root,f)
            try:
                with open(p,'r',encoding='utf-8',errors='replace') as fh:
                    for ln in fh:
                        if '//' in ln:
                            matches.add(p)
                            break
            except Exception:
                pass
for m in sorted(matches):
    print(m)
