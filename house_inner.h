#ifndef HOUSE_INNER_H_INCLUDED
#define HOUSE_INNER_H_INCLUDED

#include <GL/glut.h>
#include "players.h"
#include "assets.h"
#include <math.h>
#include<string.h>
#include "textgen.h"



void sofa_set(int x, int y, int width, int height, float r, float g, float b)
{
    glColor3f(r,g,b);
    markObstacle(x+100, y, width-100, 50);
    glBegin(GL_POLYGON);
        glVertex2i(x+100, y);
        glVertex2i(x+width-100, y);
        glVertex2i(x+width-100, y-50);
        glVertex2i(x+100, y-50);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2i(x+100, y-50);
        glVertex2i(x+width-100, y-50);
        glVertex2i(x+width-110, y-100);
        glVertex2i(x+110, y-100);
    glEnd();
    glColor3f(0.59, 0.59, 0.59);
    glLineWidth(0.5);
    glBegin(GL_LINES);
        glVertex2i(x+100, y-50);
        glVertex2i(x+width-100, y-50);
    glEnd();

    glLineWidth(3);

    //Leg - sofa up
    glColor3f(0.41, 0.22, 0.06);
    glBegin(GL_LINES);
        glVertex2i(x+width-120, y-100);
        glVertex2i(x+width-120, y-110);
        glVertex2i(x+120, y-100);
        glVertex2i(x+120, y-110);
    glEnd();

    int numSegments = 50;
    int radius = 60;
    float angle;
    glColor3f(0.8, 0.4, 0.0); // brown color for table
    glBegin(GL_POLYGON);
        for (int i = 0; i < numSegments; i++) {
            angle = 2.0f * 3.1415926f * float(i) / float(numSegments); // angle for each segment
            glVertex2i(x+width/2 + cos(angle) * radius, y - 250 + sin(angle) * radius); // center at (x, y-50)
        }
    glEnd();

}


void bed(int x, int y, int width, int height)
{
    // Bed frame:
    markObstacle(x, y - height - height / 5 + 20, width + 20, height - 20);
    glColor3f(0.58, 0.29, 0);  // Brown color for the bed frame
    glBegin(GL_POLYGON);
        glVertex2i(x, y);
        glVertex2i(x + width, y);
        glVertex2i(x + width, y - height);
        glVertex2i(x, y - height);
    glEnd();

    // Bed legs:
    int legWidth = width / 10;
    int legHeight = height / 6;
    glColor3f(0.4, 0.2, 0);  // Darker brown for the legs
    glBegin(GL_POLYGON);  // Left leg
        glVertex2i(x, y - height);
        glVertex2i(x + legWidth, y - height);
        glVertex2i(x + legWidth, y - height - legHeight);
        glVertex2i(x, y - height - legHeight);
    glEnd();

    glBegin(GL_POLYGON);  // Right leg
        glVertex2i(x + width - legWidth, y - height);
        glVertex2i(x + width, y - height);
        glVertex2i(x + width, y - height - legHeight);
        glVertex2i(x + width - legWidth, y - height - legHeight);
    glEnd();


    // Pillow:
    int pillowHeight = height / 8;
    int pillowWidth = width / 2;
    glColor3f(1, 1, 1);  // White color for the pillow
    glBegin(GL_POLYGON);
        glVertex2i(x + width / 4, y - height / 8);
        glVertex2i(x + width / 4 + pillowWidth, y - height / 8);
        glVertex2i(x + width / 4 + pillowWidth, y);
        glVertex2i(x + width / 4, y);
    glEnd();

}

void bed_sheet(int x, int y, int width, int height)
{
    // Bed sheet:
    glColor3f(1, 0, 1);  // Magenta color for the bed sheet
    glBegin(GL_POLYGON);
        glVertex2i(x, y - height / 4);
        glVertex2i(x + width, y - height / 4);
        glVertex2i(x + width, y - height);
        glVertex2i(x, y - height);
    glEnd();
}


void inner_wall(int x, int y, int width, int height)
{
    markObstacle(x-40,y-height,width+40, height);
    glColor3f(0.22, 0.11, 0);
    glBegin(GL_POLYGON);
        glVertex2i(x,y);
        glVertex2i(x+width, y);
        glVertex2i(x+width, y-height);
        glVertex2i(x, y-height);
    glEnd();

    if(width<height){
        glColor3f(0.87, 0.67, 0.52);
        glBegin(GL_POLYGON);
            glVertex2i(x,y);
            glVertex2i(x-40, y);
            glVertex2i(x-40, y-height+10);
            glVertex2i(x, y-height);
        glEnd();
    }
}


void home()
{
    glClear(GL_COLOR_BUFFER_BIT);
    refreshgrid();
    glBegin(GL_POLYGON);
        glColor3f(0.69, 0.69, 0.74);
        glVertex2i(-1000, 1000);
        glVertex2i(1000, 1000);
        glVertex2i(1000, -1000);
        glVertex2i(-1000, -1000);
    glEnd();
    walls();
    boundary();
    glColor3f(1,1,1);
    print("Your Home", -20, 960);
    exit(0, -940);
    sofa_set(-260, 260, 2*260, 2*260, 0.92, 0.38, 0.28);
    bed(-860, 820, 80, 180);
    player(playerX, playerY, mov);      ////   PLayer
    bed_sheet(-860, 820, 80, 180);
    inner_wall(-640, 940, 20, 360);
    inner_wall(-940, 500, 300, 20);

    txt_viewer();

    TextGen w[20];
    glColor3f(0, 0, 1);
    w[0].setMessage("Welcome to Treasure Hunt! Enjoy your adventure.");
    int l = w[0].display();

    l-=54;

    glColor3f(1,0,0);
    w[1].height = l;
    w[1].setMessage("This is your Home! ");
    l = w[1].display();

    l-=54;

    glColor3f(1,0,0);
    w[2].height = l;
    w[2].setMessage("Mom: Go out your grandpa in the library calling you asap!");
    l = w[2].display();


    setColor(1.0, 1.0, 1.0);
    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();

}




void strange_hs(int lib_visited)
{
    glClear(GL_COLOR_BUFFER_BIT);
    refreshgrid();
    glBegin(GL_POLYGON);
        glColor3f(0.69, 0.69, 0.74);
        glVertex2i(-1000, 1000);
        glVertex2i(1000, 1000);
        glVertex2i(1000, -1000);
        glVertex2i(-1000, -1000);
    glEnd();
    walls();
    boundary();
    glColor3f(1,1,1);
    print("Old House", -20, 960);
    exit(0, -940);
    sofa_set(-260, 260, 2*260, 2*260, 0.92, 0.38, 0.28);
    bed(-860, 820, 80, 180);
    player(playerX, playerY, mov);      ////   PLayer
    bed_sheet(-860, 820, 80, 180);
    inner_wall(-640, 940, 20, 360);
    inner_wall(-940, 500, 300, 20);

    txt_viewer();

    TextGen w[20];
    glColor3f(0, 0, 1);
    w[0].setMessage("This is a old house!");
    int l = w[0].display();

    l-=54;

    glColor3f(1,0,0);
    w[1].height = l;
    w[1].setMessage("No one leaving here!");
    l = w[1].display();

    l-=54;

    glColor3f(1,0,0);
    w[2].height = l;
    w[2].setMessage("Hint: Their is no road in-front of this house! Why??");
    if(lib_visited==2){
        l = w[2].display();
    }


    setColor(1.0, 1.0, 1.0);
    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();

}



void ot_hs()
{
    glClear(GL_COLOR_BUFFER_BIT);
    refreshgrid();
    glBegin(GL_POLYGON);
        glColor3f(0.69, 0.69, 0.74);
        glVertex2i(-1000, 1000);
        glVertex2i(1000, 1000);
        glVertex2i(1000, -1000);
        glVertex2i(-1000, -1000);
    glEnd();
    walls();
    boundary();
    glColor3f(1,1,1);
    print("A house", -20, 960);
    exit(0, -940);
    sofa_set(-260, 260, 2*260, 2*260, 0.92, 0.38, 0.28);
    bed(-860, 820, 80, 180);
    player(playerX, playerY, mov);      ////   PLayer
    bed_sheet(-860, 820, 80, 180);
    inner_wall(-640, 940, 20, 360);
    inner_wall(-940, 500, 300, 20);

    txt_viewer();

    TextGen w[20];
    glColor3f(0, 0, 1);
    w[0].setMessage("This is a house!");
    int l = w[0].display();

    l-=54;

    glColor3f(1,0,0);
    w[1].height = l;
    w[1].setMessage("Are you a unwelcome visitor?");
    l = w[1].display();

    l-=54;

    glColor3f(1,0,0);
    w[2].height = l;
    w[2].setMessage("Not thief I guess!");
    l = w[2].display();


    setColor(1.0, 1.0, 1.0);
    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();

}


#endif // HOUSE_INNER_H_INCLUDED
