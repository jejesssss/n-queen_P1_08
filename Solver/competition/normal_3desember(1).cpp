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

    unsigned fullMask = (1u << n) - 1;

    for (int col = 0; col < n; col++) {
        unsigned bit = 1u << col;

        if ((cols & bit) == 0 &&
            (diag1 & bit) == 0 &&
            (diag2 & bit) == 0) {

            board[row] = col;

            backtrack(row + 1, n,
                      cols | bit,
                      ((diag1 | bit) << 1) & fullMask,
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

    for (int col = 0; col < n / 2; col++) {
        std::vector<std::vector<int>> tempSolutions;

        board[0] = col;

        unsigned bit = 1u << col;

        backtrack(1, n, bit,
                  (bit << 1) & fullMask,
                  bit >> 1,
                  board, tempSolutions);

        for (int i = 0; i < (int)tempSolutions.size(); i++) {
            solutions.push_back(tempSolutions[i]);

            std::vector<int> mirror;

            for (int j = 0; j < n; j++) {
                mirror.push_back(n - 1 - tempSolutions[i][j]);
            }

            solutions.push_back(mirror);
        }
    }

    if (n % 2 == 1) {
        int col = n / 2;
        unsigned bit = 1u << col;

        board[0] = col;

        backtrack(1, n, bit,
                  (bit << 1) & fullMask,
                  bit >> 1,
                  board, solutions);
    }

    return solutions;
}