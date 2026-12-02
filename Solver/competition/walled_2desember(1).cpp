#include "nqueens.h"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct HSeg { int row, mask; };
struct VSeg { int col, r1, r2; };
struct RowMask { unsigned short r[12]; };

char getCell(int r, int c, bool transposed, const vector<string>& grid) {
    return transposed ? grid[c][r] : grid[r][c];
}

int countNeighbors(int N, int r, int c, bool transposed, const vector<string>& grid, const RowMask& mask) {
    int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    int cnt = 0;
    for (int d = 0; d < 8; d++) {
        for (int rr = r + dr[d], cc = c + dc[d]; rr >= 0 && rr < N && cc >= 0 && cc < N; rr += dr[d], cc += dc[d]) {
            if (getCell(rr, cc, transposed, grid) == 'W') break;
            if (!(mask.r[rr] & (1 << cc))) cnt++;
        }
    }
    return cnt;
}

bool hasFreeNeighbor(int N, int r, int c, bool transposed, const vector<string>& grid, const RowMask& mask) {
    int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    for (int d = 0; d < 8; d++) {
        for (int rr = r + dr[d], cc = c + dc[d]; rr >= 0 && rr < N && cc >= 0 && cc < N; rr += dr[d], cc += dc[d]) {
            if (getCell(rr, cc, transposed, grid) == 'W') break;
            if (!(mask.r[rr] & (1 << cc))) return true;
        }
    }
    return false;
}

void placeQueenMask(int N, int r, int c, bool transposed, const vector<string>& grid, RowMask& mask) {
    int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    mask.r[r] |= (1 << c);
    for (int d = 0; d < 8; d++) {
        for (int rr = r + dr[d], cc = c + dc[d]; rr >= 0 && rr < N && cc >= 0 && cc < N; rr += dr[d], cc += dc[d]) {
            if (getCell(rr, cc, transposed, grid) == 'W') break;
            mask.r[rr] |= (1 << cc);
        }
    }
}

int greedyBest(int N, const vector<HSeg>& hSegs, RowMask mask, bool transposed, const vector<string>& grid) {
    int cnt = 0;
    bool used[72] = {};
    while (true) {
        int pick = -1, minChoice = N + 1, pickMask = 0;
        for (int i = 0; i < (int)hSegs.size(); i++) {
            if (used[i]) continue;
            int avail = hSegs[i].mask & ~mask.r[hSegs[i].row];
            if (avail) {
                int c = __builtin_popcount(avail);
                if (c < minChoice) { minChoice = c; pick = i; pickMask = avail; }
            }
        }
        if (pick == -1) break;
        used[pick] = true;
        int r = hSegs[pick].row, bestC = -1, minDeg = N * N;
        while (pickMask) {
            int bit = pickMask & -pickMask;
            pickMask &= pickMask - 1;
            int c = __builtin_ctz(bit);
            int deg = countNeighbors(N, r, c, transposed, grid, mask);
            if (deg < minDeg) { minDeg = deg; bestC = c; }
        }
        cnt++;
        placeQueenMask(N, r, bestC, transposed, grid, mask);
    }
    return cnt;
}

void backtrack(int N, bool transposed, const vector<string>& grid,
               const vector<HSeg>& hSegs, const vector<VSeg>& vSegs,
               RowMask mask, bool usedH[], int cur,
               vector<pair<int, int>>& board, int& best, size_t& solCount,
               bool simpan, vector<vector<pair<int, int>>>& solutions) {
    int availH = 0, pick = -1, minChoice = N + 1, pickAvail = 0;
    bool isIsolated = false;

    for (int i = 0; i < (int)hSegs.size(); i++) {
        if (usedH[i]) continue;
        int avail = hSegs[i].mask & ~mask.r[hSegs[i].row];
        if (avail) {
            availH++;
            int c = __builtin_popcount(avail);
            if (c == 1) {
                int col = __builtin_ctz(avail), r = hSegs[i].row;
                if (!hasFreeNeighbor(N, r, col, transposed, grid, mask)) {
                    pick = i;
                    pickAvail = avail;
                    isIsolated = true;
                    break;
                }
            }
            if (c < minChoice) { minChoice = c; pick = i; pickAvail = avail; }
        }
    }

    if (pick == -1) {
        if (!simpan) {
            if (cur > best) { best = cur; solCount = 1; }
            else if (cur == best) solCount++;
        } else if (cur == best) {
            solutions.push_back(board);
        }
        return;
    }

    int availV = 0;
    if (!isIsolated) {
        if (cur + availH < best) return;
        for (int i = 0; i < (int)vSegs.size(); i++) {
            int bitC = 1 << vSegs[i].col;
            for (int rr = vSegs[i].r1; rr <= vSegs[i].r2; rr++) {
                if (!(mask.r[rr] & bitC)) { availV++; break; }
            }
        }
        if (cur + availV < best) return;
    }

    usedH[pick] = true;
    int r = hSegs[pick].row;
    int tmp = pickAvail;

    while (tmp) {
        int bit = tmp & -tmp;
        tmp &= tmp - 1;
        int c = __builtin_ctz(bit);

        RowMask nxt = mask;
        placeQueenMask(N, r, c, transposed, grid, nxt);
        if (simpan) board.push_back({r, c});
        backtrack(N, transposed, grid, hSegs, vSegs, nxt, usedH, cur + 1, board, best, solCount, simpan, solutions);
        if (simpan) board.pop_back();
    }

    if (!isIsolated && cur + min(availH - 1, availV) >= best) {
        mask.r[r] |= hSegs[pick].mask;
        backtrack(N, transposed, grid, hSegs, vSegs, mask, usedH, cur, board, best, solCount, simpan, solutions);
    }

    usedH[pick] = false;
}

vector<vector<pair<int, int>>> solveWalled(int n, const vector<string>& grid) {
    vector<vector<pair<int, int>>> solutions;
    if (n <= 0 || n > 12) return solutions;

    int hCnt = 0, vCnt = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != '.') continue;
            if (c == 0 || grid[r][c - 1] == 'W') hCnt++;
            if (r == 0 || grid[r - 1][c] == 'W') vCnt++;
        }
    }

    bool transposed = (vCnt < hCnt);
    vector<HSeg> hSegs;
    vector<VSeg> vSegs;
    hSegs.reserve(transposed ? vCnt : hCnt);
    vSegs.reserve(transposed ? hCnt : vCnt);

    RowMask init = {};
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (getCell(r, c, transposed, grid) != '.') {
                init.r[r] |= (1 << c);
                continue;
            }
            if (c == 0 || getCell(r, c - 1, transposed, grid) == 'W') {
                int m = 0;
                for (int k = c; k < n && getCell(r, k, transposed, grid) == '.'; k++) m |= (1 << k);
                hSegs.push_back({r, m});
            }
            if (r == 0 || getCell(r - 1, c, transposed, grid) == 'W') {
                int r2 = r;
                while (r2 + 1 < n && getCell(r2 + 1, c, transposed, grid) == '.') r2++;
                vSegs.push_back({c, r, r2});
            }
        }
    }

    bool usedH[72] = {};
    int best = greedyBest(n, hSegs, init, transposed, grid);
    size_t solCount = 0;
    vector<pair<int, int>> board;

    backtrack(n, transposed, grid, hSegs, vSegs, init, usedH, 0, board, best, solCount, false, solutions);
    solutions.reserve(solCount);
    board.reserve(best > 0 ? best : 0);
    backtrack(n, transposed, grid, hSegs, vSegs, init, usedH, 0, board, best, solCount, true, solutions);

    if (transposed) {
        for (size_t i = 0; i < solutions.size(); i++) {
            for (size_t j = 0; j < solutions[i].size(); j++) {
                swap(solutions[i][j].first, solutions[i][j].second);
            }
        }
    }

    return solutions;
}
