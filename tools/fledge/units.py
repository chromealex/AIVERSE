"""Cuts the C that the Fledge compiler writes into one file into a unit for each area of the engine (generate.py).

One file of 50 MB took one core five minutes for every change. The runtime of Fledge is made for programs in several units: its state is in one
of them, and each unit has the functions it uses. Each unit here has what its exports need, so a change of one area is compiled again and seen
in the diff only there. For that the numbers that the compiler counts through the whole program are counted within functions, and names and source files
get numbers from what they are, not from what comes before them."""
import bisect
import hashlib
import re

PROGRAM = re.compile(r"^typedef struct S_\w+ S_\w+;$", re.M)
WORD = re.compile(r"[A-Za-z_]\w*")
ATTRIBUTE = re.compile(r"__attribute__\(\((?:[^()]|\([^()]*\))*\)\)")
NOTE = re.compile(r"\s*(//.*|/\*[^*]*\*/)$")
LINE = 1 << 24
SLOTS = 8192  # for source files
# GCC takes no `noinline` beside gnu_inline: each function with a check got the whole text of a panic, a third more code. Goes when the
# compiler writes it so itself.
FAR = """#if defined(TN_UNIT)
#define TN_FAR extern inline __attribute__((gnu_inline, noinline))
"""
FAR_IN_UNITS = FAR.replace("(TN_UNIT)", "(TN_UNIT) && defined(__clang__)") + """#elif defined(TN_UNIT)
#define TN_FAR static __attribute__((unused, noinline))
"""


def chunks(code):
    """The declarations and definitions of the program, each with the layout checks behind it."""
    found, part, depth, conditions = [], [], 0, 0
    for line in code.split("\n"):
        if not part and (not line or line.startswith(("_Static_assert(", "FL_STATIC_ASSERT("))):
            if found and line:
                found[-1] += "\n" + line
            continue
        part.append(line)
        text = line.lstrip()
        directive = text.startswith("#")
        if directive:
            conditions += text.startswith("#if") - text.startswith("#endif")
        else:
            depth += line.count("{") - line.count("}")
        text = NOTE.sub("", text)
        if depth or conditions or line.endswith("\\"):
            continue
        if directive or not text or text.endswith((";", "}")) or line.startswith("TN_"):
            text = "\n".join(part)
            if text.startswith("enum") and found:
                found[-1] += "\n" + text
            else:
                found.append(text)
            part = []
    if part:
        raise ValueError(f"no end found for: {part[0][:100]}")
    return found


def defined(chunk):
    """The names that a chunk gives to others."""
    if chunk.startswith("#if"):
        return {name for part in chunks("\n".join(line for line in chunk.split("\n") if not re.match(r"#(if|el|endif)", line))) for name in defined(part)}
    if chunk.startswith("#define "):
        return {WORD.match(chunk, 8)[0]}
    names = set()
    if values := re.search(r"^enum \{([^}]*)\};", chunk, re.M):
        names.update(re.findall(r"(\w+) =", values[1]))
    first = NOTE.sub("", ATTRIBUTE.sub("", chunk.split("\n", 1)[0]))
    if first.startswith("TN_"):
        return {WORD.search(first, first.index("("))[0]}
    if first.startswith("typedef"):
        if "{" not in first and (function := re.search(r"\(\*(\w+)\)\(", first)):
            return names | {function[1]}
        return names | {re.search(r"(\w+)\s*;", first[first.rfind("}") if "}" in first else 0:])[1]}
    if structure := re.match(r"(?:struct|union) (\w+) \{", first):
        return names | {structure[1]}
    if data := re.search(r"(\w+)(?:\[\w*\])* = |^extern [^(]*?(\w+)(?:\[\w*\])*;", first.split("(", 1)[0] if first.startswith("static inline") else first):
        if "(" not in first[:data.start(1) if data[1] else data.start(2)]:
            return names | {data[1] or data[2]}
    if function := re.search(r"(\w+)\(", first):
        return names | {function[1]}
    return names


def split_header(code):
    """The program and, apart from it, the start of the C header in it, which every unit needs."""
    first = code.index("/* nemi_fdg.h: ")
    end = code.index("\n", code.index("FL_STATIC_ASSERT(FL_ALIGNOF(fl_str)")) + 1
    tail = "#ifdef __cplusplus\n}\n#endif\n#endif\n"
    last = code.index(tail, end)
    return code[:first] + code[end:last] + code[last + len(tail):], code[first:end] + tail


# ---- names and places that do not change with other areas

def tag(text):
    return hashlib.sha1(text.encode()).hexdigest()[:8]


FILES = re.compile(r"(const char tn_prog_files\[\] = \{)([ 0-9,]*)(\};)")
COUNTED = {"t", "it", "l", "d", "o", "p", "i", "m"}  # what the compiler names with the number it counts on; others from 1000 on
LOCAL = re.compile(r"([a-zA-Z]+?)(\d+)((?:_\d+)?)")
MODULE = re.compile(r"\b((?:\w*_)?S_|f_0init)(\d+)(?![0-9A-Za-z])")
PLACE = re.compile(r"(?<=[ (])\d{8,10}(?=[,)])")
NUMBERED = re.compile(r"\b[A-Za-z_]+\d\w*")
FUNCTION = re.compile(r"^static [^;{]*?\bf_\w+\([^;{]*\) ?\{", re.M)


def source_files(code):
    """The names of the source files. A place in one is LINE * (its number here, counted from 1) + the line."""
    text = bytes(int(n) for n in FILES.search(code)[2].split(",") if n.strip()).decode().rstrip("\0")
    return [line.split(" ", 1)[1].strip('"') for line in text.split("\n") if line]


def slots(files):
    """A number for each file, found from its name: one that is added changes that of no other, but for the few that wanted the same. The first
    one, the root of the library, stays the first."""
    at, taken, seen = {0: 0}, {0}, {}
    for i, name in sorted(enumerate(files[1:], 1), key=lambda f: f[1]):
        seen[name] = seen.get(name, 0) + 1
        slot = int(tag(f"{name} {seen[name]}"), 16) % SLOTS
        while slot in taken:
            slot = (slot + 1) % SLOTS
        taken.add(slot)
        at[i] = slot
    return at


def files_table(files, at):
    names = {slot: files[i] for i, slot in at.items()}
    text = "".join(f'0 "{names.get(slot, "")}"\n' for slot in range(max(names) + 1))
    return ",".join(str(b) for b in text.encode())


def is_place(chunk, at):
    """Whether the number there is an argument of a function of the runtime, which takes the place in the source for its errors."""
    depth, i = 0, at - 1
    while i >= 0:
        if chunk[i] in ")]}":
            depth += 1
        elif chunk[i] in "([{":
            if not depth:
                return chunk[i] == "(" and re.search(r"\btn_\w+$", chunk[max(0, i - 40):i]) is not None
            depth -= 1
        i -= 1
    return False


def instances(parts):
    """Structs of generic types have a number that the compiler counts on. Their fields tell them apart too: number -> what to write for it."""
    found, seen = {}, set()
    for part in parts:
        if structure := re.match(r"struct S_\d+_\w*?__(\d{3,}) \{", part):
            new = key = tag(MODULE.sub(r"\1", re.sub(r"__\d{3,}", "", part)) + str(re.findall(r"S_\d+_(\w+?)(?:__\d+)? ", part)))
            count = 1
            while new in seen:
                count += 1
                new = f"{key}_{count}"
            seen.add(new)
            found[structure[1]] = new
    return found


INSTANCE = re.compile(r"__(\d{3,})(?!\w)")


def with_instances(text, found):
    return INSTANCE.sub(lambda match: f"__{found[match[1]]}" if match[1] in found else match[0], text)


def steady(parts, files):
    """The same chunks with names and places that a change elsewhere in the program leaves alone."""
    at = slots(files)
    modules, seen = [], {}
    for name in files:
        base = re.sub(r"\W", "_", re.sub(r"\.fdg$", "", name.split("/")[-1]))
        seen[base] = seen.get(base, 0) + 1
        modules.append(base if seen[base] == 1 else f"{base}{seen[base]}")

    def module(match):
        return f"{match[1]}{modules[int(match[2])]}"

    def place(match):
        value = int(match[0])
        if value < LINE or not is_place(match.string, match.start()):
            return match[0]
        file, line = divmod(value, LINE)
        return str((at[file - 1] + 1) * LINE + line)

    # 1. modules by name, places of the source
    parts = [MODULE.sub(module, part) for part in parts]
    parts = [part if part.startswith("static const") else PLACE.sub(place, part) for part in parts]

    # 2. what stands outside of functions and has a number: texts by what they say, the rest by its function or in its order
    names = [defined(part) for part in parts]
    taken, renamed, dropped, waiting, counts, texts = set().union(*names), {}, set(), [], {}, {}

    def give(name, new):
        if new in taken:
            counts[new] = count = counts.get(new, 1) + 1
            new = f"{new}_{count}"
        taken.add(new)
        renamed[name] = new

    for i, part in enumerate(parts):
        if owner := FUNCTION.match(part):
            owner = re.search(r"\bf_(\w+?)(?:__\d+|_\d{3,})?\(", part)[1]
            for name in waiting:
                give(name, f"{name[0]}_{owner}")
            waiting = []
            continue
        for name in sorted(names[i]):
            if name in renamed:
                continue
            if re.fullmatch(r"(names|s)\d+", name) and part.startswith("static const struct"):
                body = part.replace(name, "s", 1)
                if body in texts:
                    renamed[name] = texts[body]
                    dropped.add(i)
                else:
                    give(name, f"s_{tag(body)}")
                    texts[body] = renamed[name]
            elif result := re.fullmatch(r"(BI_E|B_E|E|V)(\d+)(_\d+)?", name):
                give(name, f"{result[1]}_{tag(re.sub(rf'E{result[2]}|{name}', '', part))}")
            elif re.fullmatch(r"[cwls]\d+", name):
                waiting.append(name)
            elif call := re.fullmatch(r"(fl_tramp|fl_shim)\d+", name):
                give(name, f"{call[1]}_{tag(part.replace(name, ''))}")
            elif instance := re.fullmatch(r"((?:f|S|B_S|BI_S)_\w*?[A-Za-z])_*\d{3,}", name):
                give(name, f"{instance[1]}_n")
    for name in waiting:
        give(name, f"{name[0]}_n")

    # 3. numbers within a function and what stands before it for its loops
    numbers = {}

    def word(match):
        text = match[0]
        if text in renamed:
            return renamed[text]
        local = LOCAL.fullmatch(text)
        if not local or text in taken or not (local[1] in COUNTED or len(local[2]) > 3) or local[1].startswith("tn_"):
            return text
        return f"{local[1]}_{numbers.setdefault(local[2], len(numbers) + 1)}{local[3]}"

    done = []
    for i, part in enumerate(parts):
        if i not in dropped:
            done.append(NUMBERED.sub(word, part))
        if FUNCTION.match(part) or part.startswith("__attribute__") or not part.startswith(("struct c", "static", "TN_")):
            numbers = {}
    return done, files_table(files, at)


def cut(code, areas):
    """The C of one library: the start of all units, {name of a unit: C} with "" for the state of the runtime, and the numbers of generic types for
    `with_instances`, as the header has them too. `areas`: the exports of each unit."""
    files = source_files(code)
    code, header = split_header(code)
    first = PROGRAM.search(code).start()
    start = code[:first].replace("#define TN_ONE\n", "#ifndef TN_UNIT_RT\n#define TN_UNIT\n#endif\n", 1) + header
    start = start.replace(FAR, FAR_IN_UNITS, 1)
    # the units share the state of the runtime with nobody else: found without a table where the engine is a shared library
    start = re.sub(r"^#define (TN_VAR|FDG_SHARED)( extern|)$", r'#define \1\2 __attribute__((visibility("hidden")))', start, flags=re.M)
    parts = chunks(code[first:])
    generic = instances(parts)
    parts, table = steady([with_instances(part, generic) for part in parts], files)
    by_name = {}
    for i, part in enumerate(parts):
        for name in defined(part):
            by_name.setdefault(name, []).append(i)
    exports = {name: i for i, part in enumerate(parts) if part.startswith('__attribute__((visibility("default"') for name in defined(part)}
    needs = [None] * len(parts)

    def unit(roots):
        todo, want = list(roots), set()
        while todo:
            i = todo.pop()
            if i in want:
                continue
            want.add(i)
            if needs[i] is None:
                needs[i] = {j for name in set(WORD.findall(parts[i])) if name in by_name for j in by_name[name]
                            if name not in exports or j != exports[name]}
            todo += needs[i]
        return "\n".join(parts[i] for i in sorted(want)) + "\n"

    given = {name for names in areas.values() for name in names}
    if unknown := given - exports.keys():
        raise ValueError(f"not in the generated C: {', '.join(sorted(unknown))}")
    units = {area: unit(exports[name] for name in names) for area, names in areas.items()}
    rest = [i for name, i in exports.items() if name not in given] + [i for i, part in enumerate(parts) if part.startswith("__attribute__((constructor))")]
    units[""] = FILES.sub(lambda match: match[1] + table + match[3], unit(rest))
    return start, units, generic
