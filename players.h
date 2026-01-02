#ifndef PLAYERS_H
#define PLAYERS_H

#include <GL/glut.h>
#include "assets.h"
#include "gba.h"
#include<string>
using namespace std;

int window = 1;
int playerX = -820; // Initial X position of player
int playerY = 780; // Initial Y position of player
char mov = 'd';

//get player position
int getPlayerX() { return playerX; }
int getPlayerY() { return playerY; }
char getMov() { return mov; }
int getScene() { return window; }


void player(GLint x=0, GLint y=180, char direction = 'd'){

    //hair
    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(x-12, y+33);
    glVertex2i(x+12, y+33);
    glVertex2i(x+12, y+10);
    glVertex2i(x-12, y+10);
    glEnd();

    //head
    glColor3f(1.0, 0.8, 0.6);
    glBegin(GL_POLYGON);
    glVertex2i(x-10, y+30);
    glVertex2i(x+10, y+30);
    glVertex2i(x+10, y+10);
    glVertex2i(x+2, y+10);
    glVertex2i(x+2, y+5);
    glVertex2i(x-2, y+5);
    glVertex2i(x-2, y+10);
    glVertex2i(x-10, y+10);
    glEnd();



    //body
    glColor3f(0.0, 0.0, 1.0); // Dress color
    glBegin(GL_POLYGON);
    glVertex2i(x-10, y-10);
    glVertex2i(x+10, y-10);
    glVertex2i(x+10, y+5);
    glVertex2i(x-10, y+5);
    glEnd();

    //frock
    glBegin(GL_POLYGON);
    glVertex2i(x-15, y-25);
    glVertex2i(x+15, y-25);
    glVertex2i(x+10, y-10);
    glVertex2i(x-10, y-10);
    glEnd();

    glLineWidth(1.5);
    // Draw legs
    glColor3f(0.5f, 0.3f, 0.2f); // Leg color
    glBegin(GL_LINES);
    glVertex2i(x-5, y-25);
    glVertex2i(x-5, y-40);
    glVertex2i(x+5, y-25);
    glVertex2i(x+5, y-40);
    glEnd();

    // Draw arms based on direction
    if (direction == 'r') { // Facing right
        //hair
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_POLYGON);
        glVertex2i(x-12, y+33);
        glVertex2i(x, y+33);
        glVertex2i(x, y+10);
        glVertex2i(x-12, y+10);
        glEnd();

        //arm
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_LINES);
        glVertex2i(x, y-8);
        glVertex2i(x, y+5);
        glEnd();

    } else if (direction == 'l') { // Facing left
        //hair
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_POLYGON);
        glVertex2i(x, y+33);
        glVertex2i(x+12, y+33);
        glVertex2i(x+12, y+10);
        glVertex2i(x, y+10);
        glEnd();

        //arm
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_LINES);
        glVertex2i(x, y-8);
        glVertex2i(x, y+5);
        glEnd();

    } else if (direction == 'u') { // Facing up (back)
        //hair
        glColor3f(0.0, 0.0, 0.0);
        glBegin(GL_POLYGON);
        glVertex2i(x-12, y+33);
        glVertex2i(x+12, y+33);
        glVertex2i(x+12, y+10);
        glVertex2i(x-12, y+10);
        glEnd();

        //right arm
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_LINES);
        glVertex2i(x-10, y-10);
        glVertex2i(x-10, y+8);
        glEnd();

        //left arm
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_LINES);
        glVertex2i(x+10, y-10);
        glVertex2i(x+10, y+8);
        glEnd();

    } else { // Facing down (front) or default
        //head
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_POLYGON);
        glVertex2i(x-10, y+30);
        glVertex2i(x+10, y+30);
        glVertex2i(x+10, y+10);
        glVertex2i(x+2, y+10);
        glVertex2i(x+2, y+5);
        glVertex2i(x-2, y+5);
        glVertex2i(x-2, y+10);
        glVertex2i(x-10, y+10);
        glEnd();

        //right arm
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_LINES);
        glVertex2i(x-10, y);
        glVertex2i(x-10, y-10);
        glEnd();

        //left arm
        glColor3f(1.0, 0.8, 0.6);
        glBegin(GL_LINES);
        glVertex2i(x+10, y);
        glVertex2i(x+10, y-10);
        glEnd();
    }
    glColor3f(0 , 0, 0);
    string position = to_string(getPlayerX()) + "," + to_string(getPlayerY());
    //print(position, x-30, y-70, 10);

    glPopMatrix(); // Restore the previous transformation matrix
}



void play(int key, int x, int y) {
    int newX = playerX;
    int newY = playerY;
    char dir = mov;

    switch (key) {
        case GLUT_KEY_UP: // Move up
            newY += 20;
            dir = 'u';
            break;
        case GLUT_KEY_DOWN: // Move down
            newY -= 20;
            dir = 'd';
            break;
        case GLUT_KEY_LEFT: // Move left
            newX -= 20;
            dir = 'l';
            break;
        case GLUT_KEY_RIGHT: // Move right
            newX += 20;
            dir = 'r';
            break;
    }

    if (canMove(newX, newY)) { // Check if the new position is on the allowed ground
        playerX = newX;
        playerY = newY;
        if((playerX == 820 || playerX==840) && (playerY == 80 || playerY == 60 || playerY == 100) && window==200 && dir=='u'){
            window = 300;
            playerX = 820;
            playerY = -920;
            refreshgrid();
            glutPostRedisplay();
        }
    }
    else{
        if(playerX == 600 && playerY == 240 && window==2 && dir=='u'){ //greenleaf->library
            window = 101;
            playerX = 0;
            playerY = -900;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 0 && playerY == -900 && window==101 && dir=='d'){ //library -> greenleaf
            window = 2;
            playerX = 600;
            playerY = 240;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 100 && playerY == -40 && window==2 && dir=='u'){ //greenleaf -> home
            window = 102;
            playerX = 0;
            playerY = -900;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 0 && playerY == -900 && window==102 && dir=='d'){ //home -> greenleaf
            window = 2;
            playerX = 100;
            playerY = -40;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 820 && playerY == 940 && window==2 && dir=='u'){ //greenleaf -> sandstrom
            window = 200;
            playerX = 820;
            playerY = -920;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 820 && playerY == -920 && window==200 && dir=='d'){ //sandstrom -> greenleaf
            window = 2;
            playerX = 820;
            playerY = 940;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 780 && playerY == 40 && window==200 && dir=='u'){
            window = 300;
            playerX = 820;
            playerY = -920;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 820 && playerY == -940 && window==300 && dir=='d'){ //snowland -> sandstrom
            window = 200;
            playerX = 820;
            playerY = 80;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == -300 && playerY == 160 && window==2 && dir=='u'){ //greenleaf -> strangehs
            window = 103;
            playerX = 0;
            playerY = -900;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 0 && playerY == -900 && window==103 && dir=='d'){ //strangehs -> greenleaf
            window = 2;
            playerX = -300;
            playerY = 160;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == -300 && playerY == -540 && window==2 && dir=='u'){ //greenleaf -> hs1
            window = 104;
            playerX = 0;
            playerY = -900;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == -500 && playerY == -640 && window==2 && dir=='u'){ //greenleaf -> hs2
            window = 104;
            playerX = 0;
            playerY = -900;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 0 && playerY == -900 && window==104 && dir=='d'){ //hs1-> greenleaf
            window = 2;
            playerX = -300;
            playerY = -540;
            refreshgrid();
            glutPostRedisplay();
        }
        else if(playerX == 0 && playerY == -900 && window==104 && dir=='d'){ //hs2-> greenleaf
            window = 2;
            playerX = -500;
            playerY = -640;
            refreshgrid();
            glutPostRedisplay();
        }
    }
    mov = dir;
    glutPostRedisplay();
}

#endif // PLAYERS_H
