#include "nqueens.h"
#include <vector>
#include <string>
#include <utility>

struct HoleSearcher {
    int n;
    unsigned fullMask;                  
    unsigned holeMask[12];  
    int cols[12];           
    std::vector<std::vector<int>> found;    

    void place(int r, unsigned usedCols, unsigned diagL, unsigned diagR) {
        if (r == n) {
            found.push_back(std::vector<int>(cols, cols + n));
            return;
        }

        unsigned avail = fullMask & ~(usedCols | diagL | diagR) & ~holeMask[r];
        
        while (avail) {
            unsigned bit = avail & (~avail + 1); 
            avail ^= bit;                         
            cols[r] = __builtin_ctz(bit);       

            place(r + 1,
                  usedCols | bit,                
                  ((diagL | bit) << 1) & fullMask, 
                  (diagR | bit) >> 1);           
        }
    }
};

std::vector<std::vector<int>> solveHoles(int n, const std::vector<std::string>& grid) {
    HoleSearcher s;
    s.n = n;
    s.fullMask = (1u << n) - 1;

    for (int r = 0; r < n; r++) {
        s.holeMask[r] = 0;
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 'H') {
                s.holeMask[r] |= (1u << c); 
            }
        }
    }

    s.place(0, 0, 0, 0);
    return std::move(s.found);  
}