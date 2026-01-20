/*
 * dos.h - DOS compatibility layer for Linux
 * Provides delay() function using SDL2
 */

#ifndef DOS_H
#define DOS_H

#include <SDL2/SDL.h>

static inline void delay(unsigned int milliseconds) {
    SDL_Delay(milliseconds);
}

#endif /* DOS_H */
