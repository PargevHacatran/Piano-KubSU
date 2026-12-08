#include <stdio.h>
#include <locale.h>
#include <ncurses.h>
#include <math.h>
#include <SDL2/SDL.h>

#define SAMPLE_RATE 44100
#define AMPLITUDE 12000

static SDL_AudioDeviceID dev = 0;

void BeepAnalogy(int freq, int duration) {
    int totalSamples = SAMPLE_RATE * duration / 1000;

    int16_t buffer[totalSamples];

    for (int i = 0; i < totalSamples; i++) {
        double t = (double)i / SAMPLE_RATE;
        buffer[i] = (int16_t)(AMPLITUDE * sin(2.0 * M_PI * freq * t));
    }

    SDL_QueueAudio(dev, buffer, (Uint32)(totalSamples * (int)sizeof(int16_t)));
    SDL_Delay((Uint32)duration);
}

int main () {
    setlocale(LC_ALL, "");

    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    printw("Консольное фортепиано (a-j). 'q' для выхода.\n");
    refresh();

    SDL_Init(SDL_INIT_AUDIO);
    dev = SDL_OpenAudioDevice(NULL, 0, &(SDL_AudioSpec){.freq = SAMPLE_RATE, .format = AUDIO_S16SYS, .channels = 1, .samples = 1024}, NULL, 0);
    SDL_PauseAudioDevice(dev, 0);

    while (1) {
        int character = getch();
        if (character == ERR) continue;
        if (character == 'q') break;

        int freq = 0;
        const char *name = NULL;
        switch (character) {
            case 'a': freq = 262; name = "До";   break;
            case 's': freq = 294; name = "Ре";   break;
            case 'd': freq = 330; name = "Ми";   break;
            case 'f': freq = 349; name = "Фа";   break;
            case 'g': freq = 392; name = "Соль"; break;
            case 'h': freq = 440; name = "Ля";   break;
            case 'j': freq = 494; name = "Си";   break;
            default: continue;
        }

        printw("Играет: %s (%d Гц)\n", name, freq);
        refresh();

        BeepAnalogy(freq, 150);
    }

    endwin();
    SDL_CloseAudioDevice(dev);
    SDL_Quit();

    return 0;
}