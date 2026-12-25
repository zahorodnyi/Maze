#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <cstdlib>

struct Node { int r, c, traps; };

static bool reachable(const std::vector<std::string>& grid) {
    const int R = (int)grid.size();
    const int C = (int)grid[0].size();

    std::pair<int,int> E{-1, -1}, T{-1, -1}, X{-1, -1};
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < (int)grid[i].size(); j++) {
            if (grid[i][j]=='E') E={i,j};
            if (grid[i][j]=='$') T={i,j};
            if (grid[i][j]=='X') X={i,j};
        }
    }
    if (E.first == -1 || T.first == -1 || X.first == -1) return false;

    auto bfs = [&](std::pair<int,int> start, char target)->bool {
        std::queue<Node> q;
        std::vector<std::vector<int>> seen(R, std::vector<int>(C, INT_MAX));
        q.push({start.first, start.second, 0});
        seen[start.first][start.second] = 0;

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        while(!q.empty()){
            auto cur = q.front(); q.pop();
            int r = cur.r, c = cur.c, tr = cur.traps;
            if (grid[r][c]==target) return true;

            for(int k = 0; k < 4; k++){
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
                if (grid[nr][nc] == '#') continue;
                int ntr = tr + (grid[nr][nc]=='T');
                if (ntr >= 3) continue;
                if (ntr < seen[nr][nc]) {
                    seen[nr][nc] = ntr;
                    q.push({nr,nc,ntr});
                }
            }
        }
        return false;
    };

    if (!bfs(E,'$')) return false;
    if (!bfs(T,'X')) return false;
    return true;
}

int main(int argc, char** argv) {
    int expected_traps = -1;
    for (int i = 1; i + 1 < argc; ++i) {
        std::string a = argv[i];
        if (a == "--traps") {
            expected_traps = std::atoi(argv[i+1]);
        }
    }

    std::vector<std::string> grid;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string clean;
        bool esc = false;
        for (char ch : line) {
            if (ch == '\x1b') { esc = true; continue; }
            if (esc) { if (ch == 'm') esc = false; continue; }
            clean.push_back(ch);
        }
        if (!clean.empty() && clean.back()=='\r') clean.pop_back();
        grid.push_back(clean);
    }

    if (grid.empty()) {
        std::cerr << "[checker] Empty output\n";
        return 1;
    }

    const int R = (int)grid.size();
    const int C = (int)grid[0].size();

    int cntE = 0, cntX = 0, cntTrap = 0, cntTreas = 0;
    bool frame_ok = true;

    for (int i = 0; i < R; i++) {
        if (grid[i].size() != C) {
            std::cerr << "Non-rectangular row at i = " << i << "\n";
            return 2;
        }
        for (int j = 0; j < C; j++) {
            char ch = grid[i][j];
            if (ch == 'E') cntE++;
            if (ch == 'X') cntX++;
            if (ch == 'T') cntTrap++;
            if (ch == '$') cntTreas++;
            if (i == 0 || i == R - 1 || j == 0 || j == C - 1) {
                if (ch != 'E' && ch != 'X' && ch != '#') frame_ok = false;
            }
        }
    }

    if (!frame_ok) {
        std::cerr << "Frame violation\n";
        return 3;
    }
    if (cntE != 1) {
        std::cerr << "Must be exactly one E, got " << cntE << "\n";
        return 4;
    }
    if (cntX != 1) {
        std::cerr << "Must be exactly one X, got " << cntX << "\n";
        return 5;
    }
    if (cntTreas != 1) {
        std::cerr << "Must be exactly one $, got " << cntTreas << "\n";
        return 6;
    }
    if (cntTrap != expected_traps) {
        std::cerr << "Trap count mismatch: expected " << expected_traps << ", got " << cntTrap << "\n";
        return 7;
    }

    if (!reachable(grid)) {
        std::cerr << "Path E->$->X with <3 traps does not exist\n";
        return 8;
    }

    std::cout << "OK\n";
    return 0;
}
