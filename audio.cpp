#include "audio.h"
#include <windows.h>
#include <mmsystem.h>
#include <thread>
#include <atomic>
#include <chrono>
#include <fstream>

#pragma comment(lib, "winmm.lib")   // нужен для PlaySound (MSVC)
// Для MinGW: добавь -lwinmm при компиляции

using namespace std;

// ==================== ВНУТРЕННЕЕ СОСТОЯНИЕ ====================
static atomic<bool> musicRunning{false};
static thread       musicThread;

// Проверка, есть ли WAV-файл
static bool FileExists(const char* name) {
    ifstream f(name);
    return f.good();
}

// ==================== ВСТРОЕННАЯ МЕЛОДИЯ (чиптюн) ====================
// Простая зацикленная мелодия — «тревожный» мотив для танковой игры.
// Пары: {частота (Гц), длительность (мс)}. 0 = пауза.
struct Note { int freq; int dur; };

static const Note MELODY[] = {
    // Фраза 1
    {392, 150}, {523, 150}, {659, 150}, {523, 150},
    {392, 150}, {523, 150}, {659, 300}, {0,   150},
    // Фраза 2
    {440, 150}, {554, 150}, {698, 150}, {554, 150},
    {440, 150}, {554, 150}, {698, 300}, {0,   150},
    // Фраза 3 (нисходящая)
    {349, 150}, {466, 150}, {587, 150}, {466, 150},
    {349, 150}, {466, 150}, {587, 300}, {0,   150},
    // Фраза 4 (замыкающая)
    {392, 150}, {523, 150}, {659, 150}, {784, 300},
    {659, 150}, {523, 150}, {392, 450}, {0,   300},
};
static const int MELODY_LEN = sizeof(MELODY) / sizeof(MELODY[0]);

// Поток, который проигрывает встроенную мелодию по кругу
static void MusicLoopThread() {
    while (musicRunning.load()) {
        for (int i = 0; i < MELODY_LEN && musicRunning.load(); i++) {
            if (MELODY[i].freq == 0) {
                // пауза
                this_thread::sleep_for(chrono::milliseconds(MELODY[i].dur));
            } else {
                // Beep блокирующий — прерываем его короткими шагами,
                // чтобы можно было быстро остановить музыку.
                int remaining = MELODY[i].dur;
                while (remaining > 0 && musicRunning.load()) {
                    int step = (remaining > 50) ? 50 : remaining;
                    Beep(MELODY[i].freq, step);
                    remaining -= step;
                }
            }
        }
    }
}

// ==================== ПУБЛИЧНЫЕ ФУНКЦИИ ====================

void Audio_PlayMusic() {
    if (musicRunning.load()) return; // уже играет

    // 1) Пробуем WAV-файл
    if (FileExists("music.wav")) {
        PlaySoundA("music.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
        musicRunning.store(true);  // помечаем, что музыка активна
        return;
    }

    // 2) Fallback — встроенная мелодия в отдельном потоке
    musicRunning.store(true);
    musicThread = thread(MusicLoopThread);
    musicThread.detach();
}

void Audio_StopMusic() {
    if (!musicRunning.load()) return;

    musicRunning.store(false);

    // Останавливаем WAV (если играл он)
    PlaySoundA(NULL, NULL, 0);

    // Поток завершится сам (detached), т.к. musicRunning == false
}

// ==================== ЗВУКОВЫЕ ЭФФЕКТЫ ====================

void Audio_Shoot() {
    Beep(1200, 30);
    Beep(800, 30);
}

void Audio_EnemyKilled() {
    Beep(700, 40);
    Beep(1000, 40);
    Beep(1400, 60);
}

void Audio_ObstacleHit() {
    Beep(300, 50);
}

void Audio_PlayerDeath() {
    Beep(400, 150);
    Beep(300, 150);
    Beep(200, 300);
    Beep(100, 400);
}

void Audio_LevelUp() {
    Beep(523, 100);  // C5
    Beep(659, 100);  // E5
    Beep(784, 100);  // G5
    Beep(1046, 250); // C6
}

void Audio_Win() {
    Beep(523, 150);
    Beep(659, 150);
    Beep(784, 150);
    Beep(1046, 300);
    Beep(784, 150);
    Beep(1046, 500);
}

void Audio_MenuSelect() {
    Beep(880, 40);
}