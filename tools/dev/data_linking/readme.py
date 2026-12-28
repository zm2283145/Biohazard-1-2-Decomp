"""drop the README parts and list lines of source files that no longer exist"""
import re,subprocess; from pathlib import Path
F=subprocess.run("git diff --name-only --diff-filter=D origin/main HEAD; git diff --name-only --diff-filter=D",shell=True,capture_output=True,text=True).stdout.split()
by={}
for f in F:
    if Path(f).exists(): continue
    by.setdefault(Path(f).parent/"README.md",[]).append(Path(f).name)
for r,L in by.items():
    if not r.exists(): print("none",r); continue
    s=o=r.read_text()
    for n in L:
        s=re.sub(r"(?ms)^#+ \[?`?"+re.escape(n)+r"`?\]?(?:\([^)\n]*\))?[^\n]*\n.*?(?=^#+ |\Z)","",s)
        s=re.sub(r"(?m)^(?:[*-] |\|)[^\n]*\b"+re.escape(n)+r"\b[^\n]*\n","",s)
    s=s.rstrip("\n")+"\n"
    if s!=o: r.write_text(s)
    print(r,len(o)-len(s),[n for n in L if n in s])
