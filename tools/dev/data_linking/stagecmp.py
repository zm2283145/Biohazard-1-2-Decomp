"""stagecmp.py: staged US/PAL results in reg/SLUS_209.84 against origin/main (run in work-link)"""
import csv,io,json,subprocess
T="../linkdata/reg/SLUS_209.84/config/progress/"
g=lambda f:subprocess.run(["git","show","origin/main:config/progress/"+f],capture_output=True,text=True).stdout
for v in("SLES_515.89","SLES_533.19","SLUS_207.65_v1.01","SLUS_207.65_v2.00","SLUS_209.84"):
    a=json.loads(g(v+".objects.json")); b=json.load(open(T+v+".objects.json")); f=lambda o:{(m,x["name"],x["address"],x["size"]) for m in o["modules"] for x in o["modules"][m]["matches"]}
    A,B=f(a),f(b); print(v,"matches",len(A),len(B),"lost",sorted(A-B)[:6],len(A-B),"new",len(B-A))
    rd=lambda t:{tuple(r) for r in csv.reader(io.StringIO(t))}
    a,b=rd(g(v+".functions.csv")),rd(open(T+v+".functions.csv").read()); print("   unmatched list",len(a),len(b),"newly unmatched",sorted(b-a)[:6],len(b-a),"no longer",len(a-b))
