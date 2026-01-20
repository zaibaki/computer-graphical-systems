/*
 * conio.h - Console I/O compatibility layer for Linux
 * Provides kbhit() and getch() using SDL2 events
 */

#ifndef CONIO_H
#define CONIO_H

#include <SDL2/SDL.h>

static int _conio_key_pressed = 0;
static int _conio_last_key = 0;

static inline int kbhit(void) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            return 1;
        }
        if (event.type == SDL_KEYDOWN) {
            _conio_key_pressed = 1;
            _conio_last_key = event.key.keysym.sym;
            return 1;
        }
    }

    return _conio_key_pressed;
}

static inline int getch(void) {
    SDL_Event event;

    if (_conio_key_pressed) {
        _conio_key_pressed = 0;
        return _conio_last_key;
    }

    while (1) {
        if (SDL_WaitEvent(&event)) {
            if (event.type == SDL_QUIT) {
                return 27; /* ESC */
            }
            if (event.type == SDL_KEYDOWN) {
                return event.key.keysym.sym;
            }
        }
    }
}

#endif /* CONIO_H */
