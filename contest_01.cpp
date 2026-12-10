#include <bits/stdc++.h>
using namespace std;

struct Command {
    int existing;
    int newCube;
    string direction;
};

int main() {
    int N;
    cin >> N;

    vector<Command> commands(N);

    for (int i = 0; i < N; i++) {
        cin >> commands[i].existing
            >> commands[i].newCube
            >> commands[i].direction;
    }

    // Sort by existing cube number, then new cube number
    sort(commands.begin(), commands.end(), [](const Command &a, const Command &b) {
        if (a.existing != b.existing)
            return a.existing < b.existing;
        return a.newCube < b.newCube;
    });

    // cube -> (x, y)
    map<int, pair<int, int>> pos;

    // coordinate -> cube
    map<pair<int, int>, int> grid;

    // The first command's existing cube can be used as the starting cube
    int start = commands[0].existing;
    pos[start] = {0, 0};
    grid[{0, 0}] = start;

    for (auto &cmd : commands) {
        int existing = cmd.existing;
        int newCube = cmd.newCube;

        // If existing cube somehow has not been positioned yet
        if (!pos.count(existing))
            continue;

        int x = pos[existing].first;
        int y = pos[existing].second;

        int nx = x;
        int ny = y;

        if (cmd.direction == "top")
            ny++;
        else if (cmd.direction == "down")
            ny--;
        else if (cmd.direction == "left")
            nx--;
        else if (cmd.direction == "right")
            nx++;

        // If another cube is already there, it gets replaced
        auto cell = make_pair(nx, ny);

        if (grid.count(cell)) {
            int oldCube = grid[cell];
            pos.erase(oldCube);
        }

        // If newCube already existed somewhere else,
        // remove its old position.
        if (pos.count(newCube)) {
            auto oldPos = pos[newCube];
            grid.erase(oldPos);
        }

        pos[newCube] = cell;
        grid[cell] = newCube;
    }

    int target;
    cin >> target;

    if (!pos.count(target)) {
        cout << "-1 -1 -1 -1";
        return 0;
    }

    int x = pos[target].first;
    int y = pos[target].second;

    // Up, Down, Left, Right
    vector<pair<int, int>> directions = {
        {x, y + 1},  // Up
        {x, y - 1},  // Down
        {x - 1, y},  // Left
        {x + 1, y}   // Right
    };

    for (auto p : directions) {
        if (grid.count(p))
            cout << grid[p] << " ";
        else
            cout << -1 << " ";
    }

    return 0;
}