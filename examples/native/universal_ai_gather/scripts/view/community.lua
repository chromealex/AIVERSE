-- Read-only spectator presentation of the actual native community.
-- No gameplay commands, no local simulation, no synthetic NPC outcomes.
local opened = false
local show_links = true
local planners = {[1]="GOAP", [2]="HTN", [3]="BT", [4]="GOAP + Creativity"}
local affects = {"Fear", "Anger", "Joy", "Sadness"}
local journals = {"Quest started", "Stage reached", "Objective progress", "Objective done",
                  "Quest completed", "Quest failed", "Quest abandoned", "Quest migrated", "Resource delivered", "Dialogue choice committed"}
local statuses = {"Active", "Completed", "Failed", "Abandoned"}

local function set_label(i, visible, style, text, mood, speech)
    local p = "cw_npc" .. i .. "_"
    ui.set(p .. "visible", visible)
    ui.set(p .. "style", style)
    ui.set(p .. "text", text)
    ui.set(p .. "mood", mood)
    ui.set(p .. "speech", speech)
    ui.set(p .. "speaking", speech ~= "")
end

local function point(worker)
    local id = tonumber(worker.entity)
    if not id or math.type(id) ~= "integer" then return nil end
    local x,z,y = view.visual_position(id)
    if x == nil or z == nil or y == nil then return nil end
    local sx,sy,visible = view.to_screen(x,z,y+1.65)
    if not visible then return nil end
    return {x=sx,y=sy}
end

local function mood_label(w)
    if type(w.affect) ~= "table" then return "Affect unavailable" end
    local best, level = 1, 0
    for i=1,4 do
        if type(w.affect[i]) == "number" and w.affect[i] > level then
            best, level = i, w.affect[i]
        end
    end
    if level == 0 then return "Affect: neutral" end
    return affects[best] .. " " .. math.floor(level/10) .. "%"
end

local function triangle(verts,x1,y1,x2,y2,x3,y3,color)
    -- Canvas API expects a flat array of x, y, rgba triples.
    for _,v in ipairs({x1,y1,color,x2,y2,color,x3,y3,color}) do
        verts[#verts+1]=v
    end
end

local function draw_links(data,points)
    if not show_links then return end
    local verts={}
    for _,edge in ipairs(data.contacts or {}) do
        local a,b=points[edge.from],points[edge.to]
        if a and b then
            local dx,dy=b.x-a.x,b.y-a.y
            local len=math.sqrt(dx*dx+dy*dy)
            if len>54 then
                local ux,uy=dx/len,dy/len
                local nx,ny=-uy,ux
                -- Offset directed reciprocal edges in opposite directions.
                local ax,ay=a.x+ux*24+nx*4,a.y+uy*24+ny*4
                local bx,by=b.x-ux*24+nx*4,b.y-uy*24+ny*4
                local alpha=math.floor(40+math.max(0,math.min(1000,edge.trust or 0))*150/1000)
                local col=0x70c6e800+alpha
                triangle(verts,ax+nx,ay+ny,bx+nx,by+ny,bx-nx,by-ny,col)
                triangle(verts,ax+nx,ay+ny,bx-nx,by-ny,ax-nx,ay-ny,col)
                triangle(verts,bx,by,bx-ux*9+nx*5,by-uy*9+ny*5,bx-ux*9-nx*5,by-uy*9-ny*5,col)
            end
        end
    end
    if #verts>0 then view.draw(verts,{layer=10}) end
end

ui.on("cw_toggle_links",function()
    show_links=not show_links
    ui.set("cw_links_label",show_links and "Hide social links" or "Show social links")
end)

view.on_frame(function()
    local data = view.native_snapshot("ai_gather_lab")
    if type(data)~="table" or type(data.workers)~="table" or #data.workers~=3 then
        if opened then ui.close("community"); opened=false end
        return
    end
    local points={}
    for i=1,3 do
        local w=data.workers[i]
        local p=point(w)
        points[i]=p
        local label=(planners[w.definition] or "AI") .. " / " .. tostring(w.role or "Member")
        local action=tostring(w.action or "Unknown")
        if w.node and w.node>0 then action=action.." N"..w.node end
        if w.genome then action=action.." | G"..w.genome end
        local delivered=tostring(w.delivered or 0)
        local target=data.deliveryTarget and ("/"..tostring(data.deliveryTarget)) or ""
        local text=label.." | "..action.." | "..delivered..target
        local speech=type(w.speech)=="string" and w.speech or ""
        local style=""
        if p then
            style=string.format("left: %.1fdp; top: %.1fdp;",p.x-86,p.y-48)
        end
        set_label(i,p~=nil,style,text,mood_label(w),speech)
        ui.set("cw_worker"..i,label.." | "..action.." | delivered "..delivered..target)
    end
    draw_links(data,points)
    local target=data.deliveryTarget and (" / "..tostring(data.deliveryTarget*3)) or ""
    ui.set("cw_delivered",tostring(data.delivered or 0)..target)
    ui.set("cw_generation",data.generation~=nil and tostring(data.generation) or "Unavailable")
    local q=data.quest
    ui.set("cw_quest",q and ((statuses[(q.status or -1)+1] or "Unknown").." | "..q.count.." / "..q.target) or "Not started")
    ui.set("cw_scene",data.sceneActive and "Review in progress" or ((data.scenesStarted or 0)>0 and "Review ended" or "Not started"))
    ui.set("cw_tick",tostring(data.tick or 0))
    ui.set("cw_links_label",show_links and "Hide social links" or "Show social links")
    for i=1,3 do
        local g=(data.genomes or {})[i]
        local fitness=g and g.fitness~=nil and (" | mean "..g.fitness) or ""
        ui.set("cw_genome"..i,g and ("G"..g.id.." : "..g.samples.."/"..g.target..fitness) or "Unavailable")
    end
    for i=1,6 do
        local log=data.journal or {}
        local row=log[#log-i+1]
        local text=row and ("T"..row.tick.."  "..(journals[(row.kind or -1)+1] or "Event")) or ""
        if row and (row.kind==2 or row.kind==3) then text=text.." "..row.value end
        ui.set("cw_event"..i,text)
    end
    if not opened then ui.open("community"); opened=true end
end)
