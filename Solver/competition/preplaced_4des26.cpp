#include "nqueens.h"
#include <cstdint>
#include <utility>
#include <vector>

using namespace std;

namespace {

void backtrackPreplaced(int idx, int n, const vector<int> &emptyRows,
                        vector<int> &emptyCols, vector<int> &board,
                        uint64_t usedDiag1, uint64_t usedDiag2,
                        vector<vector<int>> &solutions) {
  int totalEmpty = static_cast<int>(emptyRows.size());

  // Base case: semua empty row sudah terisi
  if (idx == totalEmpty) {
    solutions.push_back(board);
    return;
  }

  int row = emptyRows[idx];

  // Hanya coba col yang masih bebas (dari posisi index rekursi sampai akhir)
  for (int i = idx; i < totalEmpty; ++i) {
    int col = emptyCols[i];

    // Buat "saklar" 1-bit untuk diagonal utama dan anti-diagonal
    uint64_t d1Mask = 1ULL << (row - col + (n - 1));
    uint64_t d2Mask = 1ULL << (row + col);

    // Cek konflik diagonal dalam 1 operasi CPU (O(1))
    if ((usedDiag1 & d1Mask) || (usedDiag2 & d2Mask)) {
      continue;
    }

    // Choose: pasang queen dan pisahkan column terpilih ke posisi idx
    board[row] = col;
    swap(emptyCols[idx], emptyCols[i]);

    // Explore: lanjut ke empty row berikutnya sambil menyalakan bit diagonal
    backtrackPreplaced(idx + 1, n, emptyRows, emptyCols, board,
                       usedDiag1 | d1Mask, usedDiag2 | d2Mask, solutions);

    // Backtrack: kembalikan posisi column agar cabang lain tetap bersih
    swap(emptyCols[idx], emptyCols[i]);
  }
}

} // namespace

vector<vector<int>> solvePreplaced(int n,
                                   const vector<pair<int, int>> &preplaced) {
  vector<vector<int>> solutions;
  if (n <= 0 || n > 32) {
    return solutions;
  }

  vector<int> board(n, -1);
  uint64_t usedCol = 0;
  uint64_t usedDiag1 = 0;
  uint64_t usedDiag2 = 0;

  // Tahap 1: Validasi dan kunci seluruh preplaced queen
  for (const pair<int, int> &pos : preplaced) {
    int r = pos.first;
    int c = pos.second;

    if (r < 0 || r >= n || c < 0 || c >= n) {
      return solutions;
    }
    if (board[r] != -1) {
      if (board[r] == c) {
        continue; // duplikat koordinat yang sama, abaikan
      }
      return solutions; // 2 queen di row sama adalah mustalih, langsung return
                        // solusi null
    }

    uint64_t colMask = 1ULL << c;
    uint64_t d1Mask = 1ULL << (r - c + (n - 1));
    uint64_t d2Mask = 1ULL << (r + c);

    if ((usedCol & colMask) || (usedDiag1 & d1Mask) || (usedDiag2 & d2Mask)) {
      return solutions; // antar preplaced queen saling serang
    }

    board[r] = c;
    usedCol |= colMask;
    usedDiag1 |= d1Mask;
    usedDiag2 |= d2Mask;
  }

  // Tahap 2: Kumpulkan hanya row dan column yang masih kosong
  vector<int> emptyRows;
  vector<int> emptyCols;
  emptyRows.reserve(n);
  emptyCols.reserve(n);

  for (int i = 0; i < n; ++i) {
    if (board[i] == -1) {
      emptyRows.push_back(i);
    }
    if ((usedCol & (1ULL << i)) == 0) {
      emptyCols.push_back(i);
    }
  }

  // Tahap 3: Jalankan backtracking khusus untuk empty row & column saja
  backtrackPreplaced(0, n, emptyRows, emptyCols, board, usedDiag1, usedDiag2,
                     solutions);
  return solutions;
}