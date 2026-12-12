import argparse,json
def diagnose(fault=False):
    regs={"chip_id":0x1234,"status":0 if fault else 1}
    mem=bytearray(range(64))
    checks={"chip_id":regs["chip_id"]==0x1234,"ready":bool(regs["status"]),"memory":sum(mem)==2016}
    return {"registers":regs,"checks":checks,"passed":all(checks.values())}
if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--fault",action="store_true")
    r=diagnose(p.parse_args().fault)
    print(json.dumps(r,indent=2))
    raise SystemExit(not r["passed"])
