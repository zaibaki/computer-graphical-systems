#include "graphics.h"
#include "conio.h"
#include <stdlib.h>
#include "dos.h"

/* ---------- SCREEN & ROAD ---------- */
#define ScreenWidth   getmaxx()
#define ScreenHeight  getmaxy()
#define GroundY       (ScreenHeight * 8 / 10)

/* ---------- BUMP ---------- */
#define BUMP_X        (ScreenWidth / 2)
#define BUMP_RADIUS   5

/* ---------- TRUCK ---------- */
#define WHEEL_RADIUS  6
#define CABIN_YOFFSET 27   /* Adjust this to move cabin up/down */

/* ---------- CITY & MALL ---------- */
void city()
{
    int x = 0;
    int heights[] = {120,140,100,160,130,150,110,145,120,135};
    int i = 0;

    /* Regular buildings */
    while (x < ScreenWidth - 250)
    {
        setcolor(DARKGRAY);
        setfillstyle(SOLID_FILL, DARKGRAY);
        rectangle(x, GroundY - heights[i % 10], x + 70, GroundY);
        floodfill(x + 1, GroundY - 1, DARKGRAY);

        /* Windows */
        setcolor(YELLOW);
        for (int y = GroundY - heights[i % 10] + 15; y < GroundY - 15; y += 25)
            rectangle(x + 25, y, x + 35, y + 10);

        x += 90;
        i++;
    }

    /* Mall */
    setcolor(LIGHTGRAY);
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    rectangle(x, GroundY - 80, ScreenWidth, GroundY);
    floodfill(x + 1, GroundY - 1, LIGHTGRAY);

    setcolor(BLUE);
    outtextxy(x + 50, GroundY - 50, "CITY MALL");
}

/* ---------- ROAD & BUMP ---------- */
void road()
{
    setcolor(WHITE);
    line(0, GroundY, ScreenWidth, GroundY);

    setfillstyle(SOLID_FILL, WHITE);
    pieslice(BUMP_X, GroundY, 0, 180, BUMP_RADIUS);
}

/* ---------- BUMP HEIGHT ---------- */
int bumpHeight(int wheelX)
{
    int d = abs(wheelX - BUMP_X);
    if (d < BUMP_RADIUS)
        return (BUMP_RADIUS - d);
    return 0;
}

/* ---------- TRAFFIC LIGHT ---------- */
void trafficLight()
{
    setcolor(WHITE);
    rectangle(ScreenWidth - 60, GroundY - 150,
              ScreenWidth - 40, GroundY - 90);

    setcolor(RED);
    circle(ScreenWidth - 50, GroundY - 135, 6);

    setcolor(YELLOW);
    circle(ScreenWidth - 50, GroundY - 120, 6);

    setcolor(GREEN);
    circle(ScreenWidth - 50, GroundY - 105, 6);
}

/* ---------- TRUCK ---------- */
void truck(int x)
{
    int frontWheel = x + 40;
    int rearWheel  = x + 100;

    int lift = (bumpHeight(frontWheel) + bumpHeight(rearWheel)) / 2;
    int y = GroundY - WHEEL_RADIUS - lift;

    /* Cargo box */
    setcolor(BLUE);
    setfillstyle(SOLID_FILL, BLUE);
    rectangle(x, y - 30, x + 120, y);
    floodfill(x + 1, y - 1, BLUE);

    /* Logo */
    setcolor(WHITE);
    outtextxy(x + 30, y - 22, "Google");

    /* Cabin */
    int cabin[8] = {
        x + 120, y - 30 + CABIN_YOFFSET,
        x + 155, y - 30 + CABIN_YOFFSET,
        x + 140, y - 55 + CABIN_YOFFSET,
        x + 120, y - 55 + CABIN_YOFFSET
    };
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    fillpoly(4, cabin);

    /* Cabin window */
    setcolor(CYAN);
    setfillstyle(SOLID_FILL, CYAN);
    rectangle(x + 130, y - 50 + CABIN_YOFFSET,
              x + 142, y - 38 + CABIN_YOFFSET);
    floodfill(x + 131, y - 45 + CABIN_YOFFSET, CYAN);

    /* Wheels */
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    circle(frontWheel, y, WHEEL_RADIUS);
    floodfill(frontWheel, y, BLACK);
    circle(rearWheel, y, WHEEL_RADIUS);
    floodfill(rearWheel, y, BLACK);
}

/* ---------- MAIN ---------- */
int main()
{
    int gd = DETECT, gm;
    int x = -160;
    int page = 0;

    initgraph(&gd, &gm, "");

    /* Background must be set once */
    setbkcolor(BLACK);
    cleardevice();

    while (!kbhit())
    {
        setactivepage(page);
        cleardevice();

        city();
        road();
        trafficLight();
        truck(x);

        setvisualpage(page);
        page = 1 - page;

        x += 3;
        if (x > ScreenWidth)
            x = -160;

        delay(30);
    }

    getch();
    closegraph();
    return 0;
}