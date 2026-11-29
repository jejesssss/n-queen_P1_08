#include "nqueens.h"
#include <vector>
#include <utility>

struct NormalSolver {
    int n;
    unsigned fullMask;
    int currentPos[12]; 
    std::vector<std::vector<int>> solutions;

    void solve(int row, unsigned cols, unsigned diagL, unsigned diagR) {
        // Jika semua ratu sudah diletakkan
        if (row == n) {
            solutions.push_back(std::vector<int>(currentPos, currentPos + n));
            return;
        }

        unsigned avail = fullMask & ~(cols | diagL | diagR);

        while (avail > 0) {
            unsigned bit = avail & (~avail + 1); 
            avail ^= bit;
            currentPos[row] = __builtin_ctz(bit);
            solve(row + 1, 
                  cols | bit, 
                  ((diagL | bit) << 1) & fullMask, 
                  (diagR | bit) >> 1);
        }
    }
};

std::vector<std::vector<int>> solveNQueens(int n) {
    NormalSolver solver;
    solver.n = n;
    solver.fullMask = (1u << n) - 1; 

    if (n > 0) {
        solver.solve(0, 0, 0, 0);
    }
    
    return std::move(solver.solutions);
}