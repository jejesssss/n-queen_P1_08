#include "nqueens.h"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Seg { int a, mask; };
struct State { int row[12], col[12]; };

int greedyBest(int N, const vector<Seg>& hSegs, State st, const int qRow[][12][12]) {
    int cnt = 0;
    bool used[144] = {};
    while (true) {
        int pick = -1, minChoice = N + 1, pickMask = 0;
        for (int i = 0; i < (int)hSegs.size(); i++) {
            if (used[i]) continue;
            int avail = hSegs[i].mask & ~st.row[hSegs[i].a];
            if (avail) {
                int c = __builtin_popcount(avail);
                if (c < minChoice) {
                    minChoice = c;
                    pick = i;
                    pickMask = avail;
                }
            }
        }
        if (pick == -1) break;
        used[pick] = true;
        int r = hSegs[pick].a, bestC = -1, minDeg = N * N;
        while (pickMask) {
            int bit = pickMask & -pickMask;
            pickMask &= pickMask - 1;
            int c = __builtin_ctz(bit), deg = 0;
            for (int rr = 0; rr < N; rr++) {
                deg += __builtin_popcount(qRow[r][c][rr] & ~st.row[rr]);
            }
            if (deg < minDeg) { minDeg = deg; bestC = c; }
        }
        cnt++;
        st.row[r] |= (1 << bestC);
        for (int rr = 0; rr < N; rr++) st.row[rr] |= qRow[r][bestC][rr];
    }
    return cnt;
}

void backtrack(int N, const vector<Seg>& hSegs, const vector<Seg>& vSegs,
               State st, bool usedH[], const int qRow[][12][12], const int qCol[][12][12],
               vector<pair<int, int>>& board, int& best, vector<vector<pair<int, int>>>& solutions) {
    int cur = board.size();
    int availH = 0, pick = -1, minChoice = N + 1, pickAvail = 0;
    bool isIsolated = false;

    for (int i = 0; i < (int)hSegs.size(); i++) {
        if (usedH[i]) continue;
        int avail = hSegs[i].mask & ~st.row[hSegs[i].a];
        if (avail) {
            availH++;
            int c = __builtin_popcount(avail);
            if (c == 1) {
                int col = __builtin_ctz(avail), r = hSegs[i].a;
                bool hasNbr = false;
                for (int rr = 0; rr < N; rr++) {
                    if (qRow[r][col][rr] & ~st.row[rr]) { hasNbr = true; break; }
                }
                if (!hasNbr) {
                    pick = i;
                    pickAvail = avail;
                    isIsolated = true;
                    break;
                }
            }
            if (c < minChoice) {
                minChoice = c;
                pick = i;
                pickAvail = avail;
            }
        }
    }

    if (pick == -1) {
        if (cur > best) { best = cur; solutions.clear(); }
        if (cur == best) solutions.push_back(board);
        return;
    }

    int availV = 0;
    if (!isIsolated) {
        if (cur + availH < best) return;
        for (int i = 0; i < (int)vSegs.size(); i++) {
            if (vSegs[i].mask & ~st.col[vSegs[i].a]) availV++;
        }
        if (cur + availV < best) return;
    }

    usedH[pick] = true;
    int r = hSegs[pick].a;
    int tmp = pickAvail;

    while (tmp) {
        int bit = tmp & -tmp;
        tmp &= tmp - 1;
        int c = __builtin_ctz(bit);

        State nxt = st;
        nxt.row[r] |= (1 << c);
        nxt.col[c] |= (1 << r);
        for (int k = 0; k < N; k++) {
            nxt.row[k] |= qRow[r][c][k];
            nxt.col[k] |= qCol[r][c][k];
        }
        board.push_back({r, c});
        backtrack(N, hSegs, vSegs, nxt, usedH, qRow, qCol, board, best, solutions);
        board.pop_back();
    }

    if (!isIsolated && cur + min(availH - 1, availV) >= best) {
        st.row[r] |= hSegs[pick].mask;
        int m = hSegs[pick].mask;
        while (m) {
            int bit = m & -m;
            m &= m - 1;
            st.col[__builtin_ctz(bit)] |= (1 << r);
        }
        backtrack(N, hSegs, vSegs, st, usedH, qRow, qCol, board, best, solutions);
    }

    usedH[pick] = false;
}

vector<vector<pair<int, int>>> solveWalled(int n, const vector<string>& grid) {
    vector<vector<pair<int, int>>> solutions;
    if (n <= 0 || n > 12) return solutions;

    vector<Seg> hSegs, vSegs;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != '.') continue;
            if (c == 0 || grid[r][c - 1] == 'W') {
                int m = 0;
                for (int k = c; k < n && grid[r][k] == '.'; k++) m |= (1 << k);
                hSegs.push_back({r, m});
            }
            if (r == 0 || grid[r - 1][c] == 'W') {
                int m = 0;
                for (int k = r; k < n && grid[k][c] == '.'; k++) m |= (1 << k);
                vSegs.push_back({c, m});
            }
        }
    }

    bool transposed = false;
    vector<string> workGrid = grid;
    if (vSegs.size() < hSegs.size()) {
        transposed = true;
        swap(hSegs, vSegs);
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) workGrid[r][c] = grid[c][r];
        }
    }

    int qRow[12][12][12] = {}, qCol[12][12][12] = {};
    State init = {};
    int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (workGrid[r][c] != '.') {
                init.row[r] |= (1 << c);
                init.col[c] |= (1 << r);
                continue;
            }
            for (int d = 0; d < 8; d++) {
                for (int rr = r + dr[d], cc = c + dc[d]; rr >= 0 && rr < n && cc >= 0 && cc < n && workGrid[rr][cc] != 'W'; rr += dr[d], cc += dc[d]) {
                    qRow[r][c][rr] |= (1 << cc);
                    qCol[r][c][cc] |= (1 << rr);
                }
            }
        }
    }

    bool usedH[144] = {};
    int best = greedyBest(n, hSegs, init, qRow);
    vector<pair<int, int>> board;
    board.reserve(hSegs.size());
    backtrack(n, hSegs, vSegs, init, usedH, qRow, qCol, board, best, solutions);

    if (transposed) {
        for (int i = 0; i < (int)solutions.size(); i++) {
            for (int j = 0; j < (int)solutions[i].size(); j++) {
                swap(solutions[i][j].first, solutions[i][j].second);
            }
        }
    }

    return solutions;
}
