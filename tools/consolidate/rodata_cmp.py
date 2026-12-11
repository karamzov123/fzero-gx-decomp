"""Word diff of .rodata between a compiled object and the retail split object.

  rodata_cmp.py OBJ RETAIL_OBJ   (retail: build/GFZE01/<module>/obj/...)
"""
import sys,struct,difflib
sys.path.insert(0,'tools/consolidate');sys.path.insert(0,'tools')
import objsig
r=objsig.sig(sys.argv[2])['sections']['.rodata']; m=objsig.sig(sys.argv[1])['sections']['.rodata']
w=lambda b:['%08X'%struct.unpack('>I',b[i:i+4])[0] for i in range(0,len(b),4)]
a,b=w(r),w(m); print('retail 0x%X ours 0x%X'%(len(r),len(m)))
for op,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if op!='equal': print(op,'retail@0x%X'%(i1*4),a[i1:i2],'ours@0x%X'%(j1*4),b[j1:j2])
