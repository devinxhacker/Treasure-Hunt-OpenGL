#ifndef GREENLEAF_H
#define GREENLEAF_H

#include "players.h"
#include <GL/glut.h>
#include "assets.h"
#include <math.h>
#include "textgen.h"




void greenleaf_T(int lib_visited=0) {
    glClear(GL_COLOR_BUFFER_BIT);
    refreshgrid();
    glBegin(GL_POLYGON);
        // Darker green for bottom to simulate shadow/ground depth
        glColor3f(0.1f, 0.5f, 0.1f);
        glVertex2i(-1000, -1000); // Bottom-left
        glVertex2i(1000, -1000);  // Bottom-right

        // Lighter green on top to simulate sunlight effect on grass
        glColor3f(0.2f, 0.8f, 0.2f);
        glVertex2i(1000, 1000);   // Top-right
        glVertex2i(-1000, 1000);  // Top-left
    glEnd();

    glBegin(GL_POLYGON);
        glColor3f(0.48, 0.82, 0.82);
        glVertex2i(-1000, -800);
        glVertex2i(1000, -800);
        glVertex2i(1000, -1000);
        glVertex2i(-1000, -1000);
    glEnd();


    int h = 60;
    stone(840, 980+h, 60, 40);
    stone(800, 980+h, 60, 40);
    stone(780, 960+h, 60, 40);
    stone(760, 940+h, 60, 40);
    stone(770, 920+h, 60, 40);
    stone(770, 900+h, 60, 40);
    stone(760, 880+h, 60, 40);
    stone(880, 960+h, 60, 40);
    stone(890, 940+h, 60, 40);
    stone(900, 920+h, 60, 40);
    stone(890, 900+h, 60, 40);
    stone(900, 880+h, 60, 40);

    stone(840, 960+h, 60, 40);
    stone(800, 960+h, 60, 40);
    stone(780, 940+h, 60, 40);
    stone(760, 920+h, 60, 40);
    stone(770, 900+h, 60, 40);
    stone(770, 880+h, 60, 40);
    stone(760, 860+h, 60, 40);
    stone(880, 940+h, 60, 40);
    stone(890, 920+h, 60, 40);
    stone(900, 900+h, 60, 40);
    stone(890, 880+h, 60, 40);
    stone(900, 860+h, 60, 40);

    stone(840, 940+h, 60, 40);
    stone(800, 940+h, 60, 40);
    stone(780, 920+h, 60, 40);
    stone(760, 900+h, 60, 40);
    stone(770, 880+h, 60, 40);
    stone(770, 860+h, 60, 40);
    stone(760, 840+h, 60, 40);
    stone(880, 920+h, 60, 40);
    stone(890, 900+h, 60, 40);
    stone(900, 880+h, 60, 40);
    stone(890, 860+h, 60, 40);
    stone(900, 840+h, 60, 40);
    drawCave(780, 900, 100, 100);


    road(620, 300, 40, 960);
    road(620, -660, 1140, 40);
    //road(-640,-60, 40, 1060); // from sea
    road(620, -60, 500, 40);

    //to houses
    road(120, 0, 40, 100);
    road(-480, -560, 40, 100);
    road(-280, -460, 40, 200);

    grass(700, 600);
    grass(-700, 600);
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
    grass(700, -400);
    grass(-500, -300);
    grass(400, -400);
    grass(-300, -500);
    grass(200, -600);
    grass(-100, -700);

    sea(-1000, -800, 2000, 200);
    player(playerX, playerY, mov); // Draw player at the updated position
    int px = getPlayerX();
    int py = getPlayerY();
    char d = getMov();

    house1(100, 100);
    house1(-300, 300);
    house1(-300, -400);
    house1(-500, -500);
    for(int i = 1000; i >= -700; i -= 200) {  // Window - left forest
        tree1(-950, i);
        tree1(-850, i);
        tree1(900, i);
        tree1(1000, i);
    }

    for(int j = -750; j <= 750; j += 100){
        tree1(j, 1000);
    }

    tree1(0, 0);
    library(600,400);


    txt_viewer();

    TextGen w[100];
    w[0].setMessage("This is Green Leaf town! This is a green town with full of greenery and tree");
    int l = w[0].display();
    l-=54;
    if(lib_visited==2){
        w[1].setMessage("Here you will have to find the green diamond!!!");
        w[2].setMessage("Hint: The strange house!");
        w[1].height = l;
        l = w[1].display();
        l-=54;
        l-=54;
        w[2].height = l;
        l = w[2].display();
        l-=54;
        w[3].height = l;
        w[3].setMessage("A box found ! Need a key to open! Search Key !");
        if(px == -300 && py == 400 && d == 'd'){
            l = w[3].display();
            l-=54;
            w[4].height = l;
            w[4].setMessage("Hint: The cave!");
            l = w[4].display();
        }
    }

    setColor(1.0, 1.0, 1.0);

    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();
}

#endif // GREENLEAF_H
