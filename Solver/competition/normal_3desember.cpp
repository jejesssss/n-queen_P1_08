#include "nqueens.h"
#include <vector>

void backtrack(int row, int n, unsigned cols,
               unsigned diag1, unsigned diag2,
               int board[], std::vector<std::vector<int>>& solutions) {

    if (row == n) {
        std::vector<int> temp;

        for (int i = 0; i < n; i++) {
            temp.push_back(board[i]);
        }

        solutions.push_back(temp);
        return;
    }

    for (int col = 0; col < n; col++) {
        unsigned bit = 1u << col;

        if ((cols & bit) == 0 &&
            (diag1 & bit) == 0 &&
            (diag2 & bit) == 0) {

            board[row] = col;

            backtrack(row + 1, n,
                      cols | bit,
                      ((diag1 | bit) << 1) & ((1u << n) - 1),
                      (diag2 | bit) >> 1,
                      board, solutions);
        }
    }
}

std::vector<std::vector<int>> solveNQueens(int n) {
    std::vector<std::vector<int>> solutions;

    if (n <= 0 || n > 12) {
        return solutions;
    }

    int board[12];

    unsigned fullMask = (1u << n) - 1;

    backtrack(0, n, 0, 0, 0, board, solutions);

    return solutions;
}