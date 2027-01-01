"""Render a project-local Fledge installer from native_module.parse_param records."""
import json


def _params(params):
    # Generate numbered locals: even a valid parameter name can be a Fledge keyword.
    lines = []
    for i, param in enumerate(params):
        key, kind = param["name"], param["kind"]
        default, minimum = param["default"], param["min"]
        v, x = f"v{i}", f"x{i}"
        lines.append(f'let {v} = data.member(cfg,"{key}")')
        if kind == "int":
            lines.extend((
                f'if {v}.kind!=data.NOTHING&&{v}.kind!=data.NUMBER {{ fail("{key}: integer expected") }}',
                f'let n{i} = values.number({v},num.zero())?',
                f'if num.steps(n{i})%65536!=0 {{ fail("{key}: integer expected") }}',
                f'let {x} = {v}.kind==data.NOTHING ? long({default}) : num.cut(n{i})',
            ))
            if minimum is not None:
                lines.append(f'if {x} < long({minimum}) {{ fail("{key}: below {minimum}") }}')
            result = x
        elif kind == "fixed":
            lines.extend((
                f'if {v}.kind!=data.NOTHING&&{v}.kind!=data.NUMBER {{ fail("{key}: number expected") }}',
                f'let {x} = values.number({v},_decimal("{default}")?)?',
            ))
            if minimum is not None:
                lines.append(f'if {x} < _decimal("{minimum}")? {{ fail("{key}: below {minimum}") }}')
            result = f"num.steps({x})"
        elif kind == "bool":
            lines.append(f'if {v}.kind!=data.NOTHING&&{v}.kind!=data.TRUTH {{ fail("{key}: boolean expected") }}')
            result = f'values.flag_in(cfg,"{key}",{default}) ? long(1) : long(0)'
        elif kind in ("type", "resource"):
            lines.extend((
                f'if {v}.kind!=data.NOTHING&&{v}.kind!=data.TEXT {{ fail("{key}: {kind} id expected") }}',
                f'let {x} = defs.find_{kind}(game_core.rules(g),data.text_in(cfg,"{key}","{default}"))',
                f'if {x}<0 {{ fail("{key}: unknown {kind}") }}',
            ))
            result = f"long({x})"
        else:
            raise ValueError("unsupported native parameter")
        lines.append(f'fields["cfg.{key}"] = {result}')
    return "".join("    " + line + "\n" for line in lines)


def render_direct(body) -> str:
    """Keep the compiled handler and its editable twin identical."""
    return f"""fn direct(now,second,third,state:long,word:fn(long)->long) -> long {{
    // LOGIC-COMMAND-BEGIN (agent-written; kept on regeneration)
{body}    // LOGIC-COMMAND-END
}}
"""


def render_predicate(kind, body) -> str:
    """Emit the same read-only predicate in the installer and the twin."""
    if kind not in ("script", "filter"):
        raise ValueError("unsupported command predicate")
    marker = kind.upper()
    return f"""fn {kind}_predicate(now,second,third,state:long,name:str,word:fn(long)->long) -> bool {{
    // LOGIC-{marker}-BEGIN (agent-written; kept on regeneration)
{body}    // LOGIC-{marker}-END
}}
"""


def render_installer(module_id, params, body, command_body=None, script=None, filter_body=None) -> str:
    """The compiled tick and its interpreted projection use the same four inputs."""
    keys = json.dumps([p["name"] for p in params])
    words = [f'fields["cfg.{p["name"]}"]' for p in params[:2]] + ["long(0)", "long(0)"]
    second, third = words[:2]
    imports = direct = required = skip = setup = ""
    counter = "ID"
    count = len(params) + 1
    predicates = guard = ""
    if command_body is not None or script is not None or filter_body is not None:
        imports = "use game/command as orders\nuse game/script_order\n"
    if command_body is not None:
        count += 1
        required = "!has(saved,ORDER)||"
        skip = "key!=ORDER&&"
        counter = "b.hook==script_order.DIRECT ? ORDER : ID"
        direct = f'''const ORDER = "order.{module_id}"

{render_direct(command_body)}
fn _direct(g:game.Game,fields:{{str:long}},c:orders.Command) {{
    let words = script_order.words(c)
    fields[ORDER] = direct(g.tick,{second},{third},fields[ORDER],i=>words[int(i)])
}}

'''
        setup = """    if command==0 { fail("native module '"+id+"': direct command requires a command number") }
    fields[ORDER] = 0
    g.core.native.commands[id] = c=>_direct(g,fields,c)
"""
    if script is not None or filter_body is not None:
        # Keep the interpreted return word out of both counters. The only
        # result of a predicate is the order decision.
        guard = "    if b.hook==script_order.SCRIPTED||b.hook==script_order.FILTER { return }\n"
        predicates = """fn _word(g:game.Game,words:[long],i:long) -> long {
    if i<0||i>=long(len(words)) {
        if g.core.native.script_error=="" { g.core.native.script_error = ID+": invalid order index" }
        return 0
    }
    return words[int(i)]
}

"""
    for kind, source in (("script", script), ("filter", filter_body)):
        if source is None:
            continue
        fallback = "true" if kind == "filter" else "false"
        predicates += f'''{render_predicate(kind, source)}
fn _{kind}(g:game.Game,fields:{{str:long}},name:str,c:orders.Command) -> bool {{
    if g.core.native.script_error!="" {{ return {fallback} }}
    let words = script_order.words(c)
    let accepted = {kind}_predicate(g.tick,{second},{third},fields[ID],name,i=>_word(g,words,i))
    return g.core.native.script_error=="" ? accepted : {fallback}
}}

'''
    if script is not None:
        setup += "    s.native_orders[id] = (def,c)=>_script(g,fields,def.id,c)\n"
    if filter_body is not None:
        setup += '    g.core.native.filters[id] = c=>_filter(g,fields,"",c)\n'
    return f"""// Generated by tools/agent_bridge/native_module.py --fledge: {module_id}
// GPU-TWIN and SIMD exempt for one counter on an ordered tick boundary.
{imports}use game/game
use game/game_core
use game/game_data as defs
use game/match_run as run
use game/native
use game/native_registry as registry
use game/script_projection as projection
use game/num
use game/pools
use game/rule_scripts
use game_data as data
use data_fields as values

const ID = "{module_id}"

fn handles(id:str) -> bool = id==ID

fn tick(now,second,third,state:long) -> long {{
{body}}}

{direct}{predicates}fn _decimal(text:str) -> num.Num! =
    values._number(data.bytes_of(text),0,len(text),num.zero())?

fn _params(g:game.Game,cfg:data.Node) -> {{str:long}}! {{
    if cfg.kind!=data.OBJECT {{ fail("config must be an object") }}
    let known:[str] = {keys}
    for key in cfg.names {{
        if !contains(known,key) {{ fail("unknown config key '"+key+"'") }}
    }}
    let fields:{{str:long}} = {{}}
{_params(params)}    return fields
}}

fn _reload(g:game.Game,fields:{{str:long}},cfg:data.Node,migrate:bool) -> bool {{
    if let params = _params(g,cfg) {{
        if migrate {{ for key in keys(params) {{ fields[key] = params[key] }} }}
        return true
    }}
    return false
}}

fn _valid(current,saved:{{str:long}}) -> bool {{
    if !has(saved,ID)||{required}len(saved)!={count} {{ return false }}
    for key in keys(current) {{
        if key!=ID&&{skip}(!has(saved,key)||saved[key]!=current[key]) {{ return false }}
    }}
    return true
}}

fn _saved(g:game.Game,config:str,fields:{{str:long}}) -> bool {{
    if let cfg = data.parse(config) {{
        if let params = _params(g,cfg) {{ return _valid(params,fields) }}
    }}
    return false
}}

fn _step(g:game.Game,fields:{{str:long}}) {{
    fields[ID] = tick(g.tick,{second},{third},fields[ID])
}}

fn _inputs(g:game.Game,fields:{{str:long}},b:projection.Buffer) -> ! {{
    b.args[0] = g.tick
    b.args[1] = {second}
    b.args[2] = {third}
    b.args[3] = fields[{counter}]
}}

fn _apply(g:game.Game,fields:{{str:long}},b:projection.Buffer,count:int) -> ! {{
{guard}    fields[{counter}] = b.result[0]
}}

fn install(r:run.Run,s:rule_scripts.Scripts,id:str,cfg,map_:data.Node,placed:[pools.Entity],command:int) -> native.Entry! {{
    if !handles(id) {{ fail("no compiled project installer for "+id) }}
    let g = r.g
    let fields = match _params(g,cfg) {{
        ok(v) => v
        err(why) => fail("native module '"+id+"': "+why)
    }}
    fields[id] = 0
{setup}    let e = native.Entry {{id,version:1,command,config:data.write(cfg),fields,valid:_valid}}
    let owner = registry.config_owner(e,{{}},(p,old,next,migrate)=>_reload(g,p.fields,next,migrate))
    if !run.own(r,owner) {{ fail("native module '"+id+"': live config target is invalid") }}
    g.core.native.reload[owner.target] = (config,saved)=>_saved(g,config,saved)
    g.core.native.legacy_ticks[id] = true
    if feature("interpreter") {{
        g.core.native.projections[id] = projection.Projection {{inputs:_inputs,apply:_apply}}
    }}
    run.add(r,"native."+id,false,world=>_step(world,fields))
    return e
}}
"""
