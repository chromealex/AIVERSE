#pragma once
#include "StudioPreviewPackageScopes.h"
#include "engine/data/Json.h"

namespace aiverse::studio {
inline constexpr const char* previewPackageUri="aiverse-preview-package://panel/index.html";
inline std::string previewPackagePage(const std::string& body){
    return R"HTML(<!doctype html><html><head><meta charset="utf-8">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; img-src data:; connect-src 'none'; frame-src 'none'; object-src 'none'; base-uri 'none'; form-action 'none'; font-src data:">
<meta name="viewport" content="width=device-width,initial-scale=1"></head><body>)HTML"+body+"</body></html>";
}
inline std::string previewPackageGrantScript(const StudioPreviewPackageScopes::Grant& grant){
    Json config=Json::object(),maps=Json::array();
    for(const auto& map:grant.maps)maps.push(Json::string(map));
    config.set("maps",std::move(maps));
    config.set("picking",Json::fromBool(grant.picking));
    return "(()=>{const g="+config.dump(-1)+";Object.freeze(g.maps);Object.defineProperty(window,'__aiversePreviewGrant',{value:Object.freeze(g),writable:false,configurable:false});})();";
}
inline std::string previewPackageFixtureBody(){
    return R"PKG(<style>body{background:#171d27;color:#e5e9f1;font:14px system-ui;margin:16px}img{width:100%;max-height:380px;object-fit:contain}button{padding:8px;margin:4px}</style>
<h2>Dedicated SDK preview fixture</h2><p id="status">Opening…</p><button id="refresh" disabled>Capture again</button><button id="denied">Check shell denial</button><img id="image" alt="Native preview">
<script>
let sequence=0,session='',ticket='',running=false;
const pending=new Map(),status=document.getElementById('status'),image=document.getElementById('image'),refresh=document.getElementById('refresh');
window.__aiverseReceive=m=>{const p=pending.get(m.id);if(!p)return;pending.delete(m.id);clearTimeout(p.timer);m.error?p.reject(Error(m.error)):p.resolve(m.result);};
function rpc(method,params){return new Promise((resolve,reject)=>{const id=++sequence;const timer=setTimeout(()=>{pending.delete(id);reject(Error('Preview request timeout'));},40000);pending.set(id,{resolve,reject,timer});(window.__aiverseLinux??window.webkit.messageHandlers.aiverse).postMessage({id,method,params});});}
const preview=(action,p={})=>rpc('studio.previewSession.'+action,p);
async function capture(){if(running)return;running=true;refresh.disabled=true;try{
 const deadline=Date.now()+40000;ticket='';
 while(Date.now()<deadline&&!ticket){const r=await preview('submit',{session,width:384,height:384});if(r.accepted)ticket=r.ticket;else await new Promise(r=>setTimeout(r,100));}
 if(!ticket)throw Error('Frame not admitted');
 while(Date.now()<deadline){const r=await preview('poll',{session});if(r.ready){if(r.error||!r.url||r.ticket!==ticket)throw Error(r.error||'Unexpected frame');image.src=r.url;status.textContent='Native frame '+r.ticket;return;}if(!r.pending)throw Error('Frame retired');await new Promise(r=>setTimeout(r,100));}
 throw Error('Capture timed out');
 }catch(e){status.textContent=String(e);}finally{running=false;refresh.disabled=!session;}}
refresh.onclick=capture;document.getElementById('denied').onclick=async()=>{try{await rpc('studio.snapshot',{});status.textContent='FAIL: shell request accepted';}catch(e){status.textContent='Shell request denied: '+e.message;}};
(async()=>{try{const map=window.__aiversePreviewGrant.maps[0];const r=await preview('open',{map,camera:{x:4,y:1,z:4,distance:12,yaw:35,pitch:35,ortho:false}});session=r.session;await capture();}catch(e){status.textContent=String(e);}})();
</script>)PKG";
}
}
