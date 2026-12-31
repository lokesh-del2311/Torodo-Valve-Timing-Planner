
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

struct Puff {
    int valve;
    long long start;
    long long end;
};

int main() {
    map<int, long long> flightTime;
    vector<Puff> puffs;

    // Read valve flight times
    ifstream configFile("data/config/line2_flight.csv");

    if (!configFile.is_open()) {
        cout << "Error: Cannot open line2_flight.csv";
        return 1;
    }

    string line;
    getline(configFile, line);

    while (getline(configFile, line)) {
        stringstream ss(line);
        string valveText, timeText;

        getline(ss, valveText, ',');
        getline(ss, timeText, ',');

        flightTime[stoi(valveText)] = stoll(timeText);
    }

    configFile.close();

    // Read bad grain data
    ifstream grainFile("bad_grains.csv");

    if (!grainFile.is_open()) {
        cout << "Error: Cannot open bad_grains.csv";
        return 1;
    }

    getline(grainFile, line);

    while (getline(grainFile, line)) {
        stringstream ss(line);
        string idText, cameraText, valveText;

        getline(ss, idText, ',');
        getline(ss, cameraText, ',');
        getline(ss, valveText, ',');

        int id = stoi(idText);
        long long cameraTime = stoll(cameraText);
        int valve = stoi(valveText);

        if (flightTime.find(valve) == flightTime.end()) {
            cout << "Invalid valve number: " << valve << endl;
            return 1;
        }

        long long center = cameraTime + flightTime[valve];

        Puff p;
        p.valve = valve;
        p.start = center - 1000;
        p.end = center + 1000;

        puffs.push_back(p);
    }

    grainFile.close();

    // Sort by valve and start time
    sort(puffs.begin(), puffs.end(),
        [](Puff a, Puff b) {
            if (a.valve != b.valve)
                return a.valve < b.valve;
            return a.start < b.start;
        });

    // Merge overlapping puffs of the same valve
    vector<Puff> merged;

    for (Puff p : puffs) {
        if (!merged.empty() &&
            merged.back().valve == p.valve &&
            p.start <= merged.back().end) {

            merged.back().end = max(merged.back().end, p.end);
        }
        else {
            merged.push_back(p);
        }
    }

    // Sort all puffs by time
    sort(merged.begin(), merged.end(),
        [](Puff a, Puff b) {
            return a.start < b.start;
        });

    // Display output
    cout << "\nVALVE TIMING PLANNER OUTPUT\n";
    cout << "--------------------------------\n";

    for (Puff p : merged) {
        cout << "Valve: " << p.valve
             << " | Start: " << p.start
             << " us | End: " << p.end << " us\n";
    }

    // Save output to file
    ofstream outputFile("puffs.csv");

    outputFile << "valve,start_us,end_us\n";

    for (Puff p : merged) {
        outputFile << p.valve << ","
                   << p.start << ","
                   << p.end << "\n";
    }

    outputFile.close();

    cout << "\nOutput saved in puffs.csv\n";

    return 0;
}
