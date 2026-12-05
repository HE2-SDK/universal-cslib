#!/usr/bin/env python3
# Rewrites schema aliases into nominal schema types, in place:
#
#   using X = structure<...>;   ->   struct X : simplerfl::nominal<structure<...>> {};
#
# (also enumeration<>, unionof<>, bitfield<>). Templated aliases are left alone.
# Usage: python3 tools/nominalize.py universal-cslib-reflection/src/ucsl-reflection/reflections/**/*.h
def conv(path):
    s=open(path).read(); out=[]; i=0; n=0
    pat=re.compile(r'(?m)^(\s*)using (\w+) = (structure|enumeration|unionof|bitfield)<')
    while True:
        m=pat.search(s,i)
        if not m: out.append(s[i:]); break
        # skip templated aliases
        prev=s[max(0,m.start()-200):m.start()].rstrip().split('\n')[-1]
        if prev.strip().startswith('template<'):
            out.append(s[i:m.end()]); i=m.end(); continue
        j=m.end(); d=1; inq=False
        while d>0:
            c=s[j]
            if c=='"': inq=not inq
            elif not inq and c=='<': d+=1
            elif not inq and c=='>': d-=1
            j+=1
        assert s[j]==';', (path, s[j-20:j+5])
        body=s[m.end()-len(m.group(3))-1:j]
        out.append(s[i:m.start()]+f"{m.group(1)}struct {m.group(2)} : simplerfl::nominal<{body}> {{}};")
        i=j+1; n+=1
    open(path,'w').write(''.join(out)); return n
for p in sys.argv[1:]: print(p.split('/')[-1], conv(p), "nodes")
