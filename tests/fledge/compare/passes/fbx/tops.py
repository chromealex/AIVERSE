import sys,struct
s=open(sys.argv[1],'rb').read(); v=struct.unpack_from('<I',s,23)[0]; W=v>=7500; at=27; print(sys.argv[1],len(s),v,s[22])
while at<len(s):
    try: e,n,l=struct.unpack_from('<QQQ' if W else '<III',s,at)
    except: break
    k=24 if W else 12; nl=s[at+k]; print(at,e,n,l,s[at+k+1:at+k+1+nl][:30])
    if e<=at or e>len(s): break
    at=e
