NEMI_TRACE=1 ./t $1 $(($1+1)) 2>&1 >/dev/null | awk '/^create texture/&&!c[$0]++{} {print}' > all.txt; python3 - <<'P'
L=open('all.txt').read().split('\n'); 
h=L[0]; k=[i for i in range(1,len(L)) if L[i]==h][0]; a=L[:k]; b=L[k:]
i=0
while i<min(len(a),len(b)) and a[i]==b[i]: i+=1
print(i,len(a),len(b)); print('\n'.join(a[max(0,i-6):i+3])); print('--'); print('\n'.join(b[max(0,i-1):i+3]))
P
