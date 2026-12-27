import sys
# mkl.py base.fm2 startframe lagfile out.fm2 [tail idle lines] : write inputs from record frame N, repeating a line after each slow frame
base,st,lf,out=sys.argv[1],int(sys.argv[2]),sys.argv[3],sys.argv[4]; tail=int(sys.argv[5]) if len(sys.argv)>5 else 300
L=open(base).read().replace('\r','').split('\n'); h=[l for l in L if not l.startswith('|') and l]; b=[l for l in L if l.startswith('|')]
C='RLDUTSBA'; f=lambda x:''.join(C[i] if x>>i&1 else '.' for i in range(8))
o=b[:st+1]; n=0
for l in open(lf):
    a,p2,g=l.split(); a=int(a,16);p2=int(p2,16)
    assert (a&3)!=3 and (a&12)!=12 and (p2&3)!=3 and (p2&12)!=12
    t=b[0].split('|'); r='|0|'+f(a)+'|'+f(p2)+'||' ; o.append(r)
    if g=='1': o.append(r); n+=1
o+=['|0|........|........||']*tail
open(out,'w',newline='\n').write('\n'.join(h+o)+'\n'); print('lines',len(o),'slow frames',n)
