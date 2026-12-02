#include "nqueens.h"
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Seg { int a, b, c; };

void markReach(int idx, int attack[], const unsigned char reach[][60], const int reachLen[], int delta) {
    attack[idx] += delta;
    for (int i = 0; i < reachLen[idx]; i++) attack[reach[idx][i]] += delta;
}

bool hasNeighbor(int idx, const int attack[], const unsigned char reach[][60], const int reachLen[]) {
    for (int i = 0; i < reachLen[idx]; i++) {
        if (attack[reach[idx][i]] == 0) return true;
    }
    return false;
}

void backtrack(int N, const vector<Seg>& hSegs, const vector<Seg>& vSegs,
               int attack[], bool usedH[], const unsigned char reach[][60], const int reachLen[],
               vector<pair<int, int>>& board, int& best, vector<vector<pair<int, int>>>& solutions) {
    int cur = board.size();
    int availH = 0, pick = -1, minChoice = N + 1;
    bool isIsolated = false;

    for (int i = 0; i < (int)hSegs.size(); i++) {
        if (usedH[i]) continue;
        int base = hSegs[i].a * N, choices = 0, lastC = -1;
        for (int c = hSegs[i].b; c <= hSegs[i].c; c++) {
            if (attack[base + c] == 0) { choices++; lastC = c; }
        }
        if (choices > 0) {
            availH++;
            if (choices == 1 && !hasNeighbor(base + lastC, attack, reach, reachLen)) {
                pick = i;
                isIsolated = true;
                break;
            }
            if (choices < minChoice) { minChoice = choices; pick = i; }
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
            for (int r = vSegs[i].b; r <= vSegs[i].c; r++) {
                if (attack[r * N + vSegs[i].a] == 0) { availV++; break; }
            }
        }
        if (cur + availV < best) return;
    }

    usedH[pick] = true;
    int r = hSegs[pick].a, base = r * N;

    for (int c = hSegs[pick].b; c <= hSegs[pick].c; c++) {
        if (attack[base + c] == 0) {
            board.push_back({r, c});
            markReach(base + c, attack, reach, reachLen, 1);
            backtrack(N, hSegs, vSegs, attack, usedH, reach, reachLen, board, best, solutions);
            markReach(base + c, attack, reach, reachLen, -1);
            board.pop_back();
        }
    }

    if (!isIsolated && cur + min(availH - 1, availV) >= best) {
        for (int c = hSegs[pick].b; c <= hSegs[pick].c; c++) attack[base + c]++;
        backtrack(N, hSegs, vSegs, attack, usedH, reach, reachLen, board, best, solutions);
        for (int c = hSegs[pick].b; c <= hSegs[pick].c; c++) attack[base + c]--;
    }

    usedH[pick] = false;
}

vector<vector<pair<int, int>>> solveWalled(int n, const vector<string>& grid) {
    vector<vector<pair<int, int>>> solutions;
    if (n <= 0 || n > 15) return solutions;

    int attack[225] = {}, reachLen[225] = {};
    bool usedH[225] = {};
    unsigned char reach[225][60];
    int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    vector<Seg> hSegs, vSegs;

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != '.') continue;
            int idx = r * n + c;
            for (int d = 0; d < 8; d++) {
                for (int rr = r + dr[d], cc = c + dc[d]; rr >= 0 && rr < n && cc >= 0 && cc < n && grid[rr][cc] != 'W'; rr += dr[d], cc += dc[d]) {
                    reach[idx][reachLen[idx]++] = rr * n + cc;
                }
            }
            if (c == 0 || grid[r][c - 1] == 'W') {
                int c2 = c;
                while (c2 + 1 < n && grid[r][c2 + 1] == '.') c2++;
                hSegs.push_back({r, c, c2});
            }
            if (r == 0 || grid[r - 1][c] == 'W') {
                int r2 = r;
                while (r2 + 1 < n && grid[r2 + 1][c] == '.') r2++;
                vSegs.push_back({c, r, r2});
            }
        }
    }

    int best = -1;
    vector<pair<int, int>> board;
    board.reserve(hSegs.size());
    backtrack(n, hSegs, vSegs, attack, usedH, reach, reachLen, board, best, solutions);
    return solutions;
}
