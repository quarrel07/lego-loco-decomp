"""Top-level items of a source file (tools/decomp_match.py uses code_only): split the text into declarations, preprocessor blocks and
function definitions, each with the comments and blank lines in front of it."""
import re

KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if inline int
long register return short signed sizeof static struct switch typedef union unsigned void volatile while class
public private protected virtual operator new delete this template typename namespace using bool true false
__cdecl __stdcall __thiscall __fastcall __declspec __int64 __int8 __int16 __int32 const_cast static_cast
reinterpret_cast dynamic_cast friend explicit mutable""".split())


def lex_end_of_pp(s, i):
    """end (index after the newline) of a preprocessor line starting at i, with backslash continuations"""
    n = len(s)
    while i < n:
        j = s.find("\n", i)
        if j < 0:
            return n
        k = j - 1
        if k >= 0 and s[k] == "\r":
            k -= 1
        if k >= i and s[k] == "\\":
            i = j + 1
            continue
        return j + 1
    return n


def skip_comment_or_string(s, i):
    """if s[i] starts a comment or literal, return its end; else None"""
    c = s[i]
    if s.startswith("//", i):
        j = s.find("\n", i)
        return len(s) if j < 0 else j
    if s.startswith("/*", i):
        j = s.find("*/", i + 2)
        return len(s) if j < 0 else j + 2
    if c in "\"'":
        j = i + 1
        while j < len(s) and s[j] != c:
            j += 2 if s[j] == "\\" else 1
        return j + 1
    return None


def code_only(t):
    """t with comments and literals blanked (same length)"""
    out, i = [], 0
    while i < len(t):
        e = skip_comment_or_string(t, i)
        if e is not None:
            seg = t[i:e]
            out.append(seg[0] + re.sub(r"[^\n]", " ", seg[1:-1]) + seg[-1] if seg[0] in "\"'" and len(seg) >= 2
                       else re.sub(r"[^\n]", " ", seg))
            i = e
        else:
            out.append(t[i])
            i += 1
    return "".join(out)


class Item:
    def __init__(self, kind, lead, text):
        self.kind = kind      # 'pp', 'decl', 'func', 'cond' (#if block)
        self.lead = lead      # comments and blank lines in front
        self.text = text      # the item itself (ends with its newline)
        self.defines = set()
        self.uses = set()
        self.name = None      # function name
        self.addr = None      # registered address (func)
        self.reg = None       # registration item (decl 'DECOMP_X(0x..., name);')

    def full(self):
        return self.lead + self.text

    def __repr__(self):
        return "<%s %s %r>" % (self.kind, self.name, self.text[:40])


def split_items(s):
    items = []
    n = len(s)
    i = 0
    lead_start = 0
    while True:
        # skip blank space and comments at top level: they lead the next item
        while i < n:
            if s[i] in " \t\r\n":
                i += 1
                continue
            if s.startswith("//", i) or s.startswith("/*", i):
                i = skip_comment_or_string(s, i)
                continue
            break
        if i >= n:
            tail = s[lead_start:]
            if tail:
                items.append(Item("tail", tail, ""))
            break
        # start the item at the beginning of its line
        ls = s.rfind("\n", 0, i) + 1
        if s[ls:i].strip():
            ls = i
        lead = s[lead_start:ls]
        st = ls
        if s[i] == "#":
            e = lex_end_of_pp(s, i)
            items.append(Item("pp", lead, s[st:e]))
            i = lead_start = e
            continue
        depth = 0
        j = i
        while j < n:
            e = skip_comment_or_string(s, j)
            if e is not None:
                j = e
                continue
            c = s[j]
            if c == "#" and depth > 0 and s[s.rfind("\n", 0, j) + 1:j].strip() == "":
                j = lex_end_of_pp(s, j)
                continue
            if c in "{(":
                depth += 1
            elif c in "})":
                depth -= 1
                if depth == 0 and c == "}":
                    # a struct's closing brace is followed by ';' or a declarator on the same line
                    k = j + 1
                    while k < n and s[k] in " \t":
                        k += 1
                    if k < n and (s[k] == ";" or s[k].isalnum() or s[k] == "_" or s[k] == "*"):
                        j += 1
                        continue
                    j += 1
                    break
            elif c == ";" and depth == 0:
                j += 1
                break
            j += 1
        # the rest of the line (a trailing comment) belongs to the item
        k = j
        while k < n and s[k] in " \t":
            k += 1
        if s.startswith("//", k):
            k = s.find("\n", k)
            k = n if k < 0 else k
        if k < n and s[k] == "\n":
            k += 1
            j = k
        elif k >= n:
            j = n
        text = s[st:j]
        items.append(Item("code", lead, text))
        i = lead_start = j
    return items
