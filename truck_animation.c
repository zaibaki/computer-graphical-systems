#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

/* ---------- SCREEN & ROAD ---------- */
#define ScreenWidth   800
#define ScreenHeight  600
#define GroundY       480

/* ---------- BUMP ---------- */
#define BUMP_X        400
#define BUMP_RADIUS   5

/* ---------- TRUCK ---------- */
#define WHEEL_RADIUS  6
#define CABIN_YOFFSET 27

int truckX = -160;

/* ---------- UTILITY FUNCTIONS ---------- */
void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
}

void drawFilledRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

void drawFilledCircle(float cx, float cy, float r) {
    int num_segments = 30;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * 3.1415926f * (float)i / (float)num_segments;
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawCircle(float cx, float cy, float r) {
    int num_segments = 30;
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < num_segments; i++) {
        float theta = 2.0f * 3.1415926f * (float)i / (float)num_segments;
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

/* ---------- CITY & MALL ---------- */
void city() {
    int x = 0;
    int heights[] = {120, 140, 100, 160, 130, 150, 110, 145, 120, 135};
    int i = 0;

    /* Regular buildings */
    while (x < ScreenWidth - 250) {
        glColor3f(0.3f, 0.3f, 0.3f); // DARKGRAY
        drawFilledRectangle(x, GroundY - heights[i % 10], x + 70, GroundY);
        
        glColor3f(0.0f, 0.0f, 0.0f); // BLACK outline
        glBegin(GL_LINE_LOOP);
            glVertex2f(x, GroundY - heights[i % 10]);
            glVertex2f(x + 70, GroundY - heights[i % 10]);
            glVertex2f(x + 70, GroundY);
            glVertex2f(x, GroundY);
        glEnd();

        /* Windows */
        glColor3f(1.0f, 1.0f, 0.0f); // YELLOW
        for (int y = GroundY - heights[i % 10] + 15; y < GroundY - 15; y += 25) {
            drawFilledRectangle(x + 25, y, x + 35, y + 10);
        }

        x += 90;
        i++;
    }

    /* Mall */
    glColor3f(0.7f, 0.7f, 0.7f); // LIGHTGRAY
    drawFilledRectangle(x, GroundY - 80, ScreenWidth, GroundY);
    
    glColor3f(0.0f, 0.0f, 0.0f); // BLACK outline
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, GroundY - 80);
        glVertex2f(ScreenWidth, GroundY - 80);
        glVertex2f(ScreenWidth, GroundY);
        glVertex2f(x, GroundY);
    glEnd();

    glColor3f(0.0f, 0.0f, 1.0f); // BLUE
    drawText(x + 50, GroundY - 50, "CITY MALL");
}

/* ---------- ROAD & BUMP ---------- */
void road() {
    glColor3f(1.0f, 1.0f, 1.0f); // WHITE
    glBegin(GL_LINES);
        glVertex2f(0, GroundY);
        glVertex2f(ScreenWidth, GroundY);
    glEnd();

    // Draw bump (semicircle)
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(BUMP_X, GroundY);
    for(int i = 0; i <= 20; i++) {
        float angle = 3.14159f * (float)i / 20.0f;
        float x = BUMP_RADIUS * cosf(angle);
        float y = BUMP_RADIUS * sinf(angle);
        glVertex2f(BUMP_X + x, GroundY - y);
    }
    glEnd();
}

/* ---------- BUMP HEIGHT ---------- */
int bumpHeight(int wheelX) {
    int d = abs(wheelX - BUMP_X);
    if (d < BUMP_RADIUS)
        return (BUMP_RADIUS - d);
    return 0;
}

/* ---------- TRAFFIC LIGHT ---------- */
void trafficLight() {
    glColor3f(1.0f, 1.0f, 1.0f); // WHITE
    glBegin(GL_LINE_LOOP);
        glVertex2f(ScreenWidth - 60, GroundY - 150);
        glVertex2f(ScreenWidth - 40, GroundY - 150);
        glVertex2f(ScreenWidth - 40, GroundY - 90);
        glVertex2f(ScreenWidth - 60, GroundY - 90);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f); // RED
    drawCircle(ScreenWidth - 50, GroundY - 135, 6);

    glColor3f(1.0f, 1.0f, 0.0f); // YELLOW
    drawCircle(ScreenWidth - 50, GroundY - 120, 6);

    glColor3f(0.0f, 1.0f, 0.0f); // GREEN
    drawFilledCircle(ScreenWidth - 50, GroundY - 105, 6);
}

/* ---------- TRUCK ---------- */
void truck(int x) {
    int frontWheel = x + 40;
    int rearWheel  = x + 100;

    int lift = (bumpHeight(frontWheel) + bumpHeight(rearWheel)) / 2;
    int y = GroundY - WHEEL_RADIUS - lift;

    /* Cargo box */
    glColor3f(0.0f, 0.0f, 1.0f); // BLUE
    drawFilledRectangle(x, y - 30, x + 120, y);
    
    glColor3f(0.0f, 0.0f, 0.0f); // BLACK outline
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y - 30);
        glVertex2f(x + 120, y - 30);
        glVertex2f(x + 120, y);
        glVertex2f(x, y);
    glEnd();

    /* Logo */
    glColor3f(1.0f, 1.0f, 1.0f); // WHITE
    drawText(x + 30, y - 22, "Google");

    /* Cabin */
    glColor3f(1.0f, 0.0f, 0.0f); // RED
    glBegin(GL_QUADS);
        glVertex2f(x + 120, y - 30 + CABIN_YOFFSET);
        glVertex2f(x + 155, y - 30 + CABIN_YOFFSET);
        glVertex2f(x + 140, y - 55 + CABIN_YOFFSET);
        glVertex2f(x + 120, y - 55 + CABIN_YOFFSET);
    glEnd();

    /* Cabin window */
    glColor3f(0.0f, 1.0f, 1.0f); // CYAN
    drawFilledRectangle(x + 130, y - 50 + CABIN_YOFFSET, x + 142, y - 38 + CABIN_YOFFSET);

    /* Wheels */
    glColor3f(0.0f, 0.0f, 0.0f); // BLACK
    drawFilledCircle(frontWheel, y, WHEEL_RADIUS);
    drawFilledCircle(rearWheel, y, WHEEL_RADIUS);
}

/* ---------- DISPLAY ---------- */
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    city();
    road();
    trafficLight();
    truck(truckX);
    
    glutSwapBuffers();
}

/* ---------- TIMER ---------- */
void timer(int value) {
    truckX += 3;
    if (truckX > ScreenWidth)
        truckX = -160;
    
    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

/* ---------- INIT ---------- */
void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // BLACK background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, ScreenWidth, ScreenHeight, 0); // Flip Y-axis to match BGI
}

/* ---------- MAIN ---------- */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(ScreenWidth, ScreenHeight);
    glutCreateWindow("Truck Animation - OpenGL");
    
    init();
    
    glutDisplayFunc(display);
    glutTimerFunc(30, timer, 0);
    
    glutMainLoop();
    return 0;
}