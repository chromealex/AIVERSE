import json,subprocess
class Srv:
    def __init__(s,b,proj,eng="@OLD@"):
        s.p=subprocess.Popen([b,"--engine",eng,"--no-editor","--port","0"],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True,bufsize=1); s.i=0
        s.rpc("initialize",{"protocolVersion":"2024-11-05","capabilities":{},"clientInfo":{"name":"t","version":"1"}}); s.call("open_game",{"game":str(proj)})
    def rpc(s,m,p):
        s.i+=1; s.p.stdin.write(json.dumps({"jsonrpc":"2.0","id":s.i,"method":m,"params":p})+"\n"); s.p.stdin.flush()
        while 1:
            l=s.p.stdout.readline()
            if not l: raise RuntimeError("server died")
            if l.startswith("{"):
                r=json.loads(l)
                if r.get("id")==s.i: return r
    def call(s,t,a):
        r=s.rpc("tools/call",{"name":t,"arguments":a})
        r=r.get("result") or {"content":[{"text":json.dumps(r)}],"isError":True}
        try: return bool(r.get("isError")),(json.loads(r["content"][0]["text"]) if "text" in r["content"][0] else r["content"])
        except ValueError: return bool(r.get("isError")),r["content"][0]["text"]
    def end(s): s.p.stdin.close(); return s.p.wait(20)
