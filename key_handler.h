#ifndef KEY_HANDLER_H
#define KEY_HANDLER_H

#include <iostream>
#include "gba.h"
#include "players.h"
#include "start.h"
using namespace std;


bool isFullScreen = true; // Track full-screen state

void toggleFullScreen() {
    if (isFullScreen) {
        glutReshapeWindow(1400, 787.5); // Windowed mode with custom size
        isFullScreen = false;
    } else {
        glutFullScreen(); // Switch to full-screen
        isFullScreen = true;
    }
}


char Key = 'e';
// Keyboard callback function
void keyboard(unsigned char key, int x, int y) {
    if (key == 13 && window==1) {
        window = 102;
        glutPostRedisplay();
    }
    if (key == 27) { // ASCII code for the "Escape" key
        toggleFullScreen();
    }
    if (key==13){
        Key = 13;
    }
}

char getKey(){ return Key; }

#endif // KEY_HANDLER_H
