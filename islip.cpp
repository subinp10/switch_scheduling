/**
 * islip_sim.cpp
 * VOQ + iSLIP algorithm. Prints accepted packets and pointer states.
 * Also writes islip_backlog.csv and islip_result.txt.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <cstring>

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
const int MAX_ITER = 4;

queue<Packet*> voq[N_PORTS][N_PORTS];
int grant_ptr[N_PORTS];   // per output
int accept_ptr[N_PORTS];  // per input
size_t pkt_idx = 0;

void insert_arrivals(int time) {
    while (pkt_idx < trace.size() && trace[pkt_idx].arrival <= time) {
        Packet &p = trace[pkt_idx];
        voq[p.src][p.dst].push(&p);
        pkt_idx++;
    }
}

bool all_empty() {
    for (int i = 0; i < N_PORTS; i++)
        for (int j = 0; j < N_PORTS; j++)
            if (!voq[i][j].empty()) return false;
    return true;
}

void print_pointers(int time, ofstream &csv) {
    cout << "  Grant pointers (outputs): ";
    for (int j = 0; j < N_PORTS; j++) cout << grant_ptr[j] << " ";
    cout << "\n  Accept pointers (inputs): ";
    for (int i = 0; i < N_PORTS; i++) cout << accept_ptr[i] << " ";
    cout << "\n";
}

int main() {
    memset(grant_ptr, 0, sizeof(grant_ptr));
    memset(accept_ptr, 0, sizeof(accept_ptr));

    int time = 0;
    int total_sent = 0;

    // Output files for graphs
    ofstream csv("islip_backlog.csv");
    csv << "time,backlog\n";
    ofstream res("islip_result.txt");

    cout << "========== Part 3: iSLIP Scheduling ==========\n";

    while (total_sent < (int)trace.size() || !all_empty()) {
        insert_arrivals(time);

        bool matched_in[N_PORTS] = {false};
        bool matched_out[N_PORTS] = {false};
        bool accept[N_PORTS][N_PORTS] = {{false}};

        // Run multiple iSLIP iterations
        for (int iter = 0; iter < MAX_ITER; iter++) {
            // Request
            bool request[N_PORTS][N_PORTS] = {{false}};
            for (int i = 0; i < N_PORTS; i++) {
                if (matched_in[i]) continue;
                for (int j = 0; j < N_PORTS; j++) {
                    if (!matched_out[j] && !voq[i][j].empty())
                        request[i][j] = true;
                }
            }

            // Grant
            bool grant[N_PORTS][N_PORTS] = {{false}};
            for (int j = 0; j < N_PORTS; j++) {
                if (matched_out[j]) continue;
                for (int k = 0; k < N_PORTS; k++) {
                    int i = (grant_ptr[j] + k) % N_PORTS;
                    if (request[i][j]) {
                        grant[i][j] = true;
                        break;
                    }
                }
            }

            // Accept
            for (int i = 0; i < N_PORTS; i++) {
                if (matched_in[i]) continue;
                for (int k = 0; k < N_PORTS; k++) {
                    int j = (accept_ptr[i] + k) % N_PORTS;
                    if (grant[i][j]) {
                        accept[i][j] = true;
                        accept_ptr[i] = (j + 1) % N_PORTS;
                        grant_ptr[j] = (i + 1) % N_PORTS;
                        matched_in[i] = true;
                        matched_out[j] = true;
                        break;
                    }
                }
            }
        }

        // Transmit accepted packets
        int sent_this = 0;
        cout << "Time slot " << time << ":\n";
        for (int i = 0; i < N_PORTS; i++) {
            for (int j = 0; j < N_PORTS; j++) {
                if (accept[i][j] && !voq[i][j].empty()) {
                    Packet *p = voq[i][j].front();
                    cout << "  Sent packet " << p->id << " (src=" << i << ", dst=" << j << ")\n";
                    voq[i][j].pop();
                    total_sent++;
                    sent_this++;
                }
            }
        }
        if (sent_this == 0 && !all_empty()) {
            cout << "  No matching found (stalled)\n";
        }
        print_pointers(time, csv);

        // Compute backlog
        int backlog = 0;
        for (int i = 0; i < N_PORTS; i++)
            for (int j = 0; j < N_PORTS; j++)
                backlog += voq[i][j].size();
        csv << time << "," << backlog << "\n";

        time++;
    }

    cout << "\nTotal service time for iSLIP = " << time << "\n";
    res << time << endl;
    csv.close();
    res.close();

    return 0;
}