#ifndef CHARAC_H
#define CHARAC_H

#include <GL/glut.h>
#include <string>

void* chooseFont(int fontSize) {
    if (fontSize <= 10) {
        return GLUT_BITMAP_HELVETICA_10;
    } else if (fontSize <= 12) {
        return GLUT_BITMAP_HELVETICA_12;
    } else if(fontSize <=18 ){
        return GLUT_BITMAP_HELVETICA_18;
    }
    else if (fontSize <= 50){
        return GLUT_BITMAP_TIMES_ROMAN_24;
    }
}

static void print(const std::string& text, float x, float y, int fontSize = 18) {
    void* font = chooseFont(fontSize);

    glRasterPos2f(x, y);

    for (const char& c : text) {
        glutBitmapCharacter(font, c);
    }
}

static void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

#endif
