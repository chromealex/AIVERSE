#!/usr/bin/env python3
"""Writes apple/api.fdg and apple/api.c from messages.txt: python3 bind.py. Run `fledge fmt apple/api.fdg` after it. The same idea as
engine/gfx/metal/fledge/bind.py, for windows, input, haptics, speech and plugins of macOS and iOS.

A line of messages.txt is `name = selector arguments -> result`; a line without ` = ` is a comment. The C sends the message, as only a C
compiler knows how each processor takes structs. Arguments, one letter each: o object, p pointer, l NSInteger or NSUInteger, b BOOL, f float,
d double (CGFloat too), z CGPoint or CGSize as two numbers, r CGRect as four. Results: `new` an object the caller owns, `get` one it does not,
l, i (an unsigned short), b, f, d, p, and the structs `pair` (CGPoint, CGSize) and `rect` (CGRect, the insets of an edge); nothing without `->`.
`class Name` before the selector: a message to a class. `alloc` before it: `o` is a class, and a new object of it gets the message."""
from pathlib import Path

HERE = Path(__file__).resolve().parent
LETTERS = {  # C parameter, what is sent, Fledge
    "o": ("void *", "id", "objc.id"), "p": ("void *", "void *", "ptr"), "l": ("int64_t", "int64_t", "long"), "b": ("_Bool", "BOOL", "bool"),
    "f": ("float", "float", "f32"), "d": ("double", "double", "f64")}
STRUCTS = {"z": ("Pair", 2), "r": ("Rect", 4)}
RESULTS = {
    "new": ("void *", "id", "ptr"), "get": ("void *", "id", "ptr"), "l": ("int64_t", "int64_t", "long"), "i": ("int32_t", "uint16_t", "int"),
    "b": ("_Bool", "BOOL", "bool"), "f": ("float", "float", "f32"), "d": ("double", "double", "f64"), "p": ("void *", "void *", "ptr"), "pair": ("Pair", "Pair", "Pair"),
    "rect": ("Rect", "Rect", "Rect"), "": ("void", "void", "")}


def main():
    code, api = [(HERE / "head.c").read_text()], [(HERE / "head.fdg").read_text()]
    for line in (HERE / "messages.txt").read_text().splitlines():
        if " = " not in line or line.startswith("#"):
            continue
        name, _, rest = line.partition(" = ")
        rest, _, result = rest.partition(" -> ")
        words = rest.split()
        of_class = ""
        alloc = words[0] == "alloc"
        if alloc:
            words.pop(0)
        elif words[0] == "class":
            of_class = words[1]
            words = words[2:]
        selector, letters = words[0], words[1] if len(words) > 1 else ""
        parameters, taken, sent, types, given = [], [], [], [], []
        for letter in letters:
            if letter in STRUCTS:
                kind, count = STRUCTS[letter]
                names = [f"a{len(taken) + i}" for i in range(count)]
                types.append(kind)
                sent.append(f"({kind}){{{', '.join(names)}}}")
                letter = "d"
            else:
                names = [f"a{len(taken)}"]
                types.append(LETTERS[letter][1])
                sent.append(f"({LETTERS[letter][1]}){names[0]}")
            for n in names:
                taken.append(f"{LETTERS[letter][0]} {n}".replace("* ", "*"))
                parameters.append(f"{n}: {LETTERS[letter][2]}")
                given.append(n)
        c_result, c_sent, f_result = RESULTS[result.strip()]
        target = f'(id)objc_getClass("{of_class}")' if of_class else "fresh(o)" if alloc else "(id)o"
        send = "SEND_RECT" if c_result == "Rect" else "objc_msgSend"
        value = "" if c_result == "void" else f"return ({c_result})" if c_result != c_sent else "return "
        code.append(f"{c_result} nemi_apple_{name}({', '.join(([] if of_class else ['void *o']) + taken) or 'void'}) {{ SELECTOR(\"{selector}\"); "
                    f"{value}(({c_sent} (*)({', '.join(['id', 'SEL'] + types)})){send})({', '.join([target, 's'] + sent)}); }}\n".replace("* nemi", "*nemi"))
        f_first = [] if of_class else ["o: objc.id"]
        shown = ", ".join(f_first + parameters)
        if result.strip() in ("new", "get"):
            how = "own" if result.strip() == "new" else "take"
            api.append(f'extern fn _{name}({shown}) -> ptr = "nemi_apple_{name}"\n'
                       f'fn {name}({shown}) -> objc.id {{ return objc.{how}(_{name}({", ".join(([] if of_class else ["o"]) + given)})) }}\n')
        else:
            api.append(f'extern fn {name}({shown}){" -> " + f_result if f_result else ""} = "nemi_apple_{name}"\n')
    code.append("#endif\n")
    (HERE / "apple/api.c").write_text("".join(code))
    (HERE / "apple/api.fdg").write_text("".join(api))


if __name__ == "__main__":
    main()
