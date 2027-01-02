#!/usr/bin/env python3
"""Generate a Fledge or C++ gameplay module for a LivePatch logic edit (docs/livepatch.md, Stage 34).

New projects default to standalone Fledge counters with compiled installers and matching editable ticks.
The first two parameters supply second and third (zero if absent). The state word starts at zero.
Use --twin-tick with a self-contained function body. Regenerate after accepting an interpreted edit.
With --compiled-tick-symbol the installer calls a trusted C ABI tick instead. Supply --twin-tick
for the editable Fledge equivalent. Regeneration retains the original external symbol.
Use --twin-script-command or --twin-filter with a boolean body. Both read now, second, third,
the tick state, word(i) and name (the script command id or an empty string for a filter).
Use --cpp for a native C++ extension (docs/native-modules.md). Existing native CMake
registrations and --logic-setup or --logic-tick select C++ unless --fledge is explicit.
Use tools/libraries/native_codegen.py for strict typed ECS schemas that rebuild on changes.
The C++ mode preserves LOGIC regions, live configuration and interpreted Fledge twins.
It writes <project>/native/<id>/ (CMakeLists.txt and <Name>Module.cpp) and adds the module to rules.json
"nativeModules". Parameters come from the rules.json "config" object, are validated, kept in NativeState (rollback,
save states, replay) and can be changed in a running Debug build through the LivePatch Logic target native:<id>
(Stage 33); the code itself takes effect from the next build. The agent writes the logic between the LOGIC markers;
regenerating keeps those regions unless new ones are given.

  native_module.py new --project DIR --id pulse --param period:int=20:1 --param amount:fixed=1.5 --twin-tick FILE
  native_module.py new --cpp --project DIR --id pulse --param period:int=20:1 --param amount:fixed=1.5 \
      [--logic-setup FILE] [--logic-tick FILE] [--twin-tick FILE] [--title TEXT] [--bundle OUT.json] [--dry-run]

Every module gets a Fledge twin native/<id>/<id>.twin.fdg. --twin-tick supplies the function body, including
the returned state word. The project's Fledge installer registers the four-word projection for its NativeState.
For Pulse the inputs are tick, period, amount (Q16) and counter. For Income they are tick, rate, resource and
amount (Q16). A new empty template returns its state unchanged. Port legacy edits explicitly with --twin-tick.
Compare both ticks with nemi_headless --fledge-twin-parity and preview edits through fledge:<id>.

Parameter form NAME:KIND=DEFAULT[:MIN]; KIND is int, fixed, bool, type (a rules type id) or resource.
--bundle writes the project patch bundle (repo-relative files with sha256/bytes and a base64 unified diff) for
livepatch_record_project_patch and tools/agent_bridge/carry_over.py. --dry-run writes nothing to the project.
"""
import argparse
import base64
import difflib
import hashlib
import json
import pathlib
import re
import sys

ID = re.compile(r"[a-z][a-z0-9_]{0,47}")
PARAM = re.compile(r"([a-z][A-Za-z0-9_]{0,31}):(int|fixed|bool|type|resource)=([^:]*)(?::(-?[0-9]+(?:\.[0-9]+)?))?")
NUMBER = re.compile(r"-?(0|[1-9][0-9]*)(\.[0-9]+)?")
INTEGER = re.compile(r"-?(0|[1-9][0-9]*)")
MARKERS = ("SETUP", "TICK")


class GenError(ValueError):
    pass


def camel(module_id):
    return "".join(p[:1].upper() + p[1:] for p in module_id.split("_") if p)


def parse_param(text):
    m = PARAM.fullmatch(text)
    if not m:
        raise GenError(f"parameter {text!r}: expected NAME:KIND=DEFAULT[:MIN]")
    name, kind, default, minimum = m.groups()
    if kind == "int" and not INTEGER.fullmatch(default):
        raise GenError(f"{name}: integer default expected")
    if kind == "fixed" and not NUMBER.fullmatch(default):
        raise GenError(f"{name}: plain decimal default expected")
    if kind == "bool" and default not in ("true", "false"):
        raise GenError(f"{name}: true or false expected")
    if kind in ("type", "resource") and not re.fullmatch(r"[A-Za-z0-9_.\-]{1,64}", default):
        raise GenError(f"{name}: {kind} id expected")
    if minimum is not None and kind not in ("int", "fixed"):
        raise GenError(f"{name}: a minimum only applies to int and fixed")
    if minimum is not None and kind == "int" and not INTEGER.fullmatch(minimum):
        raise GenError(f"{name}: integer minimum expected")
    if minimum is not None and float(default) < float(minimum):
        raise GenError(f"{name}: default below the minimum")
    return {"name": name, "kind": kind, "default": default, "min": minimum}


def config_value(p):
    if p["kind"] in ("int", "fixed"):
        return json.loads(p["default"])
    if p["kind"] == "bool":
        return p["default"] == "true"
    return p["default"]


def cxx_string(s):
    return json.dumps(s)


def read_params_body(module_id, params):
    lines = []
    keys = ", ".join(cxx_string(p["name"]) for p in params)
    lines.append(f"    static const char* const known[] = {{{keys}{', ' if params else ''}nullptr}};")
    lines.append("    for (const auto& [key, value] : config.members()) {")
    lines.append("        bool ok = false;")
    lines.append("        for (const char* const* k = known; *k; ++k) ok = ok || key == *k;")
    lines.append("        if (!ok) return fail(why, \"unknown config key '\" + key + \"'\");")
    lines.append("        (void)value;")
    lines.append("    }")
    for p in params:
        n, k, key = p["name"], p["kind"], cxx_string(p["name"])
        slot = cxx_string("cfg." + n)
        lines.append(f"    {{   // {n}: {k}, default {p['default']}" + (f", min {p['min']}" if p["min"] else ""))
        lines.append(f"        const Json& v = config[{key}];")
        if k == "int":
            lines.append(f"        if (!v.isNull() && (!v.isNumber() || q16(v.fx()) % kQ16One != 0)) return fail(why, \"{n}: integer expected\");")
            lines.append(f"        const int64_t x = v.isNull() ? int64_t({p['default']}) : v.fx().toInt();")
            if p["min"] is not None:
                lines.append(f"        if (x < int64_t({p['min']})) return fail(why, \"{n}: below {p['min']}\");")
            lines.append(f"        out.values[{slot}] = x;")
        elif k == "fixed":
            lines.append(f"        if (!v.isNull() && !v.isNumber()) return fail(why, \"{n}: number expected\");")
            lines.append(f"        const Real x = v.isNull() ? Json::numberText({cxx_string(p['default'])}).fx() : v.fx();")
            if p["min"] is not None:
                lines.append(f"        if (x < Json::numberText({cxx_string(p['min'])}).fx()) return fail(why, \"{n}: below {p['min']}\");")
            lines.append(f"        out.values[{slot}] = q16(x);")
        elif k == "bool":
            lines.append(f"        if (!v.isNull() && v.type() != Json::Type::Bool) return fail(why, \"{n}: boolean expected\");")
            lines.append(f"        out.values[{slot}] = v.isNull() ? {1 if p['default'] == 'true' else 0} : (v.boolean() ? 1 : 0);")
        else:
            finder = "findType" if k == "type" else "findResource"
            lines.append(f"        if (!v.isNull() && !v.isString()) return fail(why, \"{n}: {k} id expected\");")
            lines.append(f"        const int x = game.rules().{finder}(v.isNull() ? std::string({cxx_string(p['default'])}) : v.str());")
            lines.append(f"        if (x < 0) return fail(why, \"{n}: unknown {k}\");")
            lines.append(f"        out.values[{slot}] = x;")
        lines.append("    }")
    return "\n".join(lines)


def render_cpp(module_id, title, params, regions):
    name = camel(module_id)
    reg = {m: regions.get(m, "").rstrip("\n") for m in MARKERS}

    def region(m, indent):
        body = reg[m]
        inner = ("\n" + body) if body else ""
        return f"{indent}// LOGIC-{m}-BEGIN (agent-written; kept on regeneration){inner}\n{indent}// LOGIC-{m}-END"
    param_doc = "\n".join(f"//   {p['name']}: {p['kind']} = {p['default']}" + (f" (min {p['min']})" if p["min"] else "")
                          for p in params) or "//   (none)"
    return f"""// {title}: project C++ gameplay module (docs/native-modules.md), generated by
// tools/agent_bridge/native_module.py for a LivePatch logic edit (docs/livepatch.md Stage 34).
// Gameplay logic lives here, never in Lua. Parameters are read from rules.json "config", validated and kept in
// NativeState as cfg.<name> (Fixed values as raw); a running Debug build can change them through the LivePatch
// Logic target native:{module_id} (Stage 33). Edit only between the LOGIC markers; regenerate for parameter changes.
// Parameters:
{param_doc}
#include "engine/game/GameCore.h"
#include "engine/game/Native.h"
#include <memory>
#include <stdexcept>
#include <string>

namespace {{
using namespace nemi;
using namespace nemi::game;

bool fail(std::string* why, const std::string& reason) {{
    if (why) *why = reason;
    return false;
}}

// Validates the whole config first; `out` receives cfg.* values only when everything is valid.
bool readParams(const GameCore& game, const Json& config, NativeState& out, std::string* why) {{
    (void)game;
    if (!config.isObject()) return fail(why, "config must be an object");
{read_params_body(module_id, params)}
    return true;
}}

struct {name}Module {{
    static void setup(GameCore& game, Simulation& sim, NativeState& state, const Json& config) {{
        std::string why;
        NativeState params;
        if (!readParams(game, config, params, &why)) throw std::runtime_error("native module '{module_id}': " + why);
        for (const auto& [key, value] : params.values) state.values[key] = value;
        (void)sim;
{region("SETUP", "        ")}
    }}
    static void tick(GameCore& game, Simulation& sim, NativeState& state) {{
        (void)game; (void)sim; (void)state;
{region("TICK", "        ")}
    }}
    // LivePatch Stage 33: config reload at a paused tick boundary (also during replay). Validate everything first;
    // on success only the cfg.* values change, logic state is kept.
    static bool liveConfig(GameCore& game, Simulation&, NativeState& state, const Json&, const Json& next,
                    bool migrate) {{
        NativeState params;
        if (!readParams(game, next, params, nullptr)) return false;
        if (migrate)
            for (const auto& [key, value] : params.values) state.values[key] = value;
        return true;
    }}
}};
}} // namespace

std::unique_ptr<NativeModule> create{name}Module() {{ return NativeModule::bind<{name}Module>(); }}

#if defined(NEMI_NATIVE_HOT)   // desktop Debug hot-reload library (docs/livepatch.md Stage 35)
#include "engine/game/NativeAbi.h"
NEMI_NATIVE_MODULE_EXPORT({module_id}, 1, create{name}Module)
#endif
"""


def render_cmake(module_id):
    name = camel(module_id)
    return (f"# Generated by tools/agent_bridge/native_module.py (docs/livepatch.md Stage 34).\n"
            f"nemi_native_module(ID {module_id} VERSION 1 ENTRY create{name}Module SOURCES {name}Module.cpp)\n")


def render_twin(module_id, title, params, tick):
    params_text = ", ".join(f"cfg.{p['name']} ({p['kind']})" for p in params) or "(none)"
    return f"""// {title}: Fledge twin of native/{module_id}/{camel(module_id)}Module.cpp.
// Generated by tools/agent_bridge/native_module.py. Check with nemi_headless --fledge-twin-parity.
// The project projection supplies four words and applies the returned state. Fixed values use Q16.
// NativeState parameters: {params_text}
fn tick(now,second,third,state:long) -> long {{
    // LOGIC-TICK-BEGIN (agent-written; kept on regeneration)
{tick}    // LOGIC-TICK-END
}}
"""


def update_twin(old, template, tick):
    # Keep project helpers and optional command hooks outside the tick region.
    markers = list(re.finditer(r"^[ \t]*// LOGIC-TICK-(BEGIN|END)\b[^\n]*", old, re.M))
    if [m[1] for m in markers] != ["BEGIN", "END"]:
        raise GenError("existing Fledge twin must contain exactly one LOGIC-TICK marker pair")
    if tick is not None:
        old = old[:markers[0].end()+1] + tick + old[markers[1].start():]
    # Only the generated parameter list changes when regenerating the schema.
    label = "// NativeState parameters: "
    doc = next(line for line in template.splitlines() if line.startswith(label))
    return re.sub(r"^// NativeState parameters: [^\n]*", lambda _: doc, old, count=1, flags=re.M)


def existing_regions(text):
    out = {}
    for m in MARKERS:
        r = re.search(rf"// LOGIC-{m}-BEGIN[^\n]*\n(.*?)^[ \t]*// LOGIC-{m}-END", text, re.S | re.M)
        if r:
            out[m] = r.group(1)
    return out


def indent(body, spaces=8):
    pad = " " * spaces
    return "\n".join((pad + line.strip("\n")) if line.strip() else "" for line in body.strip("\n").split("\n"))


def add_to_rules(text, module_id, config):
    """Adds {"id","config"} to rules.json "nativeModules" textually (comments and layout stay)."""
    entry = json.dumps({"id": module_id, "config": config}, separators=(", ", ": "))
    m = re.search(r'"nativeModules"\s*:\s*\[', text)
    if m:
        if re.search(r'"id"\s*:\s*' + re.escape(json.dumps(module_id)), text[m.end():]):
            return text   # already listed (config edits go through livepatch Logic native:<id> or a manual diff)
        rest = text[m.end():]
        empty = re.match(r"\s*\]", rest) is not None
        return text[:m.end()] + entry + ("" if empty else ", ") + rest
    brace = re.search(r"^\s*\{", text, re.M)
    if not brace:
        raise GenError("rules.json: no top-level object")
    comma = "" if text[brace.end():].lstrip().startswith("}") else ","
    return text[:brace.end()] + f'\n  "nativeModules": [{entry}]' + comma + text[brace.end():]


def bundle(changes):
    """changes: [(relpath, old_text_or_None, new_text)] -> project patch bundle for livepatch_record_project_patch."""
    files, diff = [], []
    for rel, old, new in changes:
        data = new.encode()
        files.append({"path": rel, "sha256": hashlib.sha256(data).hexdigest(), "bytes": len(data)})
        diff.extend(difflib.unified_diff((old or "").splitlines(True), new.splitlines(True),
                                         fromfile="/dev/null" if old is None else f"a/{rel}", tofile=f"b/{rel}"))
    text = "".join(line if line.endswith("\n") else line + "\n\\ No newline at end of file\n" for line in diff)
    return {"files": sorted(files, key=lambda f: f["path"]), "diff_base64": base64.b64encode(text.encode()).decode()}


def add_subdirectory(text, module_id):
    """native/CMakeLists.txt with add_subdirectory(<id>) present (appended once; other lines stay)."""
    if text is None:
        text = "# Project C++ native modules (docs/native-modules.md); one add_subdirectory per module.\n"
    if re.search(r"^\s*add_subdirectory\(\s*%s\s*\)" % re.escape(module_id), text, re.M):
        return text
    if text and not text.endswith("\n"):
        text += "\n"
    return text + f"add_subdirectory({module_id})\n"


def register_fledge(text, module_id, params, *, direct=False, command=None):
    # Preserve comments and formatting. Locate the exact top-level array by
    # decoding JSON values, skipping strings and nested objects as a whole.
    def unique(pairs):
        obj = dict(pairs)
        if len(obj) != len(pairs):
            raise GenError("duplicate key in command rules")
        return obj

    def mask(m):
        return m[0] if m[0].startswith('"') else " " * len(m[0])

    raw = re.sub(r'"(?:\\.|[^"\\])*"|//[^\n]*|/\*.*?\*/', mask, text, flags=re.S)
    decoder = json.JSONDecoder(object_pairs_hook=unique)

    def skip(i):
        return re.compile(r'\s*').match(raw, i).end()

    try:
        rules = decoder.decode(raw)
    except ValueError as exc:
        raise GenError("invalid command rules") from exc
    entries = rules.get("nativeModules", []) if isinstance(rules, dict) else None
    if not isinstance(entries, list) or not all(isinstance(item, dict) for item in entries):
        raise GenError("expected nativeModules array")
    targets = [i for i, item in enumerate(entries) if item.get("id") == module_id]
    if len(targets) > 1:
        raise GenError("duplicate module registration for command")
    target = targets[0] if targets else None
    entry = entries[target] if targets else {}
    if not direct and target is not None:
        return text
    if direct and command is None:
        command = entry.get("command")
    if direct and (type(command) is not int or not 32768 <= command <= 65535 or command in (61696, 61697)):
        raise GenError("expected --command 32768..65535 excluding 61696 and 61697")
    if direct and any(i != target and item.get("command") == command for i, item in enumerate(entries)):
        raise GenError("command already registered")
    if "command" in entry:
        if type(entry["command"]) is not int or entry["command"] != command:
            raise GenError("existing command differs from --command")
        return text
    if target is None:
        record = {"id": module_id}
        if direct:
            record["command"] = command
        record["config"] = {p["name"]: config_value(p) for p in params}
        new = json.dumps(record)
        if "nativeModules" not in rules:
            pos = skip(0) + 1
            comma = "," if rules else ""
            return text[:pos] + f'\n  "nativeModules": [{new}]{comma}' + text[pos:]
    pos = skip(skip(0) + 1)
    for _ in rules:
        key, end = decoder.raw_decode(raw, pos)
        pos = skip(skip(end) + 1)
        if key == "nativeModules":
            pos = skip(pos + 1)
            if target is None:
                # Append in registration order. Preserve existing config and comments.
                for i in range(len(entries)):
                    if i:
                        pos = skip(pos + 1)
                    _, end = decoder.raw_decode(raw, pos)
                    pos = skip(end)
                return text[:pos] + (", " if entries else "") + new + text[pos:]
            for _ in range(target):
                _, end = decoder.raw_decode(raw, pos)
                pos = skip(skip(end) + 1)
            return text[:pos+1] + f'"command": {command}, ' + text[pos+1:]
        _, end = decoder.raw_decode(raw, pos)
        pos = skip(skip(end) + 1)
    raise GenError("missing command registration")


def command_suffix(render_direct, render_predicate, direct, script, filter_body):
    mask = 1 | (2 if direct is not None else 0) | (4 if script is not None else 0) | (8 if filter_body is not None else 0)
    if mask == 1:
        return ""
    suffix = f"\nfn hooks() -> long = {mask}\n"
    if direct is not None:
        suffix += ("\n" + render_direct(direct) +
                   "\nfn command(now,second,third,state:long) -> long =\n"
                   "    direct(now,second,third,state,i=>order(i))\n")
    for kind, body in (("script", script), ("filter", filter_body)):
        if body is not None:
            suffix += "\n" + render_predicate(kind, body)
            suffix += (f"\nfn {kind}_command(now,second,third,state:long) -> long {{\n"
                       f"    order_accept({kind}_predicate(now,second,third,state,order_name(),i=>order(i)))\n"
                       "    return state\n}\n")
    return suffix


def _saved_body(twin, marker):
    markers = list(re.finditer(rf"^[ \t]*// LOGIC-{marker}-(BEGIN|END)\b[^\n]*", twin, re.M))
    if not markers:
        return None
    if [m[1] for m in markers] != ["BEGIN", "END"]:
        raise GenError(f"expected exactly one LOGIC-{marker} marker pair")
    return twin[markers[0].end()+1:markers[1].start()]


def _command_body(saved, replacement):
    if replacement is None:
        return saved
    if "LOGIC-" in replacement or not replacement.strip():
        raise GenError("expected a command body without LOGIC markers")
    return indent(replacement, 4) + "\n"


def _signed(source):
    source = source.rstrip() + "\n"
    return source + "// Generator SHA256 " + hashlib.sha256(source.encode()).hexdigest() + "\n"


def _regular(path):
    if path.is_symlink() or not path.is_file() or path.stat().st_nlink != 1:
        raise GenError("expected an unlinked regular Fledge project file")


def _installer(path, header):
    _regular(path)
    text = path.read_text(encoding="utf-8")
    source, sep, _ = text.rpartition("// Generator SHA256 ")
    if not sep or not source.startswith(header) or text != _signed(source):
        raise GenError("refusing to overwrite an unrelated or modified project installer")
    return source[len(header):].partition("\n")[0], text


def _layout(project, module_id, renderer):
    """Validate the entire old layout before reading or replacing editable code."""
    root = project / "native"
    entry = root / "project_native.fdg"
    shared = project / "fledge"
    if (project.is_symlink() or root.is_symlink() or shared.is_symlink()
            or any(p.exists() and not p.is_dir() for p in (root, shared))):
        raise GenError("linked or invalid Fledge project directory")
    _regular(project / "rules.json")
    old = None
    ids = []
    if entry.exists():
        label, old = _installer(entry, renderer.HEADER)
        if label.startswith("modules="):
            ids = label[len("modules="):].split(",")
            if (len(ids) < 2 or not all(ID.fullmatch(key) for key in ids)
                    or ids != sorted(set(ids)) or old != _signed(renderer.render_dispatcher(ids))):
                raise GenError("invalid Fledge module dispatcher")
        elif ID.fullmatch(label):
            ids = [label]
        else:
            raise GenError("invalid Fledge module installer")

    # Do not adopt unowned files just because their name would fit the new set.
    modules = {}
    expected = {renderer.installer_name(key) + ".fdg": key for key in ids} if len(ids) > 1 else {}
    if shared.exists():
        for path in shared.iterdir():
            folded = path.name.lower()
            if not (folded.startswith("nemi_install_") and folded.endswith(".fdg")):
                continue
            if path.name not in expected:
                raise GenError("conflicting Fledge installer path")
            key = expected[path.name]
            label, text = _installer(path, renderer.HEADER)
            if label != key:
                raise GenError("mismatched Fledge module installer")
            modules[key] = text
    if len(modules) != len(expected):
        raise GenError("missing Fledge module installer")
    if len(ids) == 1:
        modules[ids[0]] = old

    seen = set()
    if root.exists():
        for path in root.iterdir():
            if path.is_symlink():
                raise GenError("linked Fledge module")
            if path.name in ("project_native.fdg", "project_ai.fdg"):
                _regular(path)
            elif path.name in modules and path.is_dir():
                children = list(path.iterdir())
                if len(children) != 1 or children[0].name != path.name + ".twin.fdg":
                    raise GenError("unexpected files in Fledge module")
                _regular(children[0])
                seen.add(path.name)
            elif path.name == module_id and path.is_dir() and not any(path.iterdir()):
                continue
            else:
                raise GenError("--fledge needs a standalone project without native build files")
    if seen != set(modules):
        raise GenError("missing Fledge module twin")
    return old, modules


def standalone(project, module_id, params, twin_rel, old_twin, twin, old_rules, command, twin_command,
               twin_script_command, twin_filter, layout, renderer, compiled_tick_symbol):
    render_direct, render_predicate = renderer.render_direct, renderer.render_predicate
    installer = "native/project_native.fdg"
    old, modules = layout
    # Keep manual script edits in the tick region. Refuse to compile a
    # different program by silently dropping helper functions or commands.
    body = existing_regions(twin).get("TICK")
    if not body or not body.strip():
        raise GenError("missing Fledge tick body")
    scaffold = render_twin(module_id, "", params, body)
    saved = [_saved_body(twin, marker) for marker in ("COMMAND", "SCRIPT", "FILTER")]
    suffix = command_suffix(render_direct, render_predicate, *saved)
    scaffold += suffix
    if twin.split("\n", 1)[1:] != scaffold.split("\n", 1)[1:]:
        raise GenError("--fledge requires the generated tick signature and a self-contained body")
    direct = _command_body(saved[0], twin_command)
    script = _command_body(saved[1], twin_script_command)
    filter_body = _command_body(saved[2], twin_filter)
    twin = twin.removesuffix(suffix) + command_suffix(render_direct, render_predicate, direct, script, filter_body)
    if (any(hook is not None and not hook.strip() for hook in (direct, script, filter_body))
            or "\0" in twin or len(twin.encode()) > 262144):
        raise GenError("invalid Fledge command source")
    if direct is None and command is not None:
        raise GenError("--command requires --twin-command")
    new_rules = register_fledge(old_rules, module_id, params, direct=direct is not None, command=command)
    source = _signed(renderer.render_installer(module_id, params, body, direct, script, filter_body,
                                              compiled_tick_symbol=compiled_tick_symbol))
    changes = []
    if modules and (len(modules) > 1 or module_id not in modules):
        # On the first split move the complete signed installer, including
        # its parameter defaults. The editable twin alone cannot recover them.
        previous = modules if len(modules) > 1 else {}
        modules = {**modules, module_id: source}
        for key in sorted(modules):
            path = "fledge/" + renderer.installer_name(key) + ".fdg"
            changes.append((path, previous.get(key), modules[key]))
        source = _signed(renderer.render_dispatcher(modules))
    changes.extend(((installer, old, source), (twin_rel, old_twin, twin), ("rules.json", old_rules, new_rules)))
    return [(rel, before, after) for rel, before, after in changes if before != after]


def _language(project, module_id, fledge, logic):
    """Choose once from the request and existing project, before validating either format."""
    root = project / "native"
    folder = root / module_id
    for path in (project, root, folder):
        if path.is_symlink() or (path.exists() and not path.is_dir()):
            raise GenError("linked or invalid native project directory")
    _regular(project / "rules.json")
    top = root / "CMakeLists.txt"
    cmake = folder / "CMakeLists.txt"
    installer = root / "project_native.fdg"
    for path in (top, cmake, installer):
        if path.exists() or path.is_symlink():
            _regular(path)
    if fledge is None:
        fledge = not (logic or top.exists() or cmake.exists())
    if not fledge:
        # A C++ project may already supply a hand-written Fledge projection.
        # Leave it in place. A generated standalone registry owns its modules.
        if installer.exists() and (not (top.exists() or cmake.exists()) or
                                   installer.read_text(encoding="utf-8").startswith(
                                       "// Generated by tools/agent_bridge/native_module.py --fledge: ")):
            raise GenError("standalone project: cannot mix C++ with a generated Fledge installer")
        for path in (folder / f"{camel(module_id)}Module.cpp", folder / f"{module_id}.twin.fdg",
                     folder / f"{module_id}.twin.lua", root / f"{module_id}.twin.lua"):
            if path.exists() or path.is_symlink():
                _regular(path)
        if cmake.exists() and cmake.read_text(encoding="utf-8") != render_cmake(module_id):
            raise GenError("refusing to overwrite an unrelated or modified module CMakeLists.txt")
    return fledge


def _cpp_regions(module_id, source):
    """Only replace our own scaffold, including when regenerating with a new schema."""
    regions = existing_regions(source)
    title, sep, _ = source.partition(": project C++ gameplay module ")
    doc = source.partition("// Parameters:\n")[2].partition("#include")[0]
    params = []
    if doc != "//   (none)\n":
        for line in doc.splitlines():
            m = re.fullmatch(r"//   (\w+): (\w+) = (\S+)(?: \(min (\S+)\))?", line)
            if not m:
                raise GenError("invalid C++ parameter header")
            params.append(parse_param(f"{m[1]}:{m[2]}={m[3]}" + (f":{m[4]}" if m[4] else "")))
    if not sep or source != render_cpp(module_id, title[3:], params, regions):
        raise GenError("refusing to overwrite an unrelated or modified C++ module")
    return regions


def generate(project, module_id, params, title=None, logic=None, twin_tick=None, *, fledge=None, command=None,
             twin_command=None, twin_script_command=None, twin_filter=None, compiled_tick_symbol=None):
    """Returns [(relpath, old_text_or_None, new_text)] without writing."""
    if not ID.fullmatch(module_id or ""):
        raise GenError("module id: lowercase letters, digits and _ (letter first, <= 48)")
    if title and ("\n" in title or "\r" in title):
        raise GenError("module title must fit one line")
    project = pathlib.Path(project)
    rules_path = project / "rules.json"
    if not rules_path.is_file():
        raise GenError("project has no rules.json")
    fledge = _language(project, module_id, fledge, logic)
    flat = project / "native" / f"{module_id}.twin.fdg"
    if flat.exists() or flat.is_symlink():
        raise GenError(f"ambiguous Fledge twin for {module_id}: move the flat twin before regenerating")
    if not fledge and (command is not None or twin_command is not None):
        raise GenError("--command and --twin-command require --fledge")
    if not fledge and (twin_script_command is not None or twin_filter is not None):
        raise GenError("--twin-script-command and --twin-filter require --fledge")
    if not fledge and compiled_tick_symbol is not None:
        raise GenError("--compiled-tick-symbol requires --fledge")
    if fledge and logic:
        raise GenError("--logic-setup and --logic-tick are C++ only, use --twin-tick for Fledge")
    names = [p["name"] for p in params]
    if len(set(names)) != len(names):
        raise GenError("duplicate parameter")
    if fledge:
        if __package__:
            from . import fledge_module as renderer
        else:
            import fledge_module as renderer
        layout = _layout(project, module_id, renderer)
        # A split project stores the declaration in the per-module installer.
        # The editable twin has no extern and cannot recover that binding.
        previous = renderer.bound_tick(layout[1].get(module_id, ""))
        if previous is not None:
            if compiled_tick_symbol is not None and compiled_tick_symbol != previous:
                raise GenError("cannot replace an existing compiled tick symbol")
            compiled_tick_symbol = previous
        if compiled_tick_symbol is not None:
            if not isinstance(compiled_tick_symbol, str) or not renderer.TICK_SYMBOL.fullmatch(compiled_tick_symbol):
                raise GenError("--compiled-tick-symbol must match nemi_project_[a-z][a-z0-9_]*")
            if module_id not in layout[1] and twin_tick is None:
                raise GenError("--compiled-tick-symbol requires --twin-tick for a new module")
    name = camel(module_id)
    twin_rel = f"native/{module_id}/{module_id}.twin.fdg"
    old_twin = (project / twin_rel).read_text(encoding="utf-8") if (project / twin_rel).is_file() else None
    tick = None
    if twin_tick is not None:
        if "LOGIC-" in twin_tick:
            raise GenError("twin logic must not contain LOGIC markers")
        if not twin_tick.strip():
            raise GenError("--twin-tick requires a Fledge body returning the state word")
        tick = indent(twin_tick, 4) + "\n"
    elif old_twin is None:
        for folder in (project / "native" / module_id, project / "native"):
            legacy = folder / f"{module_id}.twin.lua"
            if legacy.is_file() and legacy.read_text(encoding="utf-8").strip():
                raise GenError("existing Lua twin: port it to Fledge explicitly with --twin-tick")
    twin = render_twin(module_id, title or name, params, tick or "    return state\n")
    if fledge:
        twin = f"// {title or name}: Fledge twin of native/project_native.fdg.\n" + twin.split("\n", 1)[1]
    if old_twin is not None:
        twin = update_twin(old_twin, twin, tick)
    if "\0" in twin or len(twin.encode()) > 262144:
        raise GenError("invalid Fledge twin: no NUL bytes and at most 262144 bytes")
    old_rules = rules_path.read_text(encoding="utf-8")
    if fledge:
        return standalone(project, module_id, params, twin_rel, old_twin, twin, old_rules, command,
                          twin_command, twin_script_command, twin_filter, layout, renderer, compiled_tick_symbol)
    new_rules = add_to_rules(old_rules, module_id, {p["name"]: config_value(p) for p in params})
    cpp_rel = f"native/{module_id}/{name}Module.cpp"
    cmake_rel = f"native/{module_id}/CMakeLists.txt"
    old_cpp = (project / cpp_rel).read_text(encoding="utf-8") if (project / cpp_rel).is_file() else None
    regions = _cpp_regions(module_id, old_cpp) if old_cpp is not None else {}
    for k, v in (logic or {}).items():
        if k not in MARKERS:
            raise GenError(f"unknown logic region {k}")
        if "LOGIC-" in v:
            raise GenError("logic text must not contain LOGIC markers")
        regions[k] = indent(v) + "\n"
    cpp = render_cpp(module_id, title or name, params, regions)
    cmake = render_cmake(module_id)
    old_cmake = (project / cmake_rel).read_text(encoding="utf-8") if (project / cmake_rel).is_file() else None
    # engine/game/native/Build.cmake builds <project>/native/CMakeLists.txt: list the module there (created if missing).
    top_rel = "native/CMakeLists.txt"
    old_top = (project / top_rel).read_text(encoding="utf-8") if (project / top_rel).is_file() else None
    new_top = add_subdirectory(old_top, module_id)
    changes = []
    for rel, old, new in ((top_rel, old_top, new_top), (cmake_rel, old_cmake, cmake), (cpp_rel, old_cpp, cpp),
                          (twin_rel, old_twin, twin), ("rules.json", old_rules, new_rules)):
        if old != new:
            changes.append((rel, old, new))
    return changes


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="command", required=True)
    n = sub.add_parser("new", help="generate or regenerate a module")
    n.add_argument("--project", required=True)
    n.add_argument("--id", required=True)
    n.add_argument("--title")
    language = n.add_mutually_exclusive_group()
    language.add_argument("--fledge", action="store_true", default=None, help="select standalone Fledge (default for new projects)")
    language.add_argument("--cpp", dest="fledge", action="store_false", help="generate a C++ module and its Fledge twin")
    n.add_argument("--param", action="append", default=[])
    n.add_argument("--logic-setup")
    n.add_argument("--logic-tick")
    n.add_argument("--twin-tick", help="Fledge tick body including return, with now, second, third and state as long")
    n.add_argument("--compiled-tick-symbol", help="trusted nemi_project_ C ABI tick for --fledge (four int64_t inputs and int64_t return)")
    n.add_argument("--command", type=int, help="native command number for a Fledge module")
    n.add_argument("--twin-command", help="direct command body returning the new order state, with word(i) inputs")
    n.add_argument("--twin-script-command", help="boolean script command body using name, word(i) and tick state")
    n.add_argument("--twin-filter", help="boolean command filter body using word(i) and tick state (name is empty)")
    n.add_argument("--bundle")
    n.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    try:
        logic = {}
        if a.logic_setup:
            logic["SETUP"] = pathlib.Path(a.logic_setup).read_text(encoding="utf-8")
        if a.logic_tick:
            logic["TICK"] = pathlib.Path(a.logic_tick).read_text(encoding="utf-8")
        twin_tick = pathlib.Path(a.twin_tick).read_text(encoding="utf-8") if a.twin_tick else None
        direct = pathlib.Path(a.twin_command).read_text(encoding="utf-8") if a.twin_command else None
        script = pathlib.Path(a.twin_script_command).read_text(encoding="utf-8") if a.twin_script_command else None
        filter_body = pathlib.Path(a.twin_filter).read_text(encoding="utf-8") if a.twin_filter else None
        changes = generate(a.project, a.id, [parse_param(p) for p in a.param], a.title, logic, twin_tick,
                           fledge=a.fledge, command=a.command, twin_command=direct,
                           twin_script_command=script, twin_filter=filter_body, compiled_tick_symbol=a.compiled_tick_symbol)
        if a.bundle:
            pathlib.Path(a.bundle).write_text(json.dumps(bundle(changes), indent=1) + "\n", encoding="utf-8")
        if not a.dry_run:
            for rel, _, new in changes:
                path = pathlib.Path(a.project) / rel
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(new, encoding="utf-8")
    except (GenError, OSError) as e:
        print(f"native_module: {e}", file=sys.stderr)
        return 2
    print(json.dumps({"module": a.id, "files": [rel for rel, _, _ in changes], "written": not a.dry_run}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
