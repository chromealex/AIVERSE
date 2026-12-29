# arguments that make sense for the operations of stage 131
import json,re,glob
def J(p): return json.loads(re.sub(r'(?m)(^|[\s,{\[}\]])//.*$',r'\1',open(p).read()))
E=json.loads(open('@WORK@/ovt.json').read())
def make(R,name,c,t):
    if not hasattr(c,'st'):
        c.st=1;c.nodes=[];c.edges=[];c.kinds=['street_2','path','highway_4','street_4','dirt_road','nokind','my'];c.fields=['heat'];c.points=['p1','heli'];c.ov=[];c.gar=[];c.tset='tilesets/desert.json';c.terr=['sand','x']
        try:
            m=J(t+'/'+c.maps[0]);n=m.get('roadNetwork') or {};c.nodes=[x['id'] for x in n.get('nodes',[])];c.edges=[x['id'] for x in n.get('edges',[])]
            c.gar=[i for i in range(len(m.get('entities',[])))]
            c.fields+=list(m.get('gridFields') or {})
        except Exception: pass
        try: 
            r=J(t+'/rules.json');c.fields+=list(r.get('fields') or {});c.kinds+=[k for k in (r.get('roadTypes') or {}) if k!='cellMeters']
        except Exception: pass
        for f in glob.glob(t+'/tilesets/*.json'):
            c.tset='tilesets/'+f.split('/')[-1];c.terr=[x['id'] for x in J(f)['terrains']]
    ch=R.choice;f=lambda a,b:round(R.uniform(a,b),ch([0,1,2,3]));P=lambda:[f(0,c.w),f(0,c.h)]
    edge=lambda:ch((c.edges or [1])+[len(c.edges)+k for k in range(1,5)]);node=lambda:ch((c.nodes or [1,2])+[len(c.nodes)+1,99])
    maybe=lambda d:{k:v for k,v in d.items() if R.random()<.4}
    if name=='road_add':
        cu=ch(['straight','straight','smooth','bezier','odd']);k=4 if cu=='bezier' else R.randint(2,4)
        pt=lambda:node() if R.random()<.25 else P()+([f(-6,6)] if R.random()<.3 else [])
        lane=lambda:{'edge':edge(),'dir':ch([1,-1]),'lanes':ch([0,1,[0,0],[0,1],[1,1]])}
        a={'points':[pt() for _ in range(k)],'type':ch(c.kinds),'curve':cu,**maybe({'snap':f(0,4),'reversed':True})}
        if R.random()<.15:a['fromLanes']=lane()
        if R.random()<.15:a['toLanes']=lane()
        return a
    if name=='road_node_set': return {'node':node(),**maybe({'x':f(0,c.w),'z':f(0,c.h),'y':f(-8,8)})}
    if name=='road_edge_set': return {'edge':edge(),**maybe({'type':ch(c.kinds),'c1':P()+([f(-5,5)] if R.random()<.5 else []),'c2':P(),'straight':R.random()<.3,'y1':f(-7,7),'y2':f(-7,7),'reversed':R.random()<.5,'bridge':ch([None,{'scheme':ch(['beam','movable-lift','odd']),'spans':R.randint(0,14),'open':f(0,1),'waterLevel':f(0,3)},{'material':'stone'}])})}
    if name in('road_stop_set','road_driveway_set'):
        a={'edge':edge(),**maybe({'side':ch([1,-1]),'length':f(4,30),'taper':f(1,15),'width':f(1,5),'shelter':False,'parking':True,'stall':f(2,7),'depth':f(1,9)})}
        if R.random()<.1:a['remove']=True
        a[ch(['at','point'])]=0;
        if 'at' in a:a['at']=f(0,1)
        if 'point' in a:a['point']=P()
        return a
    if name=='road_split': return {'edge':edge(),**({'at':P()} if R.random()<.5 else {'t':f(0,1)})}
    if name=='road_delete': return ch([{'edges':[edge()]},{'nodes':[node()]},{'edges':[edge(),edge()],'nodes':[node()]},{'all':True} if R.random()<.2 else {'edges':[]}])
    if name=='road_type_set': return {'id':ch(['my','street_2','cellMeters','x']),'type':ch([None,{'extends':ch(['street_2','path','nokind']),'surface':ch(['gravel','cobble','odd'])},{'extends':'street_4','median':ch([2,{'width':3}]),'speed':f(10,90)},5,3.5])}
    if name=='route_list' or name.endswith('_list') : return {}
    ent=lambda:ch((c.gar or [0])+c.ids+[200])
    if name=='route_set': return {'from':ent(),'to':ent(),**maybe({'points':[P() for _ in range(R.randint(2,5))],'lines':[[P() for _ in range(3)] for _ in range(R.randint(1,3))],'blockers':[ent()],'flying':R.random()<.5}),**({'points':[P(),{'at':P(),'offsets':[f(-2,2),1],'zone':R.randint(0,3),'slowdown':f(0,1)},P()]} if R.random()<.3 else {})}
    if name=='route_delete': return ch([{'index':R.randint(-1,3)},{'from':ent(),'to':ent()},{'all':True}])
    if name=='route_generate': return maybe({'maxDistance':f(3,60),'replace':True})
    if name=='screen_set': return ch([{'delete':True},maybe({'size':[f(1,40),f(0,30)],'center':P(),'bounds':[1,f(0,3),0,2],'smooth':f(-1,20)}),{'size':[f(5,40),f(5,30)]}])
    if name.startswith('field_'):
        i=ch(c.fields)
        if name=='field_get': return {'id':i,**maybe({'rect':[R.randint(-1,c.w),R.randint(-1,c.h),R.randint(0,70),R.randint(0,70)],'player':R.randint(-1,4)})}
        if name=='field_paint': return {'id':i,'x':R.randint(-2,c.w),'z':R.randint(-2,c.h),'radius':R.randint(-1,9),'value':f(-20,120),'mode':ch(['set','add','max','erase']),**maybe({'player':R.randint(0,4)}),**({'rect':[R.randint(-2,c.w),R.randint(-2,c.h),R.randint(-1,12),R.randint(-1,12)]} if R.random()<.3 else {})}
        d={'type':ch(['int','fixed','odd','int','fixed']),**maybe({'resolution':ch([1,2,4,8,3]),'default':f(0,3),'min':f(-9,0),'max':f(3,200),'perPlayer':R.random()<.5,'kernels':[{'type':ch(['decay','diffuse','flow','spread']),'period':ch([5,20,0]),'amount':f(0,3),'rate':.25,'chance':.1}],'effects':[{'type':ch(['damage','speed','blockMove','reveal','yield']),'above':1,'mul':.5,'perSecond':2,'resource':ch(c.res or ['g'])}],'values':ch(['0*9','5*%d'%(c.w*c.h),{'1':'3*%d'%(c.w*c.h)}]),'fill':[{'rect':[1,1,4,5],'value':f(0,9)},{'circle':[f(0,20),f(0,20),f(0,9)],'value':7,'mode':ch(['add','max','set'])}]})}
        if R.random()<.3:d.pop('type')
        return {'id':i,'field':d,**maybe({'target':ch(['map','map','rules']),'merge':True}),**({'delete':True} if R.random()<.1 else {})}
    if name=='tiles_init': return {'tileset':c.tset if R.random()<.9 else 'tilesets/no.json',**maybe({'fill':ch(c.terr),'fromTerrain':R.random()<.6})}
    if name=='tile_paint': return {'terrain':ch(c.terr+['no']),**({'rect':[R.randint(-2,c.w),R.randint(-2,c.h),R.randint(-2,c.w),R.randint(-2,c.h)]} if R.random()<.3 else {'x':R.randint(-1,c.w),'y':R.randint(-1,c.h),'radius':R.randint(-1,6)}),**({'tile':R.randint(-1,60)} if R.random()<.2 else {})}
    if name=='tile_info': return {'x':R.randint(-1,c.w),'y':R.randint(-1,c.h)}
    if name.startswith('overlay_') and name!='overlay_templates':
        B=['selection','hover','health_bars','garrison_count','placement'];ids=B+[x['id'] for x in E][:8]+['mine','no']
        if name=='overlay_get': return {'id':ch(ids)}
        if name=='overlay_delete': return {'id':ch(ids),**maybe({'disable':True,'target':ch(['rules','game'])})}
        q=R.random()
        o=json.loads(json.dumps(ch(E)['overlay'])) if q<.5 else {'id':ch(ids),**maybe({'enabled':R.random()<.5,'anchor':ch(['ghost','selected','odd',{'type':'entities','types':[ch(c.types or ['t'])]}]),'shape':ch([{'type':'ring','radius':f(0,5)},{'type':'text','text':'{hp}'},{'type':'odd'},'grid']),'when':ch(['placing',{'selected':True},{'key':'Alt'},{'any':[{'zoom':[1,5]}]},{'var':'x','gt':2}]),'style':{'color':ch(['#40c0ffff','#fff','red']),'thickness':f(0,2)},'order':R.randint(-5,40),'replace':R.random()<.3})}
        if q<.5 and R.random()<.3: o[ch(list(o))]=ch([5,None,'x',[],{}])
        a=ch([{'overlay':o},{'overlay':o},{'template':ch([x['id'] for x in E]+['no'])}]);a.update(maybe({'merge':True,'target':ch(['rules','game','game'])}))
        if R.random()<.2:a['id']=ch(ids)
        if R.random()<.3:a['patch']={'style':{'alpha':f(0,1)},**maybe({'when':'never','shape':{'radius':3},'x':None})}
        return a
    if name=='raid_point': return {'id':ch(c.points+['p2']),**({'delete':True} if R.random()<.2 else {'point':maybe({'x':f(0,c.w),'z':f(0,c.h),'radius':f(0,6),'channel':f(-1,9),'open':f(0,90),'sleep':f(0,30),'opensAt':f(0,50),'scope':ch(['player','point','odd']),'requires':ch([['rescue'],['no'],'core']),'capacity':R.randint(0,3),'call':True,'follow':R.random()<.5,'contest':ch(['block','ignore','reset'])})})}
    if name=='raid_set':
        d=maybe({'mode':ch(['pve','pvp','odd']),'duration':f(0,900),'startDelay':f(0,20),'raiders':[ch(c.types or ['t'])],'loseOnDeath':ch(['drop','destroy','odd']),'loot':{'crate':{'rolls':ch([2,[1,3]]),'entries':[{'none':True,'weight':1}]}},'interact':{ch(c.types or ['t']):{'hold':f(0,5),'loot':ch(['crate','no'])}},'objectives':[{'id':'o1','text':'Го','kind':ch(['reach','kill','script','odd']),'x':3,'z':4,'type':ch(c.types or ['t']),'count':R.randint(0,5)}],'points':[{'id':'a','x':f(0,30),'z':f(0,30)}]})
        return {'raid':d,**maybe({'target':ch(['map','rules']),'merge':True}),**({'delete':True} if R.random()<.07 else {})}
    return None
