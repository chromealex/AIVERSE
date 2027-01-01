import sys,struct,zlib
s=open(sys.argv[1],'rb').read(); v=struct.unpack_from('<I',s,23)[0]
W=v>=7500
print(sys.argv[1],len(s),v, s[:21]==b'Kaydara FBX Binary  \0'); i=0
if s[:18]!=b'Kaydara FBX Binary': sys.exit()
import re
# packed lists: type, count, 1, size
for m in re.finditer(rb'[bcilfd](.{4})\x01\0\0\0(.{4})\x78',s,re.S):
    n,=struct.unpack('<I',m[1]); z,=struct.unpack('<I',m[2]); a=m.end()-1
    d=zlib.decompressobj()
    try:
        o=d.decompress(s[a:a+z]); r=(len(o),d.eof,len(d.unused_data))
    except Exception as e: r=str(e)
    k={'b':1,'c':1,'i':4,'l':8,'f':4,'d':8}[chr(s[m.start()])]
    if r!=(n*k,True,0): print('  at',m.start(),chr(s[m.start()]),n,n*k,'z',z,'left',len(s)-a,r)
