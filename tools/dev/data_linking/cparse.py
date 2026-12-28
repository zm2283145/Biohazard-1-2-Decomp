"""cparse.py: split a data-only C file into top-level items."""
import re
from pathlib import Path
def items(text):
    """[(kind, name, text)] kinds: pp, comment, blank, def, extern, other"""
    out=[]; i=0; n=len(text)
    while i<n:
        if text[i]=="\n": out.append(("blank","","\n")); i+=1; continue
        if text[i] in " \t": i+=1; continue
        if text.startswith("//",i) or text[i]=="#":
            j=i
            while True:
                j=text.find("\n",j); j=n if j<0 else j
                if text[j-1]=="\\" and j<n: j+=1; continue
                break
            out.append(("pp" if text[i]=="#" else "comment","",text[i:j+1])); i=j+1; continue
        if text.startswith("/*",i):
            j=text.index("*/",i)+2
            if text[j:j+1]=="\n": j+=1
            out.append(("comment","",text[i:j])); i=j; continue
        depth=0; j=i; st=[]
        while j<n:
            c=text[j]
            if c=="#" and not text[text.rfind("\n",0,j)+1:j].strip():
                e=j
                while True:
                    e=text.find("\n",e); e=n if e<0 else e
                    if text[e-1]=="\\" and e<n: e+=1; continue
                    break
                w=re.match(r"#\s*(\w+)",text[j:e]); w=w[1] if w else ""
                if w.startswith("if"): st.append(depth)
                elif w in("else","elif"): depth=st[-1] if st else 0
                elif w=="endif" and st: st.pop()
                j=e; continue
            if c in "\"'":
                q=c; j+=1
                while text[j]!=q: j+=2 if text[j]=="\\" else 1
            elif text.startswith("/*",j): j=text.index("*/",j)+1
            elif text.startswith("//",j): j=text.index("\n",j)
            elif c in "{([": depth+=1
            elif c in "})]":
                depth-=1
                if c=="}" and depth==0:
                    m=re.match(r"\s*;",text[j+1:])
                    head=text[i:text.index("{",i)]
                    if not m and "=" not in head and "(" in head: break       # function body
            elif c==";" and depth==0: break
            j+=1
        t=text[i:j+1]; j+=1
        m=re.match(r"[ \t]*(//[^\n]*|/\*[^\n]*?\*/)?[ \t]*\n",text[j:])
        if m: t+=m[0].rstrip("\n"); j+=m.end()
        t=t.rstrip()+"\n"; code=re.sub(r"/\*.*?\*/","",t,flags=re.S)
        head=re.split(r"=|\{",code)[0]
        if re.match(r"\s*extern\b",code): kind="extern"
        elif re.match(r"\s*typedef\b|\s*(struct|union|enum)\s*\w*\s*\{.*\}\s*;\s*$|\s*(struct|union|enum)\s*\w*\s*\{[^=]*;\s*$",code,re.S): kind="other"
        elif "=" in code.split("{")[0] and "(" not in re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)|\(\s*\*[^)]*\)\s*\([^)]*\)","",head): kind="def"
        elif re.search(r"\)\s*$",head) or code.rstrip().endswith("}"): kind="func"
        else: kind="other"
        h=re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)","",head)
        m=re.search(r"\(\s*\*\s*(?:const\s+)?(\w+)",h) or re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*;?\s*$",h)
        out.append((kind,m[1] if m and kind in("def","extern") else "",t)); i=j
    return out
def split_head(t):
    """(type, name, dims, attr) of a declaration or definition"""
    h=re.sub(r"/\*.*?\*/","",t,flags=re.S).split("=")[0].rstrip("; \n"); attr=" ".join(re.findall(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)",h))
    h=re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)","",h).strip(); h=re.sub(r"^extern\s+","",h)
    m=re.match(r"(.*?)(\w+)\s*((?:\[[^\]]*\]\s*)*)$",h,re.S)
    if not m or "(" in h: return (h,None,"",attr)
    return (" ".join(m[1].split()).replace(" *","*"),m[2],"".join(m[3].split()),attr)
