#include <bits/stdc++.h>
using namespace std;

int N, M, T, I;

vector<vector<char>> grid;
vector<vector<bool>> allowed;

vector<vector<vector<bool>>> valid;

vector<vector<int>> visited;

string currentWord;
string answer = "";

int solutions = 0;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

void dfs(int r, int c, int time) {

    // More than one solution -> no need to continue
    if (solutions > 1)
        return;

    // Add current character
    currentWord += grid[r][c];

    // Complete key found
    if (time == T) {

        solutions++;

        if (solutions == 1)
            answer = currentWord;

        currentWord.pop_back();
        return;
    }

    visited[r][c] = 1;

    for (int k = 0; k < 4; k++) {

        int nr = r + dx[k];
        int nc = c + dy[k];

        if (nr < 0 || nr >= N || nc < 0 || nc >= M)
            continue;

        if (visited[nr][nc])
            continue;

        // Cell must satisfy clues for the next time
        if (!allowed[time + 1][nr * M + nc])
            continue;

        dfs(nr, nc, time + 1);

        if (solutions > 1)
            break;
    }

    visited[r][c] = 0;
    currentWord.pop_back();
}

int main() {

    cin >> N >> M;

    grid.resize(N, vector<char>(M));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> grid[i][j];
        }
    }

    cin >> T;
    cin >> I;

    /*
       allowed[t][cell] tells whether a cell
       can contain the character at time t.

       Initially every cell is allowed.
    */
    allowed.assign(T + 1, vector<bool>(N * M, true));

    for (int clue = 0; clue < I; clue++) {

        int t;
        cin >> t;

        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        // Convert to 0-based indexing
        x1--;
        y1--;
        x2--;
        y2--;

        // The clue says these cells CANNOT be used at time t
        for (int i = x1; i <= x2; i++) {
            for (int j = y1; j <= y2; j++) {
                allowed[t][i * M + j] = false;
            }
        }
    }

    // Check if any time has no possible cell
    for (int t = 1; t <= T; t++) {

        bool possible = false;

        for (int cell = 0; cell < N * M; cell++) {
            if (allowed[t][cell]) {
                possible = true;
                break;
            }
        }

        if (!possible) {
            cout << "Not enough clues";
            return 0;
        }
    }

    visited.assign(N, vector<int>(M, 0));

    /*
       Try every valid cell as the starting position.
    */
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {

            if (!allowed[1][i * M + j])
                continue;

            dfs(i, j, 1);

            if (solutions > 1)
                break;
        }

        if (solutions > 1)
            break;
    }

    if (solutions == 1)
        cout << answer;
    else
        cout << "Not enough clues";

    return 0;
}