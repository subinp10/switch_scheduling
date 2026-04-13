/**
 * voq_optimal.cpp
 * VOQ + exhaustive search for maximum bipartite matching.
 * Prints matchings each slot. Also writes optimal_backlog.csv and optimal_result.txt.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <algorithm>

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

int voq[N_PORTS][N_PORTS];
int best_match[N_PORTS];
int curr_match[N_PORTS];

void search(int inp, bool used_out[], int &best_val, int curr_val) {
    if (inp == N_PORTS) {
        if (curr_val > best_val) {
            best_val = curr_val;
            memcpy(best_match, curr_match, sizeof(curr_match));
        }
        return;
    }
    // unmatched
    curr_match[inp] = -1;
    search(inp+1, used_out, best_val, curr_val);
    // try each output
    for (int out = 0; out < N_PORTS; out++) {
        if (!used_out[out] && voq[inp][out] > 0) {
            used_out[out] = true;
            curr_match[inp] = out;
            search(inp+1, used_out, best_val, curr_val+1);
            used_out[out] = false;
        }
    }
}

int get_best_matching(int match[N_PORTS]) {
    bool used[N_PORTS] = {false};
    int best_val = -1;
    search(0, used, best_val, 0);
    memcpy(match, best_match, sizeof(best_match));
    return best_val;
}

int main() {
    memset(voq, 0, sizeof(voq));
    size_t pkt_idx = 0;
    int time = 0;
    int total_sent = 0;

    // Output files for graphs
    ofstream csv("optimal_backlog.csv");
    csv << "time,backlog\n";
    ofstream res("optimal_result.txt");

    cout << "========== Part 2: VOQ with Optimal Matching ==========\n";

    while (total_sent < (int)trace.size()) {
        // Insert arrivals
        while (pkt_idx < trace.size() && trace[pkt_idx].arrival <= time) {
            Packet &p = trace[pkt_idx];
            voq[p.src][p.dst]++;
            pkt_idx++;
        }

        int match[N_PORTS];
        int sent_this = get_best_matching(match);
        if (sent_this > 0) {
            cout << "Time slot " << time << " matching: ";
            for (int i = 0; i < N_PORTS; i++) {
                if (match[i] != -1) {
                    cout << "I" << i << "->O" << match[i] << " ";
                    voq[i][match[i]]--;
                    total_sent++;
                } else {
                    cout << "I" << i << "->- ";
                }
            }
            cout << "\n";
        } else {
            cout << "Time slot " << time << " matching: (idle)\n";
        }

        // Compute backlog
        int backlog = 0;
        for (int i = 0; i < N_PORTS; i++)
            for (int j = 0; j < N_PORTS; j++)
                backlog += voq[i][j];
        csv << time << "," << backlog << "\n";

        time++;
    }

    int total_time = time;
    cout << "\nTotal service time (optimal) = " << total_time << "\n";
    res << total_time << endl;
    csv.close();
    res.close();

    return 0;
}