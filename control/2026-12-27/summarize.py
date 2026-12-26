"""Summarise raw solver output. Usage: python3 summarize.py raw0.txt raw1.txt"""
import collections,sys
G=collections.defaultdict(list);T={}
for f in sys.argv[1:]:
    for l in open(f):
        p=l.split()
        if p[0]=='CTRL':G[p[1]].append((float(p[4]),float(p[5])))
        if p[0]=='TGT':T[p[1],p[2]]=float(p[3])
print('Recovery of known German plaintexts (solved = at least 95 % of letters correct)')
for k,v in G.items():print(f"  {k:14} {sum(a>=.95 for _,a in v):3}/{len(v):3}   lowest accuracy {min(a for _,a in v):.3f}   lowest score {min(s for s,_ in v):.3f}")
print('\nBest scores on the cryptogram (mean log10 quadgram probability)')
print(f"  {'':14} {'block order':>11} {'interleaved':>11} {'reversed':>9}   8 shuffles")
for m in dict.fromkeys(m for _,m in T):
    sh=[T[f'shuf{i}',m] for i in range(8)];g=lambda n:f'{T[n,m]:.3f}' if (n,m) in T else '-'
    print(f"  {m:14} {g('crypt'):>11} {g('interleaved'):>11} {g('reversed'):>9}   {min(sh):.3f} .. {max(sh):.3f}")
