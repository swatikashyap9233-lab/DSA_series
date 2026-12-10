#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    cin.ignore();

    // Graph: station -> connected stations
    unordered_map<string, unordered_set<string>> graph;

    // Read initial connections
    for (int i = 0; i < N; i++) {
        string line;
        getline(cin, line);

        if (line.empty()) {
            i--;
            continue;
        }

        stringstream ss(line);
        string source, station;

        ss >> source;

        while (ss >> station) {
            graph[source].insert(station);
            graph[station].insert(source);
        }
    }

    int Q;
    cin >> Q;
    cin.ignore();

    // Store queries
    vector<string> queries(Q);

    for (int i = 0; i < Q; i++) {
        getline(cin, queries[i]);

        // Handle possible empty lines
        if (queries[i].empty()) {
            i--;
        }
    }

    int R;
    cin >> R;
    cin.ignore();

    // restrictions[source] = set of stations that source cannot visit
    unordered_map<string, unordered_set<string>> restrictions;

    for (int i = 0; i < R; i++) {
        string line;
        getline(cin, line);

        if (line.empty()) {
            i--;
            continue;
        }

        stringstream ss(line);

        string source, restricted;
        ss >> source;

        while (ss >> restricted) {
            restrictions[source].insert(restricted);
        }
    }

    // Process queries
    for (string query : queries) {
        string a, operation, b;

        stringstream ss(query);
        ss >> a >> operation >> b;

        if (operation == "connects") {

            // Add bidirectional connection
            graph[a].insert(b);
            graph[b].insert(a);

        }
        else if (operation == "disconnects") {

            // Remove bidirectional connection
            graph[a].erase(b);
            graph[b].erase(a);

        }
        else if (operation == "to") {

            // BFS from a to b
            queue<string> q;
            unordered_set<string> visited;

            // If destination itself is restricted,
            // the journey is impossible.
            if (restrictions[a].count(b)) {
                cout << "no\n";
                continue;
            }

            q.push(a);
            visited.insert(a);

            bool found = false;

            while (!q.empty()) {
                string current = q.front();
                q.pop();

                if (current == b) {
                    found = true;
                    break;
                }

                for (const string &next : graph[current]) {

                    // Already visited
                    if (visited.count(next))
                        continue;

                    // Source-specific restriction
                    if (restrictions[a].count(next))
                        continue;

                    visited.insert(next);
                    q.push(next);
                }
            }

            if (found)
                cout << "yes\n";
            else
                cout << "no\n";
        }
    }

    return 0;
}