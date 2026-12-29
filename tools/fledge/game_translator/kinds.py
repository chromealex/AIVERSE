import tast as m,collections,re
t=m.Tree();c=collections.Counter();un=collections.Counter();calls=collections.Counter();cast=collections.Counter();std=collections.Counter();ty=collections.Counter()
seen=set()
for top in t.tops:
    if "engine/game/" not in t.file(top): continue
    for n in m.walk(top):
        k=n.get("kind")
        if not k: continue
        c[k]+=1
        if k in("UnaryOperator","BinaryOperator","CompoundAssignOperator"): un[n.get("opcode")]+=1
        if k.endswith("CastExpr") : cast[k+":"+str(n.get("castKind"))]+=1
        if k in("DeclRefExpr",) and n.get("ref") and n["ref"][1]=="FunctionDecl" and n["ref"][0] not in t.decl: std[n["ref"][2]]+=1
        if k=="MemberExpr" and n.get("referencedMemberDecl") not in t.decl:
            b=m.kids(n); 
            q=(b[0].get("type") or ("",))
            q=re.sub(r"^const ","",(q[1] or q[0])) if b else "?"
            q=re.sub(r"<.*","",q); std[q+"."+n.get("name","").lstrip("->.")]+=1
        if k in("VarDecl","FieldDecl"): 
            x=n["type"][1] or n["type"][0]; ty[re.sub(r"<.*","<>",x)]+=1
for x in (c,un,cast,std): print(" ".join(f"{a}:{b}" for a,b in x.most_common(230)));print()
print(" ".join(f"{a}:{b}" for a,b in ty.most_common(120)))
