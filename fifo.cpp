/**
 * fifo_sim.cpp
 * FIFO queues per input. Prints HoL blocking and sent packets.
 * Also writes fifo_backlog.csv and fifo_result.txt for graphs.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

struct Packet {
    string id;
    int arrival;
    int src;
    int dst;
};

vector<Packet> trace = {
    {"p1",0,0,0}, {"p2",0,0,1}, {"p3",0,1,0}, {"p4",0,1,2}, {"p5",0,2,0},
    {"p6",1,0,2}, {"p7",1,2,1}, {"p8",2,1,1}, {"p9",2,2,2}, {"p10",3,0,1},
    {"p11",3,1,0}, {"p12",3,2,1}, {"p13",4,0,0}, {"p14",4,1,2}, {"p15",4,2,2},
    {"p16",5,0,2}, {"p17",5,1,1}, {"p18",5,2,0}
};

const int N_PORTS = 3;

int main() {
    queue<Packet*> fifo[N_PORTS];
    size_t pkt_idx = 0;
    int time = 0;
    bool empty = false;

    // Output files for graphs
    ofstream csv("fifo_backlog.csv");
    csv << "time,backlog\n";
    ofstream res("fifo_result.txt");

    cout << "========== Part 1: FIFO with HoL Blocking ==========\n";

    while (!empty) {
        // Insert arriving packets
        while (pkt_idx < trace.size() && trace[pkt_idx].arrival <= time) {
            Packet *p = &trace[pkt_idx];
            fifo[p->src].push(p);
            pkt_idx++;
        }

        // Determine output owners (lowest input wins)
        int output_owner[N_PORTS];
        for (int i = 0; i < N_PORTS; i++) output_owner[i] = -1;

        // Collect requests
        vector<pair<int,int>> requests;
        for (int i = 0; i < N_PORTS; i++) {
            if (!fifo[i].empty()) {
                int dst = fifo[i].front()->dst;
                requests.push_back({i, dst});
            }
        }

        // Resolve contention and print HoL blocking
        for (auto &req : requests) {
            int inp = req.first;
            int dst = req.second;
            if (output_owner[dst] == -1) {
                output_owner[dst] = inp;
            } else {
                cout << "Time slot " << time << ": HoL blocking: input " << inp
                     << " wants output " << dst << " but it is taken by input "
                     << output_owner[dst] << "\n";
            }
        }

        // Transmit
        cout << "Time slot " << time << ":\n";
        for (int out = 0; out < N_PORTS; out++) {
            if (output_owner[out] != -1) {
                int inp = output_owner[out];
                Packet *p = fifo[inp].front();
                cout << "  Sent packet " << p->id << " (src=" << inp
                     << ", dst=" << out << ")\n";
                fifo[inp].pop();
            }
        }

        // Compute backlog
        int backlog = 0;
        for (int i = 0; i < N_PORTS; i++)
            backlog += fifo[i].size();
        csv << time << "," << backlog << "\n";

        // Check if done
        empty = (pkt_idx == trace.size());
        for (int i = 0; i < N_PORTS && empty; i++)
            if (!fifo[i].empty()) empty = false;
        if (empty) break;
        time++;
    }

    int total_time = time + 1;
    cout << "\n------------------------------------\n";
    cout << "Total service time (switch empty at t = " << total_time << ")\n";

    // Write result file
    res << total_time << endl;
    csv.close();
    res.close();

    return 0;
}