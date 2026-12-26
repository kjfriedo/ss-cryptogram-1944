"""Download the training books from Project Gutenberg and write model.bin (log10 quadgrams, letter frequencies).
Usage: python3 build_model.py WORKDIR   (needs numpy)"""
import os,re,sys,time,urllib.request
import numpy as np
D=os.path.join(sys.argv[1],'')
os.makedirs(D,exist_ok=True)
BOOKS='7205 22367 34811 5323 6698 6343 12108 2407 2408 19755'.split()
for i in BOOKS:
    if not os.path.exists(D+i+'.txt'):
        urllib.request.urlretrieve(f'https://www.gutenberg.org/cache/epub/{i}/pg{i}.txt',D+i+'.txt'); time.sleep(2)
def norm(s):
    s=s.lower()
    for a,b in zip('äöüß',('ae','oe','ue','ss')): s=s.replace(a,b)
    return re.sub('[^a-z]','',s)
def book(i):
    s=open(D+i+'.txt',encoding='utf-8').read()
    a=re.search(r'\*\*\* ?START.*?\n',s).end();b=s.index('*** END') if '*** END' in s else len(s)
    return s[a:b]
tr=''.join(norm(book(i)) for i in BOOKS)
a=np.frombuffer(tr.encode(),np.uint8).astype(np.int64)-97
q=np.bincount(a[:-3]*17576+a[1:-2]*676+a[2:-1]*26+a[3:],minlength=26**4).astype(float)
f=(np.bincount(a,minlength=26)+1)/len(a)
np.log10((q+.05)/(q.sum()+.05*26**4)).astype(np.float32).tofile(D+'model.bin')
open(D+'model.bin','ab').write(f.astype(np.float64).tobytes())
print('training letters',len(tr))
