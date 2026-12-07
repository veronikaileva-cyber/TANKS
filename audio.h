#ifndef AUDIO_H
#define AUDIO_H

// ==================== ФОНОВАЯ МУЗЫКА ====================
// Запускает фоновую мелодию.
// Если файл "music.wav" существует в папке с игрой — играет его (loop).
// Иначе — играет встроенную 8-битную мелодию через Beep в отдельном потоке.
void Audio_PlayMusic();

// Останавливает фоновую музыку (и WAV, и встроенную мелодию).
void Audio_StopMusic();

// ==================== ЗВУКОВЫЕ ЭФФЕКТЫ ====================
void Audio_Shoot();          // выстрел
void Audio_EnemyKilled();    // враг уничтожен
void Audio_ObstacleHit();    // попадание по препятствию
void Audio_PlayerDeath();    // смерть игрока
void Audio_LevelUp();        // переход на новый уровень
void Audio_Win();            // победа
void Audio_MenuSelect();     // нажатие в меню

#endif // AUDIO_H