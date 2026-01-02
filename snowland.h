#ifndef SNOWLAND_H_INCLUDED
#define SNOWLAND_H_INCLUDED


#include <GL/glut.h>
#include "players.h"
#include "assets.h"
#include <math.h>
#include "textgen.h"

// Function to draw a road (as a rectangle)
/*
void drawRoad(GLint x1, GLint y1, GLint x2, GLint y2) {
    glColor3f(0.3f, 0.3f, 0.3f); // Dark gray color for the road
    glBegin(GL_POLYGON);
        glVertex2i(x1 - 10, y1 - 10);  // Slight offset for road width
        glVertex2i(x1 + 10, y1 + 10);
        glVertex2i(x2 + 10, y2 + 10);
        glVertex2i(x2 - 10, y2 - 10);
    glEnd();
}
*/

void snowland_T() {
    // Ground
    glBegin(GL_POLYGON);
        glColor3f(0.84, 0.87, 0.92);
        glVertex2i(-1000, 1000);
        glVertex2i(1000, 1000);
        glVertex2i(1000, -1000);
        glVertex2i(-1000, -1000);
    glEnd();

    grass(720, 640);
    grass(-760, 600);
    grass(300, 200);
    grass(-600, 500);
    grass(700, 400);
    grass(-500, 300);
    grass(400, 400);
    grass(-300, 500);
    grass(250, -600);
    grass(-100, -700);
    grass(700, -600);
    grass(-700, -600);
    grass(300, -200);
    grass(-600, -500);
    grass(740, -400);
    grass(-500, -300);
    grass(400, -400);
    grass(-300, -500);
    grass(200, -600);
    grass(-100, -700);

    //left mountain
    mountain(-550, 950, 400, 250);
    mountain(-800, 980, 200, 200);
    mountain(-950, 980, 200, 200);
    mountain(-300, 980, 200, 200);
    mountain(-200, 980, 200, 200);
    //right mountain
    mountain(550, 950, 400, 250);
    mountain(800, 980, 200, 200);
    mountain(950, 980, 200, 200);
    mountain(300, 980, 200, 200);
    mountain(200, 980, 200, 200);

    mountain(500, -300, 400, 250);
    mountain(750, -330, 200, 200);
    mountain(900, -330, 200, 200);

    house3(-300, 300);
    house3(-340, -400);
    house3(-600, 500);
    house3(800, 80);

    player(playerX, playerY, mov);

    drawNorwaySpruce(200, 300);
    drawNorwaySpruce(-200, 600);
    drawNorwaySpruce(-700, -300);
    drawNorwaySpruce(600, 680);
    drawNorwaySpruce(800,-600);
    drawNorwaySpruce(-860,700);
    drawNorwaySpruce(100,-700);





    mysterious_house(480,400);

    int h = -80;
    drawCave(780, -1040, 100, 100);
    stone(840, -980, 60, 40);
    stone(800, -980, 60, 40);
    stone(780, -960+h, 60, 40);
    stone(760, -940+h, 60, 40);
    stone(770, -920+h, 60, 40);
    stone(770, -900+h, 60, 40);
    stone(760, -880+h, 60, 40);
    stone(880, -960+h, 60, 40);
    stone(890, -940+h, 60, 40);
    stone(900, -920+h, 60, 40);
    stone(890, -900+h, 60, 40);
    stone(900, -880+h, 60, 40);

    stone(840, -960, 60, 40);
    stone(800, -960, 60, 40);
    stone(780, -940+h, 60, 40);
    stone(760, -920+h, 60, 40);
    stone(770, -900+h, 60, 40);
    stone(770, -880+h, 60, 40);
    stone(760, -860+h, 60, 40);
    stone(880, -940+h, 60, 40);
    stone(890, -920+h, 60, 40);
    stone(900, -900+h, 60, 40);
    stone(890, -880+h, 60, 40);
    stone(900, -860+h, 60, 40);

    stone(840, -940, 60, 40);
    stone(800, -940, 60, 40);
    stone(780, -920+h, 60, 40);
    stone(760, -900+h, 60, 40);
    stone(770, -880+h, 60, 40);
    stone(770, -860+h, 60, 40);
    stone(760, -840+h, 60, 40);
    stone(880, -920+h, 60, 40);
    stone(890, -900+h, 60, 40);
    stone(900, -880+h, 60, 40);
    stone(890, -860+h, 60, 40);
    stone(900, -840+h, 60, 40);




    txt_viewer();

    TextGen w1;

    w1.setMessage("This is SnowLand Towm! Here snow always fall non-stop, cold winds and breeze always flows through this city!");

    int l = w1.display();
    l -= 54;



    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();



}


#endif // SNOWLAND_H_INCLUDED
