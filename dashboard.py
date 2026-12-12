import streamlit as st
from toolkit import diagnose, FAULTS
st.title("Virtual Silicon Bring-Up Toolkit")
st.caption("Software simulation — no physical hardware")
fault=st.selectbox("Inject fault",FAULTS)
if st.button("Run POST",type="primary"):
    r=diagnose(fault)
    st.metric("Checks passed",f"{sum(r['checks'].values())}/{len(r['checks'])}")
    for name,ok in r["checks"].items():
        (st.success if ok else st.error)(name.upper()+(" PASS" if ok else " FAIL"))
    st.code(r["uart"]);st.json(r)
