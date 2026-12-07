#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>

// ==================== КОНСТАНТЫ ====================
const int WIDTH  = 20;
const int HEIGHT = 20;

// ==================== ГЛОБАЛЬНОЕ СОСТОЯНИЕ ====================
extern int playerX, playerY;
extern int score;
extern int level;       // 1 - выживание, 2 - лабиринт, 3 - победа
extern int timeLeft;    // Таймер для второго уровня
extern bool gameOver;

extern std::vector<int> enemyX, enemyY;
extern std::vector<int> obstacleX, obstacleY;
extern std::vector<int> bulletX, bulletY;

// Карта лабиринта для второго уровня
extern std::vector<std::string> maze;

// ==================== ФУНКЦИИ ====================
void Setup();
void Draw();
void Input();
void Logic();

#endif // GAME_H