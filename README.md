# Virtual Silicon Bring-Up Toolkit
Educational software model for power-on self-test (POST). C memory diagnostics, C++ simulated MMIO, UART, I2C sensor, flash erase/program restrictions, one-way eFuse programming and bounded DMA copy. Python wraps the native executable and provides a Streamlit fault-injection dashboard.
## Run
```sh
make test
python toolkit.py
python toolkit.py --fault dma
pip install -r requirements.txt
streamlit run dashboard.py
```
Fault runs intentionally exit 1. CI checks nominal operation, each of seven isolated faults, invalid input and dashboard interactions; uploads scenario results as JSON. This is not physical silicon, RTL, cycle-accurate bus emulation or real device programming. UART is a string model and I2C is a register-level stub.
