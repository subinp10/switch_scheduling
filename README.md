 Network Switch Scheduling Simulation

This project simulates a 3×3 crossbar switch using three scheduling algorithms:
- **FIFO** – standard First‑In First‑Out queuing with Head‑of‑Line (HoL) blocking detection.
- **Optimal VOQ** – Virtual Output Queues with exhaustive search for the maximum bipartite matching each time slot (theoretical optimum).
- **iSLIP** – iterative round‑robin scheduling algorithm used in real switches.

The simulation uses a fixed trace of **18 packets** (`p1`…`p18`) with arrival times 0–5.  
Each program prints step‑by‑step logs (HoL blocking, matchings, iSLIP pointer states) and also writes CSV files for backlog over time, which can be used to generate comparison graphs.

---

## Repository Contents

- `fifo.cpp`      – FIFO simulation + HoL blocking logging
- `voq_optimal.cpp`   – Optimal VOQ with exhaustive matching
- `islip.cpp`     – iSLIP simulation with round‑robin pointers
- `plot_graph.py`    – Python script to generate bar chart and backlog line graph

---

## Requirements

- **C++17** compiler (e.g., `g++` on Linux/macOS, MinGW on Windows)
- **Python 3** with `matplotlib` (for graphs)

Install Python packages:
```bash
pip install matplotlib

compilation

g++ -std=c++17 -o fifo.exe fifo_sim.cpp
g++ -std=c++17 -o voq_optimal.exe voq_optimal.cpp
g++ -std=c++17 -o islip.exe islip_sim.cpp

execute

./fifo_sim
./voq_optimal
./islip_sim


result

Create two output files:

*_backlog.csv – time slot vs. number of packets remaining.

*_result.txt – total service time (slot when switch becomes empty).

Generated files:

fifo_backlog.csv, fifo_result.txt

optimal_backlog.csv, optimal_result.txt

islip_backlog.csv, islip_result.txt

to plot graph

execute
python3 plot_graphs.py

This produces:

total_service_time.png – bar chart comparing total service times.

backlog_over_time.png – line graph of backlog over time for all algorithms.
