#ifndef TEXTGEN_H
#define TEXTGEN_H

#include <string>
#include <vector>
#include <GL/gl.h>
#include <GL/glut.h>
#include "charac.h"


class TextGen {
public:
    std::vector<std::string> messageQueue; // Store each message part
    int currentMessageIndex; // Track which part of the message is being displayed
    int maxCharsPerLine; // Number of characters per line for text box
    int height;
    bool isVisible; // Flag to control text visibility

    TextGen() : currentMessageIndex(0), maxCharsPerLine(50), height(-54), isVisible(true){}

    void setMessage(const std::string& message) {
        messageQueue = splitMessage(message, maxCharsPerLine); // Split message into parts
        currentMessageIndex = 0;
        isVisible = true; // Show message when set
    }

    std::vector<std::string> splitMessage(const std::string& message, int maxLength) {
        std::vector<std::string> lines;
        int start = 0;
        while (start < message.size()) {
            int last = start + maxLength;
            if (last >= message.size()) last = message.size();
            lines.push_back(message.substr(start, last - start));
            start = last;
        }
        return lines;
    }

    int display() {
        if (isVisible) {
            // Display each line in the message queue
            while (currentMessageIndex < messageQueue.size()) {
                print(messageQueue[currentMessageIndex], 1030, 960 + height);
                currentMessageIndex++;
                height -= 54;
            }
        } else {
            // Clear the text display area
            glColor3f(1, 1, 1); // Set color to background color (white here)
            glBegin(GL_POLYGON);
                glVertex2i(1000, 1000);
                glVertex2i(1000, -1000);
                glVertex2i(1900, -1000);
                glVertex2i(1900, 1000);
            glEnd();
        }
        return height;
    }

    void hide() {
        isVisible = false;
        currentMessageIndex = 0; // Reset index for future use
    }
};

void txt_viewer()
{
    glColor3f(1, 1, 1); // Set background color for text viewer area
    glBegin(GL_POLYGON);
        glVertex2i(1000, 1000);
        glVertex2i(1000, -1000);
        glVertex2i(1900, -1000);
        glVertex2i(1900, 1000);
    glEnd();
    glColor3f(0, 0, 0); // Set text color to black
}

#endif // TEXTGEN_H
