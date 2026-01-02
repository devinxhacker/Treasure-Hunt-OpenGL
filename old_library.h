#ifndef OLD_LIBRARY_H
#define OLD_LIBRARY_H

#include <GL/glut.h>
#include "players.h"
#include "assets.h"
#include <math.h>
#include "textgen.h"
#include "key_handler.h"
#include<iostream>
using namespace std;


void old_library() {
    glClear(GL_COLOR_BUFFER_BIT);
    refreshgrid();
    glBegin(GL_POLYGON);
        glColor3f(0.53, 0.36, 0.22);
        glVertex2i(-1000, 1000);
        glVertex2i(1000, 1000);
        glVertex2i(1000, -1000);
        glVertex2i(-1000, -1000);
    glEnd();
    selfup(-900, 940, 1860);

    self1(-280 , 500, 500);
    self1(1560 , 240, 500);
    boundary();
    self1(-130 , 100);
    self1(20 , 100);
    self1(170, 100);
    self1(320, 100);
    self1(470, 100);

    table(150, 750, 400, 80);
    table(150, 250, 400, 80);
    table(150, -250, 400, 80);

    table(400, 750, 400, 80);
    table(400, 250, 400, 80);
    table(400, -250, 400, 80);

    table(650, 750, 400, 80);
    table(650, 250, 400, 80);
    table(650, -250, 400, 80);

    exit(0, -940);

    player(playerX, playerY, mov);

    //librarian desk with a computer on it
    librarianDesk(300, -720);

    glColor3f(1,1,1);
    print("Library", -20, 960);

    txt_viewer();

    TextGen w[100];
    bool visited_pa = false;

    if(!visited_pa){ w[0].setMessage("GrandPa: Hey child come here! I am sitting here managing this library."); }
    else { w[0].setMessage(" "); }

    int l = w[0].display();
    l-=54;

    w[1].height = l;
    w[1].setMessage("Grandpa: Child see I found this Treasure hunt Map!! Stating: \"The Strange House\" see if you find any treasure.");

    l-=54;


    int px = getPlayerX(), py = getPlayerY();
    char dir = getMov();
    l = w[1].display();



    setColor(1.0, 1.0, 1.0);
    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();
}

#endif // OLD_LIBRARY_H
