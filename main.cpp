#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include "game.h"
#include "audio.h"

using namespace std;

// ==================== ЦВЕТА КОНСОЛИ ====================
void SetColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// ==================== ОФОРМЛЕНИЕ (FIGLET STYLE) ====================
void ShowTitleScreen() {
    system("cls");
    
    // Рисуем большой заголовок TANK MAZE
    SetColor(11); // Светло-голубой (Cyan)
    cout << R"(
     _____                _  __  __              
    |_   _|               | |/ / |  \/  |             
      | |   __ _   _   _  | ' /  | \  / | __ _ _______ 
      | |  / _` | | |/_  ||  <   | |\/| |/ _` |_  / _ \
      | | | (_| | | |  | || . \  | |  | | (_| |/ /  __/
      |_|  \__,_| | |  |_||_|\_\ |_|  |_|\__,_/___\___|
)";
    
    

    SetColor(15); // Белый
    cout << "\n  ==================================================================\n";
    SetColor(8); // Серый
    cout << "                       >> НАЖМИ ЛЮБУЮ КЛАВИШУ <<\n";
    SetColor(15);
    cout << "  ==================================================================\n\n";

    SetColor(10); // Зеленый
    cout << "  [ УПРАВЛЕНИЕ ]\n";
    SetColor(7);  // Стандартный
    cout << "    WASD / Стрелки  - Движение танка\n";
    cout << "    Space           - Огонь (только на 1 уровне)\n";
    cout << "    Q               - Выход из игры\n\n";

    SetColor(12); // Красный
    cout << "  [ ЦЕЛЬ ]\n";
    SetColor(7);
    cout << "    Уровень 1: Набери 200 очков, уклоняясь от врагов 'V'\n";
    cout << "    Уровень 2: Найди выход 'E' в лабиринте за 30 секунд\n";
    

    _getch();
    system("cls");
}

void ShowWinScreen() {
    SetColor(10); // Зеленый
    cout << R"(
  ***********************************
  *                                 *
  *          Y O U   W I N !        *
  *           Good job!             *
  *                                 *
  ***********************************
)";
    SetColor(14);
    cout << "  FINAL SCORE: " << score << "\n\n";
    SetColor(7);
}

void ShowLoseScreen() {
    SetColor(12); // Красный
    cout << R"(
  ***********************************
  *                                 *
  *         G A M E  O V E R        *
  *          Try again...           *
  *                                 *
  ***********************************
)";
    SetColor(14);
    cout << "  YOUR SCORE: " << score << "\n\n";
    SetColor(7);
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    SetConsoleOutputCP(65001);
    // Настраиваем окно консоли под большой заголовок
    system("mode con cols=80 lines=30");

    ShowTitleScreen();
    Audio_PlayMusic();          // запуск фоновой музыки

    char playAgain;

    do {
        Setup(); // Внутри Setup() у тебя стоит "mode con cols=40 lines=25"
                 // Он изменит размер окна обратно под игру, это нормально.

        while (!gameOver && level != 3) {
            Draw();
            Input();
            Logic();
            Sleep(100);
        }

        system("cls");
        if (level == 3) {
            ShowWinScreen();
        } else {
            ShowLoseScreen();
        }

        cout << "  Try again? (Y/N): ";
        playAgain = _getch();
        Audio_MenuSelect();     // звук нажатия
        cout << playAgain << "\n";

        // Возобновляем музыку при рестарте (если была остановлена)
        if (playAgain == 'y' || playAgain == 'Y') {
            Audio_PlayMusic();
        }

    } while (playAgain == 'y' || playAgain == 'Y' ||
             playAgain == 'n' || playAgain == 'N');

    Audio_StopMusic();          // остановка перед выходом
    SetColor(11);
    cout << "\n  THANKS FOR PLAYING! \n";
    SetColor(7);
    return 0;
}