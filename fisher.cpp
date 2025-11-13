#include "fisher.h"
#include <GL/glut.h>

Fisher::Fisher(float _x, float _y) : x(_x), y(_y) {}

void Fisher::draw() {
    glPushMatrix();
    glTranslatef(x, y, 0.0f);

    // body
    glColor3f(0.8f, 0.5f, 0.3f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.03f, -0.08f);
        glVertex2f(0.03f, -0.08f);
        glVertex2f(0.03f, 0.02f);
        glVertex2f(-0.03f, 0.02f);
    glEnd();

    // head
    glColor3f(1.0f, 0.8f, 0.6f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.02f, 0.02f);
        glVertex2f(0.02f, 0.02f);
        glVertex2f(0.02f, 0.06f);
        glVertex2f(-0.02f, 0.06f);
    glEnd();

    // hat brim
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-0.03f, 0.06f);
        glVertex2f(0.03f, 0.06f);
        glVertex2f(0.03f, 0.065f);
        glVertex2f(-0.03f, 0.065f);
    glEnd();

    // hat top
    glBegin(GL_QUADS);
        glVertex2f(-0.02f, 0.065f);
        glVertex2f(0.02f, 0.065f);
        glVertex2f(0.02f, 0.09f);
        glVertex2f(-0.02f, 0.09f);
    glEnd();

    // arm holding the fishing rod
    glColor3f(1.0f, 0.8f, 0.6f);
    glBegin(GL_QUADS);
        glVertex2f(0.03f, 0.0f);
        glVertex2f(0.07f, -0.01f);
        glVertex2f(0.07f, 0.0f);
        glVertex2f(0.03f, 0.01f);
    glEnd();

    glPopMatrix();
}
