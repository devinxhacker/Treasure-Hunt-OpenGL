#ifndef START_H
#define START_H

#include <GL/glut.h>
#include<iostream>
#include "charac.h"
#include "players.h"
#include "gba.h"
#include "textgen.h"
/*
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

GLuint textureID; // Global variable for the texture ID

// Function to load a texture using stb_image.h
GLuint loadTexture(const char* filename) {
    int width, height, channels;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);
    if (!data) {
        std::cout << "Failed to load texture\n";
        return 0;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // Load texture data
    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

    // Free the image memory and unbind the texture
    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);

    return texture;
}


// Initialize texture for the background
void initBackgroundTexture() {
    textureID = loadTexture("treasure_back.png");
}

// Draw the background with the loaded texture

void drawBackground() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glBegin(GL_QUADS);
        glTexCoord2f(0.0f, 0.0f); glVertex2i(-1000, 1000);
        glTexCoord2f(1.0f, 0.0f); glVertex2i(1000, 1000);
        glTexCoord2f(1.0f, 1.0f); glVertex2i(1000, -1000);
        glTexCoord2f(0.0f, 1.0f); glVertex2i(-1000, -1000);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

*/


void starter() {
    glClear(GL_COLOR_BUFFER_BIT);
    // Render the "Welcome" text with larger font size and shadow effect
    //glColor3f(0.0, 0.0, 0.0); // Shadow color
    //print("Welcome to Treasure Hunt!!!", -155, 205); // Slightly offset for shadow effect

    //glColor3f(1.0, 0.8, 0.0); // Text color
    //print("Welcome to Treasure Hunt!!!", -150, 200);

    //drawBackground();

    // Draw the start button with a gradient effect
    glBegin(GL_POLYGON);
        glColor3f(1.0, 0.5, 0.0); // Gradient color start
        glVertex2i(-100, 50);
        glVertex2i(100, 50);
        glColor3f(0.8, 0.0, 0.0); // Gradient color end
        glVertex2i(100, -50);
        glVertex2i(-100, -50);
    glEnd();


    // Draw the "Enter" text on the button
    glColor3f(1.0, 1.0, 1.0);
    print("Enter", -40, -5);

    // Draw additional decorative elements
    glColor3f(0, 0, 0);
    print("Press Enter to Begin Your Adventure!", -300, -150); // Additional instruction text

    glColor3f(0.0, 0.0, 0.0);
    print("Welcome to Treasure Hunt!!!", -280, 205, 40); // Slightly offset for shadow effect



    txt_viewer();

    TextGen w[20];
    w[0].setMessage("THE ULTIMATE TREASURE HUNT");
    w[1].setMessage("Instructions:");
    w[2].setMessage("Press \"Arrow Keys \" to move the player");
    w[3].setMessage("Press \"A\" to interact with the objects or peoples");
    w[4].setMessage("Press \"T\" to view tools you have");
    w[5].setMessage("Enjoy your game with full of Adventure and fun!");
    w[6].setMessage("Press \"Enter\" button to start the game.");
    w[7].setMessage("                                                                                    ");
    w[8].setMessage(" ");
    w[9].setMessage ("Made by - ");
    w[10].setMessage("     Kiran Nandi");
    w[11].setMessage("     Jayesh Jadhav");
    w[12].setMessage("     Yash Mehenge");
    w[13].setMessage("Guided by - ");
    w[14].setMessage("     Chetna Nemade Maam");
    w[15].setMessage("Note: Once you enter you have to complete the gamecompletely else if you leave it then your game    will restart from beginning.");
    //w[16].setMessage(" ");
    w[16].setMessage("Copyright Treasure Hunt 2024");

    int l = -54;
    for(int i=0; i<=16; i++){
        if(i==1 || i==15 || i == 16){
            glColor3f(1,0,0);
            w[i].height = l;
            l = w[i].display();
            l -= 54;
            continue;
        }
        else if(i==2 || i == 3 || i==4 || i == 9 || i==13){
            glColor3f(0,0,1);
            w[i].height = l;
            l = w[i].display();
            l-=54;
            continue;
        }
        else if(i == 0){
            glColor3f(0,0,0);
            w[i].height = l;
            l = w[i].display();
            l-=54;
            continue;
        }
        else{
            glColor3f(0,1,0);
            w[i].height = l;
            l = w[i].display();
            l-=54;
            continue;
        }
    }

    glFlush();
}

#endif // START_H
