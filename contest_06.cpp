#include <bits/stdc++.h>
using namespace std;

/*
    MisCube
    2 x 2 x 2 Rubik's Cube

    Faces:
    0-3   : Top
    4-7   : Front
    8-11  : Down
    12-15 : Back
    16-19 : Left
    20-23 : Right
*/

struct Vec {
    int x, y, z;

    bool operator==(const Vec& other) const {
        return x == other.x &&
               y == other.y &&
               z == other.z;
    }
};

Vec rotateVec(Vec v, int axis, int sign) {
    Vec r = v;

    if (axis == 0) {
        r.y = -sign * v.z;
        r.z = sign * v.y;
    }
    else if (axis == 1) {
        r.x = sign * v.z;
        r.z = -sign * v.x;
    }
    else {
        r.x = -sign * v.y;
        r.y = sign * v.x;
    }

    return r;
}

int main() {

    // Read 24 stickers
    vector<char> target(24);

    for (int i = 0; i < 24; i++)
        cin >> target[i];

    /*
        Face orientation.

        For every face:
        normal = direction perpendicular to face
        right  = direction of increasing column
        down   = direction of increasing row
    */
    int F[6][9] = {
        { 0, 1, 0,   1, 0, 0,   0, 0, 1 },   // Top
        { 0, 0, 1,   1, 0, 0,   0,-1, 0 },   // Front
        { 0,-1, 0,   1, 0, 0,   0, 0,-1 },   // Down
        { 0, 0,-1,   1, 0, 0,   0, 1, 0 },   // Back
        {-1, 0, 0,   0, 0, 1,   0,-1, 0 },   // Left
        { 1, 0, 0,   0, 0,-1,   0,-1, 0 }    // Right
    };

    // Position and normal of each sticker
    Vec pos[24];
    Vec normal[24];

    for (int f = 0; f < 6; f++) {

        Vec n = {F[f][0], F[f][1], F[f][2]};
        Vec right = {F[f][3], F[f][4], F[f][5]};
        Vec down  = {F[f][6], F[f][7], F[f][8]};

        for (int r = 0; r < 2; r++) {
            for (int c = 0; c < 2; c++) {

                int id = f * 4 + r * 2 + c;

                int sx = 2 * c - 1;
                int sy = 2 * r - 1;

                pos[id] = {
                    n.x + right.x * sx + down.x * sy,
                    n.y + right.y * sx + down.y * sy,
                    n.z + right.z * sx + down.z * sy
                };

                normal[id] = n;
            }
        }
    }

    /*
        moves[move][i] = destination of sticker i

        18 moves:
        6 faces ×
        clockwise
        anticlockwise
        180 degrees
    */
    vector<vector<int>> moves(18, vector<int>(24));

    for (int f = 0; f < 6; f++) {

        Vec faceNormal = {
            F[f][0],
            F[f][1],
            F[f][2]
        };

        int axis;

        if (faceNormal.x != 0)
            axis = 0;
        else if (faceNormal.y != 0)
            axis = 1;
        else
            axis = 2;

        int dir;

        if (axis == 0)
            dir = faceNormal.x;
        else if (axis == 1)
            dir = faceNormal.y;
        else
            dir = faceNormal.z;

        for (int type = 0; type < 3; type++) {

            int moveIndex = f * 3 + type;

            for (int i = 0; i < 24; i++)
                moves[moveIndex][i] = i;

            // Only stickers on this face layer move
            for (int i = 0; i < 24; i++) {

                int coordinate;

                if (axis == 0)
                    coordinate = pos[i].x;
                else if (axis == 1)
                    coordinate = pos[i].y;
                else
                    coordinate = pos[i].z;

                if (coordinate != dir)
                    continue;

                Vec newPos = pos[i];
                Vec newNormal = normal[i];

                if (type == 0) {
                    // Clockwise
                    newPos = rotateVec(newPos, axis, dir);
                    newNormal = rotateVec(newNormal, axis, dir);
                }
                else if (type == 1) {
                    // Anti-clockwise
                    newPos = rotateVec(newPos, axis, -dir);
                    newNormal = rotateVec(newNormal, axis, -dir);
                }
                else {
                    // 180 degrees
                    newPos = rotateVec(newPos, axis, dir);
                    newPos = rotateVec(newPos, axis, dir);

                    newNormal = rotateVec(newNormal, axis, dir);
                    newNormal = rotateVec(newNormal, axis, dir);
                }

                // Find which sticker position now contains it
                for (int j = 0; j < 24; j++) {

                    if (pos[j] == newPos &&
                        normal[j] == newNormal) {

                        moves[moveIndex][i] = j;
                        break;
                    }
                }
            }
        }
    }

    /*
        The 8 corners.

        Each corner consists of 3 stickers.
    */
    int corners[8][3] = {
        {0, 15, 16},
        {1, 14, 21},
        {2, 4, 17},
        {3, 5, 20},

        {6, 8, 19},
        {7, 9, 22},
        {10, 13, 18},
        {11, 12, 23}
    };

    /*
        Create the solved cube.

        Face colors:
        Top    = y
        Front  = r
        Down   = w
        Back   = o
        Left   = b
        Right  = g

        The actual input colors may be shuffled,
        but these are the standard six colors used
        by the problem.
    */
    vector<char> solved(24);

    char faceColor[6] = {
        'y', 'r', 'w', 'o', 'b', 'g'
    };

    for (int f = 0; f < 6; f++) {
        for (int i = 0; i < 4; i++) {
            solved[f * 4 + i] = faceColor[f];
        }
    }

    /*
        possible[state] = twisted corner colors

        Generate every possible cube where exactly
        one corner of the solved cube is twisted.
    */
    unordered_map<string, string> possible;

    for (int c = 0; c < 8; c++) {

        int a = corners[c][0];
        int b = corners[c][1];
        int d = corners[c][2];

        // Two possible orientations
        for (int dir = 0; dir < 2; dir++) {

            vector<char> state = solved;

            if (dir == 0) {
                state[a] = solved[d];
                state[b] = solved[a];
                state[d] = solved[b];
            }
            else {
                state[a] = solved[b];
                state[b] = solved[d];
                state[d] = solved[a];
            }

            vector<char> keyChars = {
                solved[a],
                solved[b],
                solved[d]
            };

            sort(keyChars.begin(), keyChars.end());

            string cornerKey(keyChars.begin(), keyChars.end());

            string stateKey(state.begin(), state.end());

            possible[stateKey] = cornerKey;
        }
    }

    /*
        Apply one cube move.
    */
    auto applyMove = [&](const vector<char>& state,
                         int moveIndex) {

        vector<char> next(24);

        for (int i = 0; i < 24; i++) {
            next[moves[moveIndex][i]] = state[i];
        }

        return next;
    };

    /*
        DFS up to depth 4.

        If target is one of the states generated by
        twisting one corner and then making <= 4 moves,
        we have found the twisted corner.
    */
    bool found = false;
    string answer;

    function<void(const vector<char>&, int)> dfs;

    dfs = [&](const vector<char>& state, int depth) {

        if (found)
            return;

        string stateKey(state.begin(), state.end());

        auto it = possible.find(stateKey);

        if (it != possible.end()) {
            answer = it->second;
            found = true;
            return;
        }

        if (depth == 4)
            return;

        for (int m = 0; m < 18; m++) {

            vector<char> next = applyMove(state, m);

            dfs(next, depth + 1);

            if (found)
                return;
        }
    };

    dfs(target, 0);

    if (found)
        cout << answer << '\n';
    else
        cout << "Not enough clues\n";

    return 0;
}