"""left.py: data bytes not linked, by the unit that holds them"""
import json,collections
for v in("SLPM_654.28","SLPM_656.92"):
    d=json.load(open(f"build/bytematch/{v}_report/report.json")); tot=0; R=[]
    for u in d["units"]:
        m=u["measures"]; n=int(m.get("total_data",0))
        c=int(m.get("complete_data",0)); 
        if n-c: R.append((n-c,u["name"],u.get("metadata",{}).get("source_path"))); tot+=n-c
    R.sort(reverse=True); print(v,tot,len(R)); [print("  ",*r) for r in R[:45]]
