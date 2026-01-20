/*
 * graphics.h - BGI (Borland Graphics Interface) compatibility layer for Linux
 * Uses SDL2 as the rendering backend
 */

#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* BGI Color constants */
#define BLACK        0
#define BLUE         1
#define GREEN        2
#define CYAN         3
#define RED          4
#define MAGENTA      5
#define BROWN        6
#define LIGHTGRAY    7
#define DARKGRAY     8
#define LIGHTBLUE    9
#define LIGHTGREEN   10
#define LIGHTCYAN    11
#define LIGHTRED     12
#define LIGHTMAGENTA 13
#define YELLOW       14
#define WHITE        15

/* Fill patterns */
#define EMPTY_FILL   0
#define SOLID_FILL   1

/* Graphics driver */
#define DETECT       0

/* Internal state */
static SDL_Window*   _bgi_window = NULL;
static SDL_Renderer* _bgi_renderer = NULL;
static SDL_Texture*  _bgi_pages[2] = {NULL, NULL};
static int _bgi_active_page = 0;
static int _bgi_visual_page = 0;
static int _bgi_width = 800;
static int _bgi_height = 600;
static int _bgi_color = WHITE;
static int _bgi_bkcolor = BLACK;
static int _bgi_fill_color = WHITE;
static int _bgi_fill_style = SOLID_FILL;

/* Track last rectangle for floodfill */
static int _bgi_last_rect_x1 = 0;
static int _bgi_last_rect_y1 = 0;
static int _bgi_last_rect_x2 = 0;
static int _bgi_last_rect_y2 = 0;
static int _bgi_rect_valid = 0;

/* Color mapping table */
static const SDL_Color _bgi_palette[16] = {
    {0, 0, 0, 255},         /* BLACK */
    {0, 0, 170, 255},       /* BLUE */
    {0, 170, 0, 255},       /* GREEN */
    {0, 170, 170, 255},     /* CYAN */
    {170, 0, 0, 255},       /* RED */
    {170, 0, 170, 255},     /* MAGENTA */
    {170, 85, 0, 255},      /* BROWN */
    {170, 170, 170, 255},   /* LIGHTGRAY */
    {85, 85, 85, 255},      /* DARKGRAY */
    {85, 85, 255, 255},     /* LIGHTBLUE */
    {85, 255, 85, 255},     /* LIGHTGREEN */
    {85, 255, 255, 255},    /* LIGHTCYAN */
    {255, 85, 85, 255},     /* LIGHTRED */
    {255, 85, 255, 255},    /* LIGHTMAGENTA */
    {255, 255, 85, 255},    /* YELLOW */
    {255, 255, 255, 255}    /* WHITE */
};

static inline void _bgi_set_color(int color) {
    if (color >= 0 && color < 16) {
        SDL_SetRenderDrawColor(_bgi_renderer,
            _bgi_palette[color].r,
            _bgi_palette[color].g,
            _bgi_palette[color].b,
            _bgi_palette[color].a);
    }
}

static inline void initgraph(int* gd, int* gm, const char* path) {
    (void)gd; (void)gm; (void)path;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        exit(1);
    }

    _bgi_window = SDL_CreateWindow("BGI Graphics - Truck Animation",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        _bgi_width, _bgi_height, SDL_WINDOW_SHOWN);

    if (!_bgi_window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        exit(1);
    }

    _bgi_renderer = SDL_CreateRenderer(_bgi_window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE);

    if (!_bgi_renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        exit(1);
    }

    /* Create two pages for double buffering */
    for (int i = 0; i < 2; i++) {
        _bgi_pages[i] = SDL_CreateTexture(_bgi_renderer,
            SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
            _bgi_width, _bgi_height);
        SDL_SetRenderTarget(_bgi_renderer, _bgi_pages[i]);
        SDL_SetRenderDrawColor(_bgi_renderer, 0, 0, 0, 255);
        SDL_RenderClear(_bgi_renderer);
    }

    SDL_SetRenderTarget(_bgi_renderer, _bgi_pages[_bgi_active_page]);
}

static inline void closegraph(void) {
    for (int i = 0; i < 2; i++) {
        if (_bgi_pages[i]) {
            SDL_DestroyTexture(_bgi_pages[i]);
            _bgi_pages[i] = NULL;
        }
    }
    if (_bgi_renderer) {
        SDL_DestroyRenderer(_bgi_renderer);
        _bgi_renderer = NULL;
    }
    if (_bgi_window) {
        SDL_DestroyWindow(_bgi_window);
        _bgi_window = NULL;
    }
    SDL_Quit();
}

static inline int getmaxx(void) {
    return _bgi_width - 1;
}

static inline int getmaxy(void) {
    return _bgi_height - 1;
}

static inline void setcolor(int color) {
    _bgi_color = color;
}

static inline void setbkcolor(int color) {
    _bgi_bkcolor = color;
}

static inline void setfillstyle(int pattern, int color) {
    _bgi_fill_style = pattern;
    _bgi_fill_color = color;
}

static inline void cleardevice(void) {
    SDL_SetRenderTarget(_bgi_renderer, _bgi_pages[_bgi_active_page]);
    _bgi_set_color(_bgi_bkcolor);
    SDL_RenderClear(_bgi_renderer);
    _bgi_rect_valid = 0;
}

static inline void setactivepage(int page) {
    _bgi_active_page = page & 1;
    SDL_SetRenderTarget(_bgi_renderer, _bgi_pages[_bgi_active_page]);
}

static inline void setvisualpage(int page) {
    _bgi_visual_page = page & 1;
    SDL_SetRenderTarget(_bgi_renderer, NULL);
    SDL_RenderCopy(_bgi_renderer, _bgi_pages[_bgi_visual_page], NULL, NULL);
    SDL_RenderPresent(_bgi_renderer);
    SDL_SetRenderTarget(_bgi_renderer, _bgi_pages[_bgi_active_page]);
}

static inline void line(int x1, int y1, int x2, int y2) {
    _bgi_set_color(_bgi_color);
    SDL_RenderDrawLine(_bgi_renderer, x1, y1, x2, y2);
    _bgi_rect_valid = 0;
}

static inline void rectangle(int x1, int y1, int x2, int y2) {
    /* Store rectangle for potential floodfill */
    _bgi_last_rect_x1 = x1 < x2 ? x1 : x2;
    _bgi_last_rect_y1 = y1 < y2 ? y1 : y2;
    _bgi_last_rect_x2 = x1 > x2 ? x1 : x2;
    _bgi_last_rect_y2 = y1 > y2 ? y1 : y2;
    _bgi_rect_valid = 1;

    _bgi_set_color(_bgi_color);
    SDL_Rect rect = {_bgi_last_rect_x1, _bgi_last_rect_y1,
                     _bgi_last_rect_x2 - _bgi_last_rect_x1,
                     _bgi_last_rect_y2 - _bgi_last_rect_y1};
    SDL_RenderDrawRect(_bgi_renderer, &rect);
}

static inline void circle(int x, int y, int radius) {
    _bgi_set_color(_bgi_color);
    /* Draw circle using midpoint algorithm for better quality */
    int px = radius;
    int py = 0;
    int err = 0;

    while (px >= py) {
        SDL_RenderDrawPoint(_bgi_renderer, x + px, y + py);
        SDL_RenderDrawPoint(_bgi_renderer, x + py, y + px);
        SDL_RenderDrawPoint(_bgi_renderer, x - py, y + px);
        SDL_RenderDrawPoint(_bgi_renderer, x - px, y + py);
        SDL_RenderDrawPoint(_bgi_renderer, x - px, y - py);
        SDL_RenderDrawPoint(_bgi_renderer, x - py, y - px);
        SDL_RenderDrawPoint(_bgi_renderer, x + py, y - px);
        SDL_RenderDrawPoint(_bgi_renderer, x + px, y - py);

        if (err <= 0) {
            py++;
            err += 2 * py + 1;
        }
        if (err > 0) {
            px--;
            err -= 2 * px + 1;
        }
    }
    _bgi_rect_valid = 0;
}

static inline void _bgi_fill_circle(int cx, int cy, int radius) {
    _bgi_set_color(_bgi_fill_color);
    for (int y = -radius; y <= radius; y++) {
        int dx = (int)sqrt(radius * radius - y * y);
        SDL_RenderDrawLine(_bgi_renderer, cx - dx, cy + y, cx + dx, cy + y);
    }
}

static inline void pieslice(int x, int y, int start_angle, int end_angle, int radius) {
    _bgi_set_color(_bgi_fill_color);

    /* Fill the pie slice */
    for (int r = 0; r <= radius; r++) {
        for (int angle = start_angle; angle <= end_angle; angle++) {
            double rad = angle * M_PI / 180.0;
            int px = x + (int)(r * cos(rad));
            int py = y - (int)(r * sin(rad));
            SDL_RenderDrawPoint(_bgi_renderer, px, py);
        }
    }
    _bgi_rect_valid = 0;
}

static inline void fillpoly(int numpoints, int* polypoints) {
    if (numpoints < 3) return;

    /* Find bounding box */
    int minX = polypoints[0], maxX = polypoints[0];
    int minY = polypoints[1], maxY = polypoints[1];

    for (int i = 1; i < numpoints; i++) {
        int px = polypoints[i * 2];
        int py = polypoints[i * 2 + 1];
        if (px < minX) minX = px;
        if (px > maxX) maxX = px;
        if (py < minY) minY = py;
        if (py > maxY) maxY = py;
    }

    _bgi_set_color(_bgi_fill_color);

    /* Scanline fill algorithm */
    for (int y = minY; y <= maxY; y++) {
        int nodes = 0;
        int nodeX[100];

        int j = numpoints - 1;
        for (int i = 0; i < numpoints; i++) {
            int y1 = polypoints[i * 2 + 1];
            int y2 = polypoints[j * 2 + 1];
            int x1 = polypoints[i * 2];
            int x2 = polypoints[j * 2];

            if ((y1 < y && y2 >= y) || (y2 < y && y1 >= y)) {
                nodeX[nodes++] = x1 + (y - y1) * (x2 - x1) / (y2 - y1);
            }
            j = i;
        }

        /* Sort nodes */
        for (int i = 0; i < nodes - 1; i++) {
            for (int k = i + 1; k < nodes; k++) {
                if (nodeX[i] > nodeX[k]) {
                    int temp = nodeX[i];
                    nodeX[i] = nodeX[k];
                    nodeX[k] = temp;
                }
            }
        }

        /* Fill between pairs */
        for (int i = 0; i < nodes; i += 2) {
            if (i + 1 < nodes) {
                SDL_RenderDrawLine(_bgi_renderer, nodeX[i], y, nodeX[i+1], y);
            }
        }
    }

    /* Draw outline */
    _bgi_set_color(_bgi_color);
    for (int i = 0; i < numpoints; i++) {
        int next = (i + 1) % numpoints;
        SDL_RenderDrawLine(_bgi_renderer,
            polypoints[i * 2], polypoints[i * 2 + 1],
            polypoints[next * 2], polypoints[next * 2 + 1]);
    }
    _bgi_rect_valid = 0;
}

static inline void floodfill(int x, int y, int border) {
    (void)x; (void)y; (void)border;

    /* If we have a valid rectangle, fill it */
    if (_bgi_rect_valid) {
        _bgi_set_color(_bgi_fill_color);
        SDL_Rect rect = {_bgi_last_rect_x1 + 1, _bgi_last_rect_y1 + 1,
                         _bgi_last_rect_x2 - _bgi_last_rect_x1 - 1,
                         _bgi_last_rect_y2 - _bgi_last_rect_y1 - 1};
        SDL_RenderFillRect(_bgi_renderer, &rect);
    }
}

static inline void bar(int x1, int y1, int x2, int y2) {
    _bgi_set_color(_bgi_fill_color);
    int minx = x1 < x2 ? x1 : x2;
    int miny = y1 < y2 ? y1 : y2;
    SDL_Rect rect = {minx, miny, abs(x2 - x1), abs(y2 - y1)};
    SDL_RenderFillRect(_bgi_renderer, &rect);
    _bgi_rect_valid = 0;
}

static inline void outtextxy(int x, int y, const char* text) {
    _bgi_set_color(_bgi_color);

    /* Simple 5x7 bitmap font - basic ASCII rendering */
    int len = strlen(text);

    /* Draw a placeholder rectangle around the text area */
    for (int i = 0; i < len; i++) {
        /* Draw simple block characters as placeholder */
        SDL_Rect charRect = {x + i * 8 + 1, y + 1, 6, 8};
        SDL_RenderDrawRect(_bgi_renderer, &charRect);
    }
}

#endif /* GRAPHICS_H */
