import re,collections
d=collections.defaultdict(list)
for k in range(1,5):
    for l in open(f'r{k}.txt'):
        m=re.search(r'/(\w+)\.json\s+particles\s+(\d+) old\s+([\d.]+) new\s+([\d.]+)',l)
        if m and int(m[2]): d[m[1],int(m[2])].append((float(m[3]),float(m[4])))
for (n,c),v in d.items():
    o=min(a for a,_ in v); w=min(b for _,b in v); print(f'{n:16}{c:6} best {o:6.1f} {w:6.1f} {w/o:.2f}')
