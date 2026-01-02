#ifndef SANDSTROM_H
#define SANDSTROM_H

#include <GL/glut.h>
#include "players.h"
#include "assets.h"
#include <math.h>
#include "textgen.h"


void sandstrom_T() {
    glClear(GL_COLOR_BUFFER_BIT);
    refreshgrid();

    markObstacle(-1000, 660, 2000, 340);

    int siz = 100; // Size of each sand patch

    // Loop to create a grid of sand patches with variations
    for (int x = -1000; x < 1000; x += siz) {
        for (int y = -1000; y < 1000; y += siz) {
            drawSandPatch(x, y, x + siz, y + siz);
        }
    }

    //left hill
    hill(-550, 950, 400, 250);
    hill(-800, 980, 200, 280);
    hill(-950, 980, 200, 280);
    hill(-300, 980, 200, 280);
    hill(0, 950, 400, 250);
    hill(-200, 980, 200, 280);
    //right hill
    hill(550, 950, 400, 250);
    hill(800, 980, 200, 280);
    hill(950, 980, 200, 280);
    hill(300, 980, 200, 280);
    hill(200, 980, 200, 280);

    for(int i=720; i>=-1000; i-=60){
        stone(-940, i+20, 60, 40);
        stone(-900, i-20, 40, 30);
        stone(-980, i, 80, 60);
        stone(-960, i-30, 80, 60);

        stone(960, i+20, 60, 40);
        stone(920, i-10, 40, 30);
        stone(1000, i, 80, 60);
        stone(980, i-30, 80, 60);
    }



    drawRandomLake(-280, -120, 300, 150);  // Random lake at (200, -200), radiusX = 300, radiusY = 150
    drawRandomLake(740, -720, 200, 100);  // Another random lake at (-400, 100)


    // Draw grass patches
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
    // ... (other grass patches)


    stone(840, 180, 60, 40);
    stone(800, 180, 60, 40);
    stone(780, 160, 60, 40);
    stone(760, 140, 60, 40);
    stone(770, 120, 60, 40);
    stone(770, 100, 60, 40);
    stone(760, 80, 60, 40);
    stone(880, 160, 60, 40);
    stone(890, 140, 60, 40);
    stone(900, 120, 60, 40);
    stone(890, 100, 60, 40);
    stone(900, 80, 60, 40);

    stone(840, 160, 60, 40);
    stone(800, 160, 60, 40);
    stone(780, 140, 60, 40);
    stone(760, 120, 60, 40);
    stone(770, 100, 60, 40);
    stone(770, 80, 60, 40);
    stone(760, 60, 60, 40);
    stone(880, 140, 60, 40);
    stone(890, 120, 60, 40);
    stone(900, 100, 60, 40);
    stone(890, 80, 60, 40);
    stone(900, 60, 60, 40);

    stone(840, 140, 60, 40);
    stone(800, 140, 60, 40);
    stone(780, 120, 60, 40);
    stone(760, 100, 60, 40);
    stone(770, 80, 60, 40);
    stone(770, 60, 60, 40);
    stone(760, 40, 60, 40);
    stone(880, 120, 60, 40);
    stone(890, 100, 60, 40);
    stone(900, 80, 60, 40);
    stone(890, 60, 60, 40);
    stone(900, 40, 60, 40);
    drawCave(780, 40, 100, 100);
    //drawCactus(820, 20);


    for(int i=-1000; i<=1000; i+=200){
        stone(i, 720, 60, 40);
        stone(i+100, 720, 40, 30);
        stone(i+250, 720, 80, 60);
    }

    for(int i=-1000; i<=1000; i+=150){
        stone(i, -940, 20, 40);
        stone(i+100, -960, 40, 30);
        stone(i+250, -940, 80, 60);
        stone(i+200,-940, 60, 40);
        stone(i+10, -970, 100, 120);
    }
    // Random stone placements and sizes
    stone(100, 300, 70, 50);
    stone(200, 400, 90, 60);
    stone(-150, 250, 60, 40);
    stone(50, 500, 100, 80);
    stone(400, 550, 80, 50);
    stone(-200, 600, 50, 30);
    stone(300, 350, 110, 70);
    stone(450, 250, 70, 40);
    stone(-300, 450, 80, 60);
    stone(50, 150, 100, 50);
    stone(250, 200, 60, 40);
    stone(-400, 100, 90, 60);
    stone(500, 50, 120, 90);
    stone(-350, 600, 70, 50);
    stone(150, 100, 80, 40);
    stone(-450, 350, 110, 80);
    stone(350, 450, 90, 50);
    stone(-500, 550, 50, 30);
    stone(200, 600, 60, 40);
    stone(-50, 500, 80, 60);
    stone(-900, 700, 80, 50);

    stone(50, -800, 100, 60);
    stone(-700, 250, 70, 40);
    stone(600, -600, 120, 80);
    stone(-500, 550, 90, 50);
    stone(450, -450, 110, 70);
    stone(-400, 300, 60, 35);
    stone(300, -250, 75, 45);
    stone(-250, 100, 95, 55);
    stone(200, -150, 80, 50);
    stone(-100, 50, 65, 40);
    stone(50, -100, 85, 55);
    stone(950, -550, 120, 70);
    stone(-850, -450, 100, 60);
    stone(700, 450, 90, 45);
    stone(-650, -900, 110, 65);
    stone(550, 700, 70, 40);
    stone(-400, -600, 80, 50);
    stone(350, 500, 95, 60);
    stone(-200, -450, 85, 55);
    stone(100, 350, 100, 50);
    stone(-50, -250, 75, 45);
    stone(150, -150, 65, 40);
    stone(-300, 200, 110, 65);
    stone(450, -350, 90, 55);
    stone(-500, 0, 80, 50);
    stone(600, -950, 100, 70);
    stone(-700, 200, 120, 80);
    stone(550, -850, 85, 45);
    stone(-850, 100, 75, 40);




    // Draw houses
    house2(-300, 300);
    house2(-300, -400);
    house2(-600, 500);
    house2(650, 500);



    // Draw cactus
    drawCactus(200, 300);
    drawCactus(-200, 600);
    drawCactus(-500, -300);



    hospital(600,-400); // Example coordinates
    player(playerX, playerY, mov); // Draw player at the updated position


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

    w1.setMessage("This is Sandstrom city! This is a sandy desert with huge storm of winds blowing out of dust making the environment dusty.");

    int l = w1.display();
    l -= 54;

    setColor(1.0, 1.0, 1.0);


    glutPostRedisplay();
    glutSwapBuffers();
    glFlush();

}



#endif // SANDSTROM_H
