"""Which functions read each .rodata pool offset (lfs/lfd, direct or through an addi base register).

  pool_use.py BASE_HEX OBJ...
Offsets are relative to BASE (the pool's first lbl_N_rodata_X address) or to an anonymous `...rodata.0`.  An offset
that no live function reads is a dead-code literal (retail's link stripped the reader): place it with a stub
listed in strip_allow.txt before the first function emitted after it.
"""
import subprocess,re,sys,collections
BASE=int(sys.argv[1],16); objs=sys.argv[2:]
use=collections.defaultdict(set)
for o in objs:
    out=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    for fm in re.finditer(r'<(\w+)>:\n(.*?)(?=\n\n|\Z)',out,re.S):
        fn=fm.group(1); base={}; pend=None
        for l in fm.group(2).splitlines():
            r=re.search(r'R_PPC_\w+\s+(lbl_\d+_rodata_[0-9A-F]+|\.\.\.rodata\.0|@\d+)(\+0x[0-9a-f]+)?',l)
            if 'R_PPC' in l:
                if r and pend:
                    s=r.group(1); off=(int(s.split('_')[-1],16)-BASE) if s.startswith('lbl') else (0 if s=='...rodata.0' else None)
                    if off is None: continue
                    off+=int(r.group(2),16) if r.group(2) else 0
                    op,args=pend
                    if op=='addi': base[args.split(',')[0]]=off
                    elif op in('lfs','lfd'): use[off].add(fn)
                continue
            m=re.match(r'\s*[0-9a-f]+:\s+(\S+)\s+(.*)',l)
            if not m: continue
            op,args=m.groups(); pend=(op,args)
            mm=re.match(r'(f\d+),(-?\d+)\((r\d+)\)',args)
            if op in('lfs','lfd') and mm and mm.group(3) in base: use[base[mm.group(3)]+int(mm.group(2))].add(fn)
            d=args.split(',')[0]
            if op not in('lfs','lfd','stfs','stfd','stw','stb','sth','cmpw','cmplw','cmpwi','cmplwi') and d in base and op!='addi': base.pop(d,None)
for k in sorted(use): print('0x%X'%k, ' '.join(sorted(use[k])))
