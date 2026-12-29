import sys,struct
s=open(sys.argv[1],'rb').read(); v=struct.unpack_from('<I',s,23)[0]; W=v>=7500; h=24 if W else 12
def go(at,end,d,path):
    i=0
    while at<end:
        e,n,l=struct.unpack_from('<QQQ' if W else '<III',s,at); nl=s[at+h]; name=s[at+h+1:at+h+1+nl]
        if e==0 and nl==0: return at+h+1
        k=at+h+1+nl+l
        r=k
        if not name.isalnum() and not name in (b'',) : print('NAME',path,name,at)
        if k<e and e<=len(s): r=go(k,e,d+1,path+[name]) 
        if r!=e: print('MIS',path,name,'depth',d,'at',at,'end',e,'reached',r)
        at=r;i+=1
    return at
print(sys.argv[1])
go(27,len(s)-180,0,[])
