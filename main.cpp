#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <string>
#include "fisher.h"

#define MAX_FISH 5
#define MAX_PARTICLES 50

// Game variables
float boatX = 0.0f;
float hookY = 0.7f;
bool isHookDropping = false;
int score = 0;
float timeOfDay = 0.0f; // day-night cycle

Fisher* fisher; // fisherman object

// Fish structure
struct Fish {
    float x, y;
    float speed;
    bool alive;
} fish[MAX_FISH];

// Particle (splash)
struct Particle {
    float x, y;
    float vx, vy;
    float life;
} particles[MAX_PARTICLES];

// Utility
float frand(float a, float b) {
    return a + static_cast <float> (rand()) / 
          (static_cast <float> (RAND_MAX/(b-a)));
}

// Reset fish
void resetFish(int i) {
    fish[i].x = frand(-0.9, 0.9);
    fish[i].y = frand(-0.6, -0.2);
    fish[i].speed = frand(0.005, 0.015) * (rand()%2==0 ? 1 : -1);
    fish[i].alive = true;
}

void initFish() {
    for (int i = 0; i < MAX_FISH; i++)
        resetFish(i);
}

// Splash particles
void spawnParticles(float fx, float fy) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = fx;
        particles[i].y = fy;
        particles[i].vx = frand(-0.02, 0.02);
        particles[i].vy = frand(0.01, 0.03);
        particles[i].life = frand(0.3, 0.6);
    }
}

// Draw text
void drawText(float x, float y, std::string s) {
    glRasterPos2f(x, y);
    for (char c : s)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

// Draw fish shape
void drawFishShape(float cx, float cy, bool flip) {
    glPushMatrix();
    glTranslatef(cx, cy, 0);

    if (flip) glScalef(-1, 1, 1);

    // body
    glColor3f(1.0, 0.5, 0.1);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float rad = i * 3.14159 / 180;
        glVertex2f(cos(rad) * 0.05, sin(rad) * 0.03);
    }
    glEnd();

    // tail
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.05, 0.02);
        glVertex2f(-0.09, 0.0);
        glVertex2f(-0.05, -0.02);
    glEnd();

    glPopMatrix();
}

// Update and draw fish
void updateFish() {
    for (int i = 0; i < MAX_FISH; i++) {
        fish[i].x += fish[i].speed;

        if (fish[i].x > 1.0 || fish[i].x < -1.0)
            fish[i].speed *= -1;

        if (fish[i].alive)
            drawFishShape(fish[i].x, fish[i].y, fish[i].speed < 0);
    }
}

// Draw boat
void drawBoat() {
    float bob = sin(glutGet(GLUT_ELAPSED_TIME) * 0.002) * 0.02;

    glPushMatrix();
    glTranslatef(boatX, 0.8 + bob, 0);

    glColor3f(0.4, 0.1, 0.0);
    glBegin(GL_POLYGON);
        glVertex2f(-0.15, 0.02);
        glVertex2f(0.15, 0.02);
        glVertex2f(0.1, -0.05);
        glVertex2f(-0.1, -0.05);
    glEnd();

    glPopMatrix();
}

// Draw hook
void drawHook() {
    glLineWidth(2);

    glBegin(GL_LINES);
        glColor3f(0, 0, 0);
        glVertex2f(boatX, 0.78);
        glVertex2f(boatX, hookY);
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2f(boatX - 0.01, hookY);
        glVertex2f(boatX + 0.01, hookY);
        glVertex2f(boatX, hookY - 0.02);
    glEnd();
}

// Update hook motion
void updateHook() {
    if (isHookDropping)
        hookY -= 0.01;
    else
        hookY += 0.02;

    if (hookY < -0.75)
        isHookDropping = false;

    if (hookY > 0.75)
        hookY = 0.75;
}

// Collision
void checkCollision() {
    for (int i = 0; i < MAX_FISH; i++) {
        if (!fish[i].alive) continue;

        float dx = boatX - fish[i].x;
        float dy = hookY - fish[i].y;

        if (dx*dx + dy*dy < 0.01) {
            fish[i].alive = false;
            score++;

            spawnParticles(fish[i].x, fish[i].y);
            resetFish(i);
        }
    }
}

// Particle animation
void updateParticles(float dt) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].life > 0) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;
            particles[i].vy -= 0.001;
            particles[i].life -= dt;

            glPointSize(3);
            glBegin(GL_POINTS);
                glColor3f(1, 1, 1);
                glVertex2f(particles[i].x, particles[i].y);
            glEnd();
        }
    }
}

// Water background
void drawWater() {
    float c = 0.5 + 0.5 * sin(timeOfDay);

    glBegin(GL_QUADS);
        glColor3f(0.0, 0.2 * c, 0.4);
        glVertex2f(-1, -1);
        glVertex2f(1, -1);
        glColor3f(0.0, 0.5 * c, 0.8);
        glVertex2f(1, 1);
        glVertex2f(-1, 1);
    glEnd();
}

// Display
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawWater();
    drawBoat();
    fisher->x = boatX;  
    fisher->draw();
    updateFish();
    drawHook();
    checkCollision();
    updateParticles(0.016);

    drawText(-0.95, 0.9, "Score: " + std::to_string(score));

    glutSwapBuffers();
}

// Timer
void timer(int) {
    updateHook();
    timeOfDay += 0.002;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// Keyboard
void keyboard(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT && boatX > -0.85)
        boatX -= 0.05;

    if (key == GLUT_KEY_RIGHT && boatX < 0.85)
        boatX += 0.05;

    if (key == GLUT_KEY_DOWN)
        isHookDropping = true;
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Fishing Game - Fancy Level");

    initFish();

    fisher = new Fisher(0.0f, 0.85f);

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutSpecialFunc(keyboard);

    glutMainLoop();
}