#include "game.h"
#include "audio.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// ==================== ОПРЕДЕЛЕНИЯ ГЛОБАЛЬНЫХ ПЕРЕМЕННЫХ ====================
int playerX, playerY;
int score;
int level;
int timeLeft;
bool gameOver;

vector<int> enemyX, enemyY;
vector<int> obstacleX, obstacleY;
vector<int> bulletX, bulletY;

vector<string> maze = {
    "####################",
    "#S                 #",
    "# ########## ######",
    "# #        #      #",
    "# # ###### # #### #",
    "# # #    # #    # #",
    "# # # ## # #### # #",
    "# # # #  #      # #",
    "# # # #  ######## #",
    "#   # #           #",
    "### # ########### #",
    "#                  #",
    "# ################ #",
    "# #              # #",
    "# # ############ # #",
    "# #              # #",
    "# ################ #",
    "#                  #",
    "##################E#",
    "####################"
};

// ==================== РЕАЛИЗАЦИЯ ====================
void Setup() {
    gameOver = false;
    playerX = WIDTH / 2;
    playerY = HEIGHT - 1;
    score = 0;
    level = 1;
    timeLeft = 0;

    enemyX.clear();    enemyY.clear();
    obstacleX.clear(); obstacleY.clear();
    bulletX.clear();   bulletY.clear();

    srand((unsigned)time(0));
    system("mode con cols=40 lines=25");
    system("cls");
}

void Draw() {
    string frame;
    frame.reserve((WIDTH + 12) * (HEIGHT + 4));

    if (level == 1) {
        // --- ПЕРВЫЙ УРОВЕНЬ ---
        frame.append(WIDTH + 2, '#');
        frame += "  Score: " + to_string(score) + "\n";

        for (int i = 0; i < HEIGHT; i++) {
            frame += '#';
            for (int j = 0; j < WIDTH; j++) {
                char cell = ' ';
                if (j == playerX && i == playerY)          cell = '=';
                else if (j == playerX && i == playerY - 1) cell = '^';

                for (size_t k = 0; k < enemyX.size(); k++)
                    if (enemyX[k] == j && enemyY[k] == i) { cell = 'V'; break; }

                for (size_t k = 0; k < obstacleX.size(); k++)
                    if (obstacleX[k] == j && obstacleY[k] == i) { cell = 'A'; break; }

                for (size_t k = 0; k < bulletX.size(); k++)
                    if (bulletX[k] == j && bulletY[k] == i) { cell = '0'; break; }

                frame += cell;
            }
            frame += "#\n";
        }
        frame.append(WIDTH + 2, '#');
        frame += "\nWASD/стрелки - движение, Space-огонь, Q-выход\n";
    }
    else if (level == 2) {
        // --- ВТОРОЙ УРОВЕНЬ (ЛАБИРИНТ) ---
        for (int i = 0; i < 20; i++) {
            for (int j = 0; j < 20; j++) {
                if (i == playerY && j == playerX) {
                    frame += '^';
                } else {
                    frame += maze[i][j];
                }
            }
            frame += '\n';
        }
        frame += "Время: " + to_string(timeLeft / 10) + " сек.\n";
        frame += "Найди выход 'E'!\n";
    }

    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    cout << frame;
    cout.flush();
}

void Input() {
    if (_kbhit()) {
        int key = _getch();

        // Стрелки -> WASD
        if (key == 224 || key == -32) {
            key = _getch();
            switch (key) {
                case 72: key = 'w'; break;
                case 80: key = 's'; break;
                case 75: key = 'a'; break;
                case 77: key = 'd'; break;
            }
        }

        if (level == 1) {
            switch (key) {
                case 'a': case 'A': if (playerX > 0)          playerX--; break;
                case 'd': case 'D': if (playerX < WIDTH - 1)  playerX++; break;
                case 'w': case 'W': if (playerY > HEIGHT / 2) playerY--; break;
                case 's': case 'S': if (playerY < HEIGHT - 1) playerY++; break;
                case ' ':
                    bulletX.push_back(playerX);
                    bulletY.push_back(playerY - 2);
                    Audio_Shoot();
                    break;
                case 'q': case 'Q': gameOver = true; break;
            }
        }
        else if (level == 2) {
            switch (key) {
                case 'a': case 'A': if (maze[playerY][playerX - 1] != '#') playerX--; break;
                case 'd': case 'D': if (maze[playerY][playerX + 1] != '#') playerX++; break;
                case 'w': case 'W': if (maze[playerY - 1][playerX] != '#') playerY--; break;
                case 's': case 'S': if (maze[playerY + 1][playerX] != '#') playerY++; break;
                case 'q': case 'Q': gameOver = true; break;
            }
        }
    }
}

void Logic() {
    if (level == 1) {
        // --- ЛОГИКА УРОВНЯ 1 ---
        for (size_t i = 0; i < enemyY.size(); i++) enemyY[i]++;

        for (int i = (int)enemyY.size() - 1; i >= 0; i--) {
            if (enemyY[i] >= HEIGHT) {
                enemyY.erase(enemyY.begin() + i);
                enemyX.erase(enemyX.begin() + i);
                score += 10;
            }
        }

        int spawnChance = 20 - (score / 50);
        if (spawnChance < 3) spawnChance = 3;
        if (rand() % spawnChance == 0) {
            enemyX.push_back(rand() % WIDTH);
            enemyY.push_back(0);
        }

        if (rand() % 60 == 0) {
            obstacleX.push_back(rand() % WIDTH);
            obstacleY.push_back(0);
        }

        for (size_t i = 0; i < obstacleY.size(); i++) obstacleY[i]++;

        for (int i = (int)obstacleY.size() - 1; i >= 0; i--) {
            if (obstacleY[i] >= HEIGHT) {
                obstacleY.erase(obstacleY.begin() + i);
                obstacleX.erase(obstacleX.begin() + i);
            }
        }

        for (size_t i = 0; i < bulletY.size(); i++) bulletY[i]--;

        for (int i = (int)bulletY.size() - 1; i >= 0; i--) {
            if (bulletY[i] < 0) {
                bulletY.erase(bulletY.begin() + i);
                bulletX.erase(bulletX.begin() + i);
            }
        }

        for (int b = (int)bulletX.size() - 1; b >= 0; b--) {
            for (int o = (int)obstacleX.size() - 1; o >= 0; o--) {
                if (bulletX[b] == obstacleX[o] && bulletY[b] == obstacleY[o]) {
                    bulletX.erase(bulletX.begin() + b);
                    bulletY.erase(bulletY.begin() + b);
                    obstacleX.erase(obstacleX.begin() + o);
                    obstacleY.erase(obstacleY.begin() + o);
                    score += 5;
                    Audio_ObstacleHit();
                    break;
                }
            }
        }

        for (int b = (int)bulletX.size() - 1; b >= 0; b--) {
            for (int e = (int)enemyX.size() - 1; e >= 0; e--) {
                if (bulletX[b] == enemyX[e] && bulletY[b] == enemyY[e]) {
                    bulletX.erase(bulletX.begin() + b);
                    bulletY.erase(bulletY.begin() + b);
                    enemyX.erase(enemyX.begin() + e);
                    enemyY.erase(enemyY.begin() + e);
                    score += 20;
                    Audio_EnemyKilled();
                    break;
                }
            }
        }

        for (size_t i = 0; i < enemyX.size(); i++)
            if (enemyX[i] == playerX && (enemyY[i] == playerY || enemyY[i] == playerY - 1)) {
                gameOver = true;
                Audio_PlayerDeath();
                return;
            }

        for (size_t i = 0; i < obstacleX.size(); i++)
            if (obstacleX[i] == playerX && (obstacleY[i] == playerY || obstacleY[i] == playerY - 1)) {
                gameOver = true;
                Audio_PlayerDeath();
                return;
            }

        // Переход на уровень 2
        if (score >= 200) {
            level = 2;
            playerX = 1;
            playerY = 1;
            timeLeft = 300;
            Audio_LevelUp();
            system("cls");
        }
    }
    else if (level == 2) {
        // --- ЛОГИКА УРОВНЯ 2 ---
        timeLeft--;

        if (timeLeft <= 0) {
            gameOver = true;
            Audio_StopMusic();
            Audio_PlayerDeath();
            return;
        }

        if (maze[playerY][playerX] == 'E') {
            level = 3;
            Audio_StopMusic();
            Audio_Win();
        }
    }
}