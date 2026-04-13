import matplotlib.pyplot as plt
import csv

def read_result(fname):
    with open(fname) as f:
        return int(f.read().strip())

def read_backlog(fname):
    times, backlogs = [], []
    with open(fname) as f:
        reader = csv.reader(f)
        next(reader)
        for row in reader:
            times.append(int(row[0]))
            backlogs.append(int(row[1]))
    return times, backlogs

# Read data
fifo_time = read_result("fifo_result.txt")
opt_time = read_result("optimal_result.txt")
islip_time = read_result("islip_result.txt")

fifo_t, fifo_b = read_backlog("fifo_backlog.csv")
opt_t, opt_b = read_backlog("optimal_backlog.csv")
islip_t, islip_b = read_backlog("islip_backlog.csv")

# Bar chart
plt.figure(figsize=(6,4))
methods = ['FIFO', 'Optimal VOQ', 'iSLIP']
times = [fifo_time, opt_time, islip_time]
bars = plt.bar(methods, times, color=['#ff9999','#66b3ff','#99ff99'])
plt.ylabel('Total service time (slots)')
plt.title('Total Service Time Comparison')
for bar, val in zip(bars, times):
    plt.text(bar.get_x()+bar.get_width()/2, bar.get_height()+0.2, str(val),
             ha='center', va='bottom')
plt.savefig('total_service_time.png', dpi=150)
plt.show()

# Line graph
plt.figure(figsize=(10,5))
plt.plot(fifo_t, fifo_b, 'o-', label='FIFO', linewidth=2)
plt.plot(opt_t, opt_b, 's--', label='Optimal VOQ', linewidth=2)
plt.plot(islip_t, islip_b, '^:', label='iSLIP', linewidth=2)
plt.xlabel('Time slot (t)')
plt.ylabel('Packets remaining')
plt.title('Backlog over Time')
plt.legend()
plt.grid(True)
plt.savefig('backlog_over_time.png', dpi=150)
plt.show()