#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<int>> adj;

int start1, start2, destination;
int answer = INT_MAX;

// Store all possible paths as bitmasks
vector<int> paths1, paths2;

void dfs(int current, int dest, int mask, vector<int>& paths) {
    if (current == dest) {
        paths.push_back(mask);
        return;
    }

    for (int next : adj[current]) {
        // Already visited
        if (mask & (1 << next))
            continue;

        dfs(next, dest, mask | (1 << next), paths);
    }
}

int main() {
    cin >> N >> M;

    adj.resize(N + 1);

    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;

        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    cin >> start1 >> start2;
    cin >> destination;

    // Generate all simple paths
    dfs(start1, destination, (1 << start1), paths1);
    dfs(start2, destination, (1 << start2), paths2);

    // Compare every pair of paths
    for (int mask1 : paths1) {
        for (int mask2 : paths2) {

            // Remove destination from both masks
            // because destination is allowed to be common.
            int withoutDest1 = mask1 & ~(1 << destination);
            int withoutDest2 = mask2 & ~(1 << destination);

            // No common town except destination
            if ((withoutDest1 & withoutDest2) == 0) {

                // Number of unique towns visited
                int total = __builtin_popcount(mask1 | mask2);

                answer = min(answer, total);
            }
        }
    }

    if (answer == INT_MAX)
        cout << "Impossible\n";
    else
        cout << answer << '\n';

    return 0;
}