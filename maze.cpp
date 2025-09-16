#include "maze.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <vector>


static int getRandInt(int lo, int hi) {
    if (lo > hi) std::swap(lo, hi);
    static thread_local std::mt19937 gen{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(lo, hi);
    return dist(gen);
}




MazeGenerator::MazeGenerator(int w, int h) : width(w), height(h) {
    if (width % 2 == 0) width++;
    if (height % 2 == 0) height++;

    grid.assign(height, std::string(width, WALL));

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (i % 2 && j % 2) grid[i][j] = OPEN;
        }
    }
}

void MazeGenerator::setRuleFixed(double p) {
    generationRule = std::clamp(p, 0.0, 1.0);
    minRule = maxRule = generationRule;
}

void MazeGenerator::setRuleRange(double minP, double maxP) {
    if (minP > maxP) std::swap(minP, maxP);
    minRule = std::clamp(minP, 0.0, 1.0);
    maxRule = std::clamp(maxP, 0.0, 1.0);
    generationRule = maxRule;
}

void MazeGenerator::generate() {

    int p = getRandInt(minRule * 10, maxRule * 10);
    while (p > 0) {
        int k = getRandInt(0, 9);
        if (ruleUsing[k] == false) {
            ruleUsing[k] = true;
            p--;
        }
    }

    int startX = getRandInt(1, width - 2);
    int startY = getRandInt(1, height - 2);
    if (startX % 2 == 0) {
        if (inside(startY, startX - 1)) startX--;
        else startX++;
    }
    if (startY % 2 == 0) {
        if (inside(startY - 1, startX)) startY--;
        else startY++;
    }
    generateStartPos = {startY, startX};

    std::vector<Pos> list;
    list.push_back({startY, startX});
    std::vector<std::vector<char>> visited(height, std::vector<char>(width, 0));
    visited[startY][startX] = 1;
    int ruleIndex = getRandInt(0, 9);
    std::vector<std::pair<int, int>> neighbour {{2, 0}, {-2, 0}, {0, 2}, {0,  -2}};

    while (!list.empty()) {
        int index = list.size() - 1;
        if (ruleUsing[ruleIndex]) {index = getRandInt(0, list.size() - 1);}
        ruleIndex++;
        if (ruleIndex == 10) ruleIndex = 0;

        int curX = list[index].x;
        int curY = list[index].y;
        int ctn = 0;

        int n = getRandInt(0, 3);
        while (!inside(curY + neighbour[n].first, curX + neighbour[n].second) ||
            visited[curY + neighbour[n].first][curX + neighbour[n].second] == 1) {
            n++;
            if (n == 4) n = 0;
            ctn++;
            if (ctn == 5) break;
        }
        if (inside(curY + neighbour[n].first, curX + neighbour[n].second) &&
            visited[curY + neighbour[n].first][curX + neighbour[n].second] == 0) {
            list.push_back({curY + neighbour[n].first, curX + neighbour[n].second});
            visited[curY + neighbour[n].first][curX + neighbour[n].second] = 1;
            grid[(curY + curY + neighbour[n].first) / 2][(curX + curX + neighbour[n].second) / 2] = OPEN;
        }
        else {
            list.erase(list.begin() + index);
        }
    }


}

void MazeGenerator::addEntranceExit() {
    int entSide = getRandInt(0, 3);
    int entNum;
    if (entSide == 0 || entSide == 2) entNum = getRandInt(1, width - 2);
    else entNum = getRandInt(1, height - 2);

    if (entSide == 0) {
        grid[1][entNum] = OPEN;
        grid[0][entNum] = ENTR;
        entrancePos = {0, entNum};
    }
    else if (entSide == 1) {
        grid[entNum][width - 1] = ENTR;
        grid[entNum][width - 2] = OPEN;
        entrancePos = {entNum, width - 1};
    }
    else if (entSide == 2) {
        grid[height - 2][entNum] = OPEN;
        grid[height - 1][entNum] = ENTR;
        entrancePos = {height - 1, entNum};
    }
    else {
        grid[entNum][0] = ENTR;
        grid[entNum][1] = OPEN;
        entrancePos = {entNum, 0};
    }

    int extSide = getRandInt(0, 3);
    int extNum;
    if (extSide == 0 || extSide == 2) extNum = getRandInt(1, width - 2);
    else extNum = getRandInt(1, height - 2);
    if (extSide == entSide) {
        while (abs(entNum - extNum) <= 1) {
            if (extSide == 0 || extSide == 2) extNum = getRandInt(1, width - 2);
            else extNum = getRandInt(1, height - 2);
        }
    }
    if (extSide == 0) {
        grid[1][extNum] = OPEN;
        grid[0][extNum] = EXIT;
        exitPos = {0, extNum};
    }
    else if (extSide == 1) {
        grid[extNum][width - 1] = EXIT;
        grid[extNum][width - 2] = OPEN;
        exitPos = {extNum, width - 1};
    }
    else if (extSide == 2) {
        grid[height - 2][extNum] = OPEN;
        grid[height - 1][extNum] = EXIT;
        exitPos = {height - 1,extNum};
    }
    else {
        grid[extNum][0] = EXIT;
        grid[extNum][1]= OPEN;
        exitPos = {extNum, 0};
    }

}

void MazeGenerator::addTreasure() {
    int x = getRandInt(1, width - 2);
    int y = getRandInt(1, height - 2);
    while (grid[y][x] != OPEN) {
        x = getRandInt(1, width - 2);
        y = getRandInt(1, height - 2);
    }
    grid[y][x] = TREAS;
    treasurePos = {y, x};
}

void MazeGenerator::addTraps(int count) {
    int x = getRandInt(1, width - 2);
    int y = getRandInt(1, height - 2);
    while (grid[y][x] != OPEN) {
        x = getRandInt(1, width - 2);
        y = getRandInt(1, height - 2);
    }
    grid[y][x] = TRAP;
    count--;
    while (count--) {
        x = getRandInt(1, width - 2);
        y = getRandInt(1, height - 2);
        while (grid[y][x] != WALL) {
            x = getRandInt(1, width - 2);
            y = getRandInt(1, height - 2);
        }
        grid[y][x] = TRAP;
    }
}



void MazeGenerator::print() const {
    auto color = [&](char ch) -> const char* {
        switch (ch) {
            case WALL: return "\x1b[90m";
            case OPEN: return "\x1b[37m";
            case ENTR: return "\x1b[32m";
            case EXIT: return "\x1b[31m";
            case TREAS: return "\x1b[33m";
            case TRAP: return "\x1b[35m";
            default: return "\x1b[0m";
        }
    };

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            //char ch = grid[r][c];
            std::cout << color(grid[y][x]) << grid[y][x] << "\x1b[0m";
        }
        std::cout << '\n';
    }
}
