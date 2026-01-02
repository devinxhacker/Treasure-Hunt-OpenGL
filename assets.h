#ifndef ASSETS_H
#define ASSETS_H

#include <GL/glut.h>
#include <math.h>
#include "charac.h"
//#define M_PI 3.142857
#define GRID_SIZE 20

int grid[100][100] = {0}; // Grid to track obstacles


void markObstacle(int x, int y, int width, int height) {
    int startX = (x + 1000) / GRID_SIZE;
    int startY = (y + 1000) / GRID_SIZE;
    int endX = (x + width + 1000) / GRID_SIZE;
    int endY = (y + height + 1000) / GRID_SIZE;

    for(int i = startX; i < endX; i++) {
        for(int j = startY; j < endY; j++) {
            grid[i][j] = 1; // Mark the grid as having an obstacle
        }
    }
}

bool canMove(int x, int y) {
    int gridX = (x + 1000) / GRID_SIZE;
    int gridY = (y + 1000) / GRID_SIZE;
    if(x >= 950 || y >= 950 || y <= -950 || x <= -950){
        return false;
    }

    return grid[gridX][gridY] == 0; // Return true if no obstacle
}

//refresh grids when scene is changed:

void refreshgrid(){
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = 0;
        }
    }
}









//----------------------------------------------------------------------------------------------------------------------------------------------------------//


void sea(GLint x, GLint y, GLint width, GLint height) {
    int numSteps = 10;
    for (int i = 0; i < numSteps; i++) {
        float fraction = (float)i / numSteps;
        glBegin(GL_POLYGON);
            glColor3f(0.0, 0.5 + 0.3 * fraction, 1.0 - 0.4 * fraction);
            glVertex2i(x, y - (fraction * height));
            glVertex2i(x + width, y - (fraction * height));
            glVertex2i(x + width, y - ((fraction + 1.0/numSteps) * height));
            glVertex2i(x, y - ((fraction + 1.0/numSteps) * height));
        glEnd();
    }

    // Step 2: Add waves to the surface using sine wave functions
    int waveAmplitude = 20; // Height of the waves
    int waveFrequency = 20; // Number of waves along the sea's width
    float waveSpeed = 0.1; // Control speed of wave movement

    glBegin(GL_POLYGON);
        for (int i = 0; i <= width; i++) {
            float wave = waveAmplitude * sin((i + glutGet(GLUT_ELAPSED_TIME) * waveSpeed) * waveFrequency * M_PI / width); // Create wave
            glColor3f(0, 0.62, 0.8); // Light blue for the waves
            glVertex2i(x + i, y + wave); // Plot the vertex along the wave
        }
        glVertex2i(x + width, y);
        glVertex2i(x + width, y - 10); // Slightly extend down
        glVertex2i(x, y - 10);
    glEnd();

    // Step 3: Mark the sea area as an obstacle in the grid
    markObstacle(x, y - height, width, height);
}

void road(int x, int y, int width, int height)
{
    glBegin(GL_POLYGON);
        glColor3f(0.83, 0.6, 0.37);
        glVertex2i(x,y);
        glVertex2i(x-width, y);
        glVertex2i(x-width, y-height);
        glVertex2i(x, y-height);
    glEnd();
}


#include <cstdlib> // For rand()

void grass(float x, float y, float height = 40) {
    // Base color for the grass
    float baseRed = 0.13, baseGreen = 0.43, baseBlue = 0.08;

    // Number of blades to draw for each grass cluster
    int numBlades = 8;

    // Angle spread between blades (randomized slightly for natural look)
    float angleSpread = 30.0f;

    // Draw multiple blades of grass
    for (int i = 0; i < numBlades; ++i) {
        // Randomize the angle and height of each blade
        float bladeAngle = (rand() % (int)(2 * angleSpread)) - angleSpread; // Random angle within [-angleSpread, angleSpread]
        float bladeHeight = height + rand() % 10 - 5; // Random height within ±5 of the given height

        // Convert the blade angle to radians for trigonometric functions
        float angleRad = bladeAngle * 3.14159 / 180.0;

        // Calculate the endpoint of the grass blade with slight curvature
        float curveFactor = 0.2; // Factor to apply slight curve to the blades
        float midX = x + bladeHeight * 0.5 * sin(angleRad + curveFactor); // Midpoint for curvature
        float midY = y + bladeHeight * 0.5 * cos(angleRad + curveFactor);
        float endX = x + bladeHeight * sin(angleRad); // Endpoint of the blade
        float endY = y + bladeHeight * cos(angleRad);

        // Use a gradient effect for each blade from darker at the bottom to lighter at the tip
        glBegin(GL_LINES);
            // Bottom of the blade (darker)
            glColor3f(baseRed, baseGreen, baseBlue);
            glVertex2f(x, y);

            // Middle point of the blade (slightly lighter)
            glColor3f(baseRed + 0.1, baseGreen + 0.1, baseBlue + 0.1);
            glVertex2f(midX, midY);

            // Top of the blade (lightest)
            glColor3f(baseRed + 0.2, baseGreen + 0.2, baseBlue + 0.2);
            glVertex2f(midX, midY);
            glVertex2f(endX, endY);
        glEnd();
    }
}

void grass2(float x, float y, float height = 40) {
    // Set color for grass (green)
    glColor3f(0.13, 0.43, 0.08);  // Green color for grass blades

    // Calculate the spread angle for the blades
    float angleSpread = 30.0f;  // Angle between blades in degrees
    float bladeLength = height; // Height of the blades

    // Calculate the angle for each blade
    float angles[4] = { -angleSpread, -angleSpread / 2, angleSpread / 2, angleSpread };
    glBegin(GL_LINES);
        glVertex2i(x,y);
        glVertex2i(x, y+bladeLength);
    glEnd();
    // Draw each grass blade
    for (int i = 0; i < 4; ++i) {
        // Calculate the end points using trigonometry for spreading outwards
        float angleRad = angles[i] * 3.14159 / 180.0; // Convert degrees to radians
        float endX = x + bladeLength * sin(angleRad);
        float endY = y + bladeLength * cos(angleRad);

        glBegin(GL_LINES);
        glVertex2f(x, y);        // Starting point (x, y)
        glVertex2f(endX, endY);  // End point of the blade
        glEnd();
    }
}



void tree1(GLint x, GLint y) {
    // Mark grid as obstacle for the tree
    markObstacle(x - 50, y - 170, 120, 230);

    // Draw the trunk - making it thicker and taller
    glBegin(GL_POLYGON);
        glColor3f(0.36, 0.20, 0.09);  // Dark brown for the trunk
        glVertex2i(x - 15, y - 120);  // Bottom left
        glVertex2i(x - 15, y - 50);   // Top left
        glVertex2i(x + 15, y - 50);   // Top right
        glVertex2i(x + 15, y - 120);  // Bottom right
    glEnd();

    grass2(x-10, y-140);
    grass2(x+10, y-140);

    // Add some smaller branches sticking out of the trunk
    glColor3f(0.36, 0.20, 0.09);
    glLineWidth(3);
    glBegin(GL_LINES);
        glVertex2i(x - 10, y - 60);  // Left branch
        glVertex2i(x - 35, y - 40);
        glVertex2i(x + 10, y - 60);  // Right branch
        glVertex2i(x + 35, y - 40);
    glEnd();


    // Draw the canopy (rounder, fuller leaves) with multiple layers
    float radiusX, radiusY, angle;
    glColor3f(0.16, 0.55, 0.13);  // Darker green for the first layer of leaves

    // First layer of leaves (bottom and widest)
    radiusX = 60;
    radiusY = 50;
    glBegin(GL_POLYGON);
    for (angle = 0; angle < 2 * 3.14159; angle += 0.01) {
        float a = radiusX * cos(angle);
        float b = radiusY * sin(angle);
        glVertex2i(x + a, y + b);
    }
    glEnd();

    // Second layer of leaves (middle layer, smaller)
    radiusX = 50;
    radiusY = 40;
    glColor3f(0.18, 0.58, 0.13);  // Slightly lighter green for the second layer
    glBegin(GL_POLYGON);
    for (angle = 0; angle < 2 * 3.14159; angle += 0.01) {
        float a = radiusX * cos(angle);
        float b = radiusY * sin(angle);
        glVertex2i(x + a, y + b + 40);  // Shifted up
    }
    glEnd();

    // Third (top) layer of leaves (smallest and darkest)
    radiusX = 40;
    radiusY = 30;
    glColor3f(0.14, 0.50, 0.12);  // Darker green for the top layer
    glBegin(GL_POLYGON);
    for (angle = 0; angle < 2 * 3.14159; angle += 0.01) {
        float a = radiusX * cos(angle);
        float b = radiusY * sin(angle);
        glVertex2i(x + a, y + b + 80);  // Shifted further up
    }
    glEnd();

    // Optional: Add some shading on the trunk for more depth
    glColor3f(0.28, 0.16, 0.07);  // Darker brown for shading on one side
    glBegin(GL_POLYGON);
        glVertex2i(x - 5, y - 120);
        glVertex2i(x - 5, y - 50);
        glVertex2i(x + 5, y - 50);
        glVertex2i(x + 5, y - 120);
    glEnd();
}


void book(float x, float y, float width, float height) {
    float halfWidth = width / 2;
    float halfHeight = height / 2;

    glColor3f(0.9, 0.9, 0.8);

    //left page (rectangle)
    glBegin(GL_QUADS);
    glVertex2f(x - halfWidth, y - halfHeight);  // Bottom left
    glVertex2f(x, y - halfHeight);              // Bottom center
    glVertex2f(x, y + halfHeight);              // Top center
    glVertex2f(x - halfWidth, y + halfHeight);  // Top left
    glEnd();

    // right page (rectangle)
    glBegin(GL_QUADS);
    glVertex2f(x, y - halfHeight);              // Bottom center
    glVertex2f(x + halfWidth, y - halfHeight);  // Bottom right
    glVertex2f(x + halfWidth, y + halfHeight);  // Top right
    glVertex2f(x, y + halfHeight);              // Top center
    glEnd();

    // color for book binding (spine)
    glColor3f(0.5, 0.2, 0.0);  // Brown color for the spine

    // spine of the book (middle line)
    glBegin(GL_LINES);
    glVertex2f(x, y - halfHeight);  // Bottom center
    glVertex2f(x, y + halfHeight);  // Top center
    glEnd();

    // horizontal lines on both pages to represent text
    glColor3f(0.8, 0.8, 0.8);  // Light grey for text lines
    float lineSpacing = halfHeight / 6;  // Adjust the spacing of text lines

    // Left page text lines
    for (float i = -halfHeight + lineSpacing; i < halfHeight; i += lineSpacing) {
        glBegin(GL_LINES);
        glVertex2f(x - halfWidth + 0.05f * width, y + i);  // Left margin
        glVertex2f(x - 0.05f * width, y + i);              // Right margin
        glEnd();
    }

    // Right page text lines
    for (float i = -halfHeight + lineSpacing; i < halfHeight; i += lineSpacing) {
        glBegin(GL_LINES);
        glVertex2f(x + 0.05f * width, y + i);              // Left margin
        glVertex2f(x + halfWidth - 0.05f * width, y + i);  // Right margin
        glEnd();
    }
}


void house1(GLint x, GLint y) {
    // Mark grid as obstacle for house
    markObstacle(x - 110, y - 110, 220, 210);

    // Roof
    glBegin(GL_POLYGON);
        glColor3f(0.71, 0.19, 0.05);  // Red roof
        glVertex2i(x - 110, y);       // Left bottom
        glVertex2i(x + 110, y);       // Right bottom
        glVertex2i(x + 100, y + 100); // Right top
        glVertex2i(x - 100, y + 100); // Left top
    glEnd();

    // Roof shadow to add depth
    glBegin(GL_POLYGON);
        glColor3f(0.61, 0.16, 0.05);  // Slightly darker for shadow
        glVertex2i(x - 100, y + 100);  // Left top
        glVertex2i(x + 100, y + 100);  // Right top
        glVertex2i(x + 90, y + 90);    // Slight shadow slope
        glVertex2i(x - 90, y + 90);    // Slight shadow slope
    glEnd();

    // Body of the house
    glBegin(GL_POLYGON);
        glColor3f(0.78, 0.78, 0.78);  // Light grey color
        glVertex2i(x - 100, y);       // Bottom left
        glVertex2i(x + 100, y);       // Bottom right
        glVertex2i(x + 100, y - 100); // Top right
        glVertex2i(x - 100, y - 100); // Top left
    glEnd();

    // Brick-like texture for the body (optional)
    glColor3f(0.7, 0.7, 0.7);  // Slightly darker grey for brick lines
    glLineWidth(1.0);
    for (int i = -90; i < 0; i += 20) {
        glBegin(GL_LINES);  // Horizontal lines
            glVertex2i(x - 100, y + i);
            glVertex2i(x + 100, y + i);
        glEnd();
    }
    for (int i = -90; i <= 90; i += 40) {
        glBegin(GL_LINES);  // Vertical lines
            glVertex2i(x + i, y);
            glVertex2i(x + i, y - 100);
        glEnd();
    }

    // Door
    glBegin(GL_POLYGON);
        glColor3f(0.85, 0.2, 0.02);  // Dark red door
        glVertex2i(x - 20, y - 50);  // Top left of door
        glVertex2i(x + 20, y - 50);  // Top right of door
        glVertex2i(x + 20, y - 100); // Bottom right of door
        glVertex2i(x - 20, y - 100); // Bottom left of door
    glEnd();

    // Doorknob
    glColor3f(0.0, 0.0, 0.0);  // Black color for doorknob
    glPointSize(5.0);  // Make the knob larger
    glBegin(GL_POINTS);
        glVertex2i(x + 15, y - 75);  // Position the doorknob
    glEnd();

    // Windows on the left and right of the door
    glColor3f(0.0, 0.5, 1.0);  // Blue color for windows (glass)

    // Left window
    glBegin(GL_POLYGON);
        glVertex2i(x - 70, y - 40);
        glVertex2i(x - 40, y - 40);
        glVertex2i(x - 40, y - 70);
        glVertex2i(x - 70, y - 70);
    glEnd();

    // Right window
    glBegin(GL_POLYGON);
        glVertex2i(x + 40, y - 40);
        glVertex2i(x + 70, y - 40);
        glVertex2i(x + 70, y - 70);
        glVertex2i(x + 40, y - 70);
    glEnd();

    // Window crossbars
    glColor3f(0.78, 0.78, 0.78);  // Same as house body
    glLineWidth(1.0);

    // Left window crossbars
    glBegin(GL_LINES);
        glVertex2i(x - 55, y - 40);  // Horizontal crossbar
        glVertex2i(x - 55, y - 70);
        glVertex2i(x - 70, y - 55);  // Vertical crossbar
        glVertex2i(x - 40, y - 55);
    glEnd();

    // Right window crossbars
    glBegin(GL_LINES);
        glVertex2i(x + 55, y - 40);  // Horizontal crossbar
        glVertex2i(x + 55, y - 70);
        glVertex2i(x + 40, y - 55);  // Vertical crossbar
        glVertex2i(x + 70, y - 55);
    glEnd();
}


void house2(GLint x, GLint y) {
    // Mark grid as obstacle for the house
    markObstacle(x - 120, y - 150, 240, 260);  // Adjusted to fit the new design

    // Roof (Triangular Roof)
    glBegin(GL_TRIANGLES);
        glColor3f(0.6f, 0.1f, 0.2f); // Dark red for roof
        glVertex2i(x - 120, y);      // Left corner of the roof
        glVertex2i(x + 120, y);      // Right corner of the roof
        glVertex2i(x, y + 120);      // Peak of the roof (higher)
    glEnd();

    // Body (Taller and Wider)
    glBegin(GL_POLYGON);
        glColor3f(0.9f, 0.9f, 0.7f); // Light cream color for the house body
        glVertex2i(x - 100, y);      // Bottom-left corner
        glVertex2i(x + 100, y);      // Bottom-right corner
        glVertex2i(x + 100, y - 150); // Lower-right corner
        glVertex2i(x - 100, y - 150); // Lower-left corner
    glEnd();

    // Door (Larger, centered)
    glBegin(GL_POLYGON);
        glColor3f(0.3f, 0.2f, 0.1f); // Dark brown for the door
        glVertex2i(x - 30, y - 80);  // Top-left corner of the door
        glVertex2i(x + 30, y - 80);  // Top-right corner
        glVertex2i(x + 30, y - 150); // Bottom-right corner
        glVertex2i(x - 30, y - 150); // Bottom-left corner
    glEnd();

    // Add a doorknob
    glPointSize(5.0);  // Increase point size for knob
    glBegin(GL_POINTS);
        glColor3f(1.0f, 0.8f, 0.2f); // Gold color for the doorknob
        glVertex2i(x + 20, y - 115); // Doorknob position
    glEnd();

    // Windows (Two windows on the front)
    // Left window
    glBegin(GL_POLYGON);
        glColor3f(0.5f, 0.8f, 1.0f);  // Light blue for windows
        glVertex2i(x - 80, y - 40);   // Top-left corner
        glVertex2i(x - 40, y - 40);   // Top-right corner
        glVertex2i(x - 40, y - 80);   // Bottom-right corner
        glVertex2i(x - 80, y - 80);   // Bottom-left corner
    glEnd();

    // Right window
    glBegin(GL_POLYGON);
        glColor3f(0.5f, 0.8f, 1.0f);  // Light blue for windows
        glVertex2i(x + 40, y - 40);   // Top-left corner
        glVertex2i(x + 80, y - 40);   // Top-right corner
        glVertex2i(x + 80, y - 80);   // Bottom-right corner
        glVertex2i(x + 40, y - 80);   // Bottom-left corner
    glEnd();
}



void library(GLint x, GLint y)
{
    markObstacle(x - 100, y - 125, 220, 205);

    // Roof Top
    glBegin(GL_POLYGON);
        glColor3f(0.55, 0.05, 0.06); // Darker red for top of the roof
        glVertex2i(x - 80, y + 100);
        glColor3f(0.75, 0.2, 0.2); // Lighter red for more depth
        glVertex2i(x - 100, y + 50);
        glVertex2i(x + 100, y + 50);
        glColor3f(0.55, 0.05, 0.06);
        glVertex2i(x + 80, y + 100);
    glEnd();

    // 2nd Floor
    glBegin(GL_POLYGON);
        glColor3f(1, 0.7, 0.5); // Light peach with shadow gradient
        glVertex2i(x - 90, y + 50);
        glColor3f(1, 0.6, 0.4);
        glVertex2i(x - 90, y);
        glVertex2i(x + 90, y);
        glColor3f(1, 0.7, 0.5);
        glVertex2i(x + 90, y + 50);
    glEnd();

    // Roof Below
    glBegin(GL_POLYGON);
        glColor3f(0.45, 0.05, 0.06); // Darker red for shadow under roof
        glVertex2i(x - 100, y);
        glVertex2i(x - 120, y - 50);
        glVertex2i(x + 120, y - 50);
        glVertex2i(x + 100, y);
    glEnd();

    // 1st Floor
    glBegin(GL_POLYGON);
        glColor3f(1, 0.66, 0.43); // Peach color for the first floor
        glVertex2i(x - 100, y - 50);
        glVertex2i(x - 100, y - 120);
        glVertex2i(x + 100, y - 120);
        glVertex2i(x + 100, y - 50);
    glEnd();

    // Door
    glBegin(GL_POLYGON);
        glColor3f(0.45, 0.25, 0.2); // Wooden texture color for the door
        glVertex2i(x - 20, y - 120);
        glVertex2i(x + 20, y - 120);
        glVertex2i(x + 20, y - 70);
        glVertex2i(x - 20, y - 70);
    glEnd();

    // Window Left
    glBegin(GL_POLYGON);
        glColor3f(0.49, 0.2, 0.11); // Dark brown for windows
        glVertex2i(x - 70, y - 70);
        glVertex2i(x - 70, y - 90);
        glVertex2i(x - 50, y - 90);
        glVertex2i(x - 50, y - 70);
    glEnd();

    // Window Right
    glBegin(GL_POLYGON);
        glColor3f(0.49, 0.2, 0.11); // Dark brown for windows
        glVertex2i(x + 70, y - 70);
        glVertex2i(x + 70, y - 90);
        glVertex2i(x + 50, y - 90);
        glVertex2i(x + 50, y - 70);
    glEnd();

    // Triangle Roof Top
    glBegin(GL_POLYGON);
        glColor3f(0.65, 0.16, 0.09); // Roof color with depth effect
        glVertex2i(x, y + 150);
        glVertex2i(x - 50, y + 50);
        glVertex2i(x - 50, y + 20);
        glVertex2i(x + 50, y + 20);
        glVertex2i(x + 50, y + 50);
    glEnd();

    book(x, y + 80, 60, 60); // Keeping book the same

    // Horizontal Bar Decoration Below Roof
    glBegin(GL_POLYGON);
        glColor3f(0.88, 0.36, 0.13); // Dark red bar below the roof
        glVertex2i(x - 52, y - 20);
        glVertex2i(x - 52, y - 24);
        glVertex2i(x + 52, y - 24);
        glVertex2i(x + 52, y - 20);
    glEnd();

    // Banner with Shading
    glBegin(GL_POLYGON);
        glColor3f(0.94, 0.78, 0.6); // Banner color
        glVertex2i(x - 55, y + 20);
        glColor3f(0.85, 0.68, 0.55); // Slightly darker at the bottom for shading effect
        glVertex2i(x - 55, y - 20);
        glVertex2i(x + 55, y - 20);
        glColor3f(0.94, 0.78, 0.6); // Lighter at the top
        glVertex2i(x + 55, y + 20);
    glEnd();

    // Banner Text (Library)
    glColor3f(0.13, 0.01, 0); // Text color
    print("Library", x - 40, y - 4, 10); // Text centered in the banner
}












//----------------------------------------------------------------------------------------------------------------------------------------------------------//






// LIBRARY:


void table(GLint x, GLint y, GLint height, GLint width)
{
    //legs
    glColor3f(0.19, 0.08, 0);
    glBegin(GL_LINES);
        glVertex2i(x-width+10, y-height);
        glVertex2i(x-width, y-height-30);
        glVertex2i(x-10, y-height);
        glVertex2i(x-20, y-height-30);
        glVertex2i(x-width+10, y);
        glVertex2i(x-width-10, y-30);
    glEnd();
    for(int i=y-20; i>=y-height+20; i-=40){
        glColor3f(0.26, 0.2, 0.16);
        glBegin(GL_POLYGON);
            glVertex2i(x+45, i-10);
            glVertex2i(x+45, i-30);
            glVertex2i(x+25, i-30);
            glVertex2i(x+25, i-10);
        glEnd();

        glColor3f(0.87, 0.68, 0.53);
        glBegin(GL_POLYGON);
            glVertex2i(x+40, i);
            glVertex2i(x+40, i-20);
            glVertex2i(x+20, i-20);
            glVertex2i(x+20, i);
        glEnd();




        glColor3f(0.26, 0.2, 0.16);
        glBegin(GL_POLYGON);
            glVertex2i(x-115, i-10);
            glVertex2i(x-115, i-30);
            glVertex2i(x-95, i-30);
            glVertex2i(x-95, i-10);
        glEnd();

        glColor3f(0.87, 0.68, 0.53);
        glBegin(GL_POLYGON);
            glVertex2i(x-120, i);
            glVertex2i(x-120, i-20);
            glVertex2i(x-100, i-20);
            glVertex2i(x-100, i);
        glEnd();
    }

    glColor3f(0.83, 0.56, 0.34);
    glBegin(GL_POLYGON);
        glVertex2i(x,y);
        glVertex2i(x,y-height);
        glVertex2i(x-width, y-height);
        glVertex2i(x-width,y);
    glEnd();

    markObstacle(x-width-10, y-height+20, width+40, height+30);
}

void selfup(int x, int y, int width)
{
    markObstacle(x, y-80, width, 60);
    glColor3f(0.14, 0.06, 0);
    glBegin(GL_POLYGON);
        glVertex2i(x, y);
        glVertex2i(x, y-40);
        glVertex2i(x+width, y-40);
        glVertex2i(x+width, y);
    glEnd();

    glColor3f(0.87, 0.68, 0.52);
    glBegin(GL_POLYGON);
        glVertex2i(x, y-40);
        glVertex2i(x, y-100);
        glVertex2i(x+width, y-100);
        glVertex2i(x+width, y-40);
    glEnd();

    //Books:
    glColor3f(0.14, 0.06, 0);
    for(int i=0; i<= width; i+=50){
        glBegin(GL_LINES);
            glVertex2i(x+i,y-40);
            glVertex2i(x-40+i,y-100);
        glEnd();
    }
    glBegin(GL_LINES);
        glVertex2i(x, y-100);
        glVertex2i(x+width, y-100);
        glVertex2i(x, y-85);
        glVertex2i(x+width, y-85);
        glVertex2i(x, y-70);
        glVertex2i(x+width, y-70);
        glVertex2i(x, y-55);
        glVertex2i(x+width, y-55);
        glVertex2i(x, y-40);
        glVertex2i(x+width, y-40);
    glEnd();
}

void self1(int x, int y, int height = 0) {
    markObstacle(-720+x, 2*660-120+y, 110, 1510+height);
    markObstacle(-1000, -1000, 140, 2000);
    markObstacle(860, -1000, 100, 2000);
    glColor3f(0.14, 0.06, 0);
    glBegin(GL_POLYGON);  //shelf - side-down
        glVertex2i(-700 + x, -700 - height);
        glVertex2i(-660 + x, -700 - height);
        glVertex2i(-620 + x, -660 - height);
        glVertex2i(-660 + x, -660 - height);
    glEnd();
    glBegin(GL_POLYGON);  //shelf - up
        glVertex2i(-660 + x, 660 + y);
        glVertex2i(-620 + x, 660 + y);
        glVertex2i(-620 + x, -660 - height);
        glVertex2i(-660 + x, -660 - height);
    glEnd();
    glBegin(GL_LINES);  //shelf - side - up
        glVertex2i(-700 + x, 600 + y);
        glVertex2i(-660 + x, 660 + y);
    glEnd();

    glColor3f(0.99, 0.78, 0.61);
    glBegin(GL_POLYGON); //shelf - body - main
        glVertex2i(-700 + x, 600 + y);
        glVertex2i(-700 + x, -700 - height);
        glVertex2i(-660 + x, -660 - height);
        glVertex2i(-660 + x, 660 + y);
    glEnd();



    //Books:
    glColor3f(0.14, 0.06, 0);
    for(int i=-0; i>= -1360-height; i-=50){
        glBegin(GL_LINES);
            glVertex2i(-700+x, 600+y+i);
            glVertex2i(-660+x, 660+y+i);
        glEnd();
    }
    glBegin(GL_LINES);
        glVertex2i(-700 + x, 600 + y);
        glVertex2i(-700 + x, -700 - height);
        glVertex2i(-690 + x, 620 + y);
        glVertex2i(-690 + x, -700 - height);
        glVertex2i(-680 + x, 630 + y);
        glVertex2i(-680 + x, -700 - height);
        glVertex2i(-670 + x, 640 + y);
        glVertex2i(-670 + x, -700 - height);
    glEnd();
}

void librarian(int x, int y) {
    // Body
    glColor3f(1, 0.58, 0.23);  // Shirt color
    glBegin(GL_POLYGON);
        glVertex2i(x, y);
        glVertex2i(x + 40, y);
        glVertex2i(x + 40, y - 60);
        glVertex2i(x, y - 60);
    glEnd();

    // Head
    glColor3f(0, 0 ,0);  // Skin color
    glBegin(GL_POLYGON);
        glVertex2i(x + 10, y + 20);
        glVertex2i(x + 30, y + 20);
        glVertex2i(x + 30, y);
        glVertex2i(x + 10, y);
    glEnd();

    // Left arm
    glColor3f(0.8, 0.5, 0.3);  // Same as shirt color
    glBegin(GL_POLYGON);
        glVertex2i(x - 10, y - 10);
        glVertex2i(x, y - 10);
        glVertex2i(x, y - 30);
        glVertex2i(x - 10, y - 30);
    glEnd();

    // Right arm
    glBegin(GL_POLYGON);
        glVertex2i(x + 40, y - 10);
        glVertex2i(x + 50, y - 10);
        glVertex2i(x + 50, y - 30);
        glVertex2i(x + 40, y - 30);
    glEnd();

    // Legs (seated)
    glColor3f(0.3, 0.2, 0.2);  // Pants color
    glBegin(GL_POLYGON);
        glVertex2i(x, y - 60);
        glVertex2i(x + 20, y - 60);
        glVertex2i(x + 20, y - 80);
        glVertex2i(x, y - 80);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(x + 20, y - 60);
        glVertex2i(x + 40, y - 60);
        glVertex2i(x + 40, y - 80);
        glVertex2i(x + 20, y - 80);
    glEnd();

    //chair
    glBegin(GL_POLYGON);
    glColor3f(0.26, 0.12, 0);
        glVertex2i(x, y-80);
        glVertex2i(x + 40, y-80);
        glVertex2i(x + 40, y-90);
        glVertex2i(x, y-90);
    glEnd();
}

// Draw the librarian's desk
void librarianDesk(int x, int y) {
    markObstacle(x+10, y-300, 320, 300);
    // Desk body
    glColor3f(0.83, 0.56, 0.34);
    glBegin(GL_POLYGON);
        glVertex2i(x, y);
        glVertex2i(x + 300, y);
        glVertex2i(x + 300, y - 150);
        glVertex2i(x, y - 150);
    glEnd();

    // Desk legs
    glColor3f(0.3, 0.2, 0.1);
    glBegin(GL_LINES);
        glVertex2i(x, y - 150); glVertex2i(x, y - 200);
        glVertex2i(x + 300, y - 150); glVertex2i(x + 300, y - 200);
    glEnd();

    // Computer Monitor
    glColor3f(0.1, 0.1, 0.1);
    glBegin(GL_POLYGON);
        glVertex2i(x + 100, y - 50);
        glVertex2i(x + 200, y - 50);
        glVertex2i(x + 200, y - 100);
        glVertex2i(x + 100, y - 100);
    glEnd();

    // Monitor Stand
    glBegin(GL_LINES);
        glVertex2i(x + 150, y - 100);
        glVertex2i(x + 150, y - 120);
        glVertex2i(x + 100, y - 120);
        glVertex2i(x + 200, y - 120);
    glEnd();

    book(x + 250, y-80, 50, 40);

    //Librarian
    librarian(x+130, y - 140);
}














//----------------------------------------------------------------------------------------------------------------------------------------------------------//


// houses - inner

void boundary() {
    markObstacle(-1000, 920, 2000, 100);
    glColor3f(0.3, 0.19, 0.11);
    glBegin(GL_POLYGON);
        glVertex2i(-1000, 1000);
        glVertex2i(-940, 940);
        glVertex2i(940, 940);
        glVertex2i(1000, 1000);
    glEnd();

    markObstacle(-1000, -1000, 100, 2000);
    glBegin(GL_POLYGON);
        glVertex2i(-1000, 1000);
        glVertex2i(-940, 940);
        glVertex2i(-940, -940);
        glVertex2i(-1000, -1000);
    glEnd();

    markObstacle(-1000, -1000, 2000, 100);
    glBegin(GL_POLYGON);
        glVertex2i(-1000, -1000);
        glVertex2i(-940, -940);
        glVertex2i(940, -940);
        glVertex2i(1000, -1000);
    glEnd();

    markObstacle(920, -1000, 140, 2000);
    glBegin(GL_POLYGON);
        glVertex2i(1000, -1000);
        glVertex2i(940, -940);
        glVertex2i(940, 940);
        glVertex2i(1000, 1000);
    glEnd();
}

void walls()
{
    //up-wall:
    glColor3f(0.87, 0.68, 0.52);
    glBegin(GL_POLYGON);
        glVertex2i(-1000, 940);
        glVertex2i(-1000, 880);
        glVertex2i(1000, 880);
        glVertex2i(1000, 940);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2i(900, 940);
        glVertex2i(900, -1000);
        glVertex2i(1000, -1000);
        glVertex2i(1000, 940);
    glEnd();
}

void exit(int x, int y)
{
    //doormat:
    glColor3f(0.81, 0.44, 0.34);
    glBegin(GL_POLYGON);
        glVertex2i(x-30,y+60);
        glVertex2i(x-30, y+20);
        glVertex2i(x+30, y+20);
        glVertex2i(x+30, y+60);
    glEnd();

    glColor3f(0, 0, 0);
    glBegin(GL_POLYGON);
        glVertex2i(x-40,y);
        glVertex2i(x-40, y-60);
        glVertex2i(x+40, y-60);
        glVertex2i(x+40, y);
    glEnd();
}





























// ------------------------------------------------------------------------------------------------------------------------------------------------------------
//Sandstrom:


void hill(GLint x, GLint y, int width, int height){
    // Top of the hill (lighter sandy color for sunlit areas)
    glColor3f(0.87, 0.72, 0.53);  // Light sandy color
    glBegin(GL_TRIANGLES);
        glVertex2i(x, y);
        glColor3f(1, 0.68, 0.36);
        glVertex2i(x + width, y - height);
        glColor3f(0.66, 0.39, 0.12);
        glVertex2i(x - width, y - height);
    glEnd();
}


// Function to draw a cactus
void drawCactus(GLint x, GLint y) {
    // Mark grid as obstacle for the cactus
    markObstacle(x - 40, y - 100, 80, 220);

    // Cactus body (central column)
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.5f, 0.0f); // Base green color for cactus body
    float a, b, i;
    for (i = 0; i < (2 * M_PI); i += 0.001) {
        a = 30 * cos(i);  // Cactus body width
        b = 90 * sin(i);  // Cactus body height
        glVertex2i(x + a, y + b);
    }
    glEnd();

    // Adding shading to cactus body for realism
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.4f, 0.0f); // Darker green for shading on the right
    for (i = M_PI / 2; i < (3 * M_PI / 2); i += 0.001) {
        a = 30 * cos(i);
        b = 90 * sin(i);
        glVertex2i(x + a, y + b);
    }
    glEnd();

    // Left arm (rounded, with slight upward angle)
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.6f, 0.0f); // Same green color for arms
    for (i = 0; i < (2 * M_PI); i += 0.001) {
        a = 15 * cos(i);   // Arm width
        b = 40 * sin(i);   // Arm height
        glVertex2i(x - 40 + a, y + 50 + b);  // Position for left arm
    }
    glEnd();

    // Right arm (rounded, slightly lower than left arm)
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.6f, 0.0f); // Green color for right arm
    for (i = 0; i < (2 * M_PI); i += 0.001) {
        a = 15 * cos(i);   // Arm width
        b = 40 * sin(i);   // Arm height
        glVertex2i(x + 40 + a, y + 30 + b);  // Position for right arm
    }
    glEnd();

    // Adding simple thorns (lines) on the cactus for a more detailed look
    glColor3f(0.0f, 0.3f, 0.0f); // Darker green thorns
    glBegin(GL_LINES);
        // Central column thorns
        glVertex2i(x, y + 60); glVertex2i(x, y + 70);
        glVertex2i(x, y + 30); glVertex2i(x, y + 40);
        glVertex2i(x, y); glVertex2i(x, y + 10);
        glVertex2i(x, y - 30); glVertex2i(x, y - 20);
        glVertex2i(x, y - 60); glVertex2i(x, y - 50);

        // Left arm thorns
        glVertex2i(x - 40, y + 60); glVertex2i(x - 40, y + 70);
        glVertex2i(x - 40, y + 30); glVertex2i(x - 40, y + 40);

        // Right arm thorns
        glVertex2i(x + 40, y + 40); glVertex2i(x + 40, y + 50);
        glVertex2i(x + 40, y + 10); glVertex2i(x + 40, y + 20);
    glEnd();

    // Optional: Adding a small base of desert sand around the cactus for better integration into the desert scene
    glBegin(GL_POLYGON);
    glColor3f(0.95f, 0.75f, 0.50f); // Sandy brown color for desert ground
    glVertex2i(x - 50, y - 90);  // Left
    glVertex2i(x + 50, y - 90);  // Right
    glVertex2i(x + 60, y - 110); // Bottom-right
    glVertex2i(x - 60, y - 110); // Bottom-left
    glEnd();
}



void hospital(GLint x, GLint y) {
    // Mark grid as obstacle for the hospital
    markObstacle(x - 120, y - 150, 240, 300);  // Adjust obstacle for the hospital size

    // Roof top
    glBegin(GL_POLYGON);
        glColor3f(0.4, 0.4, 0.4); // Gray color for the roof
        glVertex2i(x - 100, y + 120); // Left roof point
        glVertex2i(x + 100, y + 120); // Right roof point
        glVertex2i(x + 120, y + 80);  // Right roof lower point
        glVertex2i(x - 120, y + 80);  // Left roof lower point
    glEnd();

    // 2nd Floor
    glBegin(GL_POLYGON);
        glColor3f(0.85, 0.85, 0.85); // Light gray color for the second floor
        glVertex2i(x - 100, y + 80); // Bottom left
        glVertex2i(x - 100, y + 30); // Bottom left lower
        glVertex2i(x + 100, y + 30); // Bottom right lower
        glVertex2i(x + 100, y + 80); // Bottom right
    glEnd();

    // 1st Floor
    glBegin(GL_POLYGON);
        glColor3f(0.9, 0.9, 0.9); // Lighter gray for the first floor
        glVertex2i(x - 120, y + 30); // Bottom left
        glVertex2i(x - 120, y - 120); // Top left
        glVertex2i(x + 120, y - 120); // Top right
        glVertex2i(x + 120, y + 30); // Bottom right
    glEnd();

    // Hospital Cross Symbol (on top of the building)
    glBegin(GL_POLYGON); // Vertical part of the cross
        glColor3f(1.0, 0.0, 0.0); // Red for the cross
        glVertex2i(x - 15, y + 80); // Top left
        glVertex2i(x + 15, y + 80); // Top right
        glVertex2i(x + 15, y + 140); // Bottom right
        glVertex2i(x - 15, y + 140); // Bottom left
    glEnd();

    glBegin(GL_POLYGON); // Horizontal part of the cross
        glColor3f(1.0, 0.0, 0.0); // Red for the cross
        glVertex2i(x - 35, y + 120); // Left side
        glVertex2i(x + 35, y + 120); // Right side
        glVertex2i(x + 35, y + 100); // Bottom right
        glVertex2i(x - 35, y + 100); // Bottom left
    glEnd();

    // Door
    glBegin(GL_POLYGON);
        glColor3f(0.3, 0.2, 0.1); // Dark brown door
        glVertex2i(x - 30, y - 120); // Left side of door
        glVertex2i(x + 30, y - 120); // Right side of door
        glVertex2i(x + 30, y - 70);  // Top-right
        glVertex2i(x - 30, y - 70);  // Top-left
    glEnd();

    // Left Window on 2nd floor
    glBegin(GL_POLYGON);
        glColor3f(0.6, 0.8, 1.0); // Light blue for windows
        glVertex2i(x - 70, y + 60); // Top-left of the window
        glVertex2i(x - 40, y + 60); // Top-right
        glVertex2i(x - 40, y + 40); // Bottom-right
        glVertex2i(x - 70, y + 40); // Bottom-left
    glEnd();

    // Right Window on 2nd floor
    glBegin(GL_POLYGON);
        glColor3f(0.6, 0.8, 1.0); // Light blue for windows
        glVertex2i(x + 70, y + 60); // Top-right of the window
        glVertex2i(x + 40, y + 60); // Top-left
        glVertex2i(x + 40, y + 40); // Bottom-left
        glVertex2i(x + 70, y + 40); // Bottom-right
    glEnd();

    // Left Window on 1st floor
    glBegin(GL_POLYGON);
        glColor3f(0.6, 0.8, 1.0); // Light blue for windows
        glVertex2i(x - 90, y - 50); // Top-left of the window
        glVertex2i(x - 60, y - 50); // Top-right
        glVertex2i(x - 60, y - 90); // Bottom-right
        glVertex2i(x - 90, y - 90); // Bottom-left
    glEnd();

    // Right Window on 1st floor
    glBegin(GL_POLYGON);
        glColor3f(0.6, 0.8, 1.0); // Light blue for windows
        glVertex2i(x + 90, y - 50); // Top-right of the window
        glVertex2i(x + 60, y - 50); // Top-left
        glVertex2i(x + 60, y - 90); // Bottom-left
        glVertex2i(x + 90, y - 90); // Bottom-right
    glEnd();

    // Banner
    glBegin(GL_POLYGON);
        glColor3f(0.8, 0.8, 0.8); // Light gray for banner
        glVertex2i(x - 55, y + 10);
        glVertex2i(x - 55, y - 10);
        glVertex2i(x + 55, y - 10);
        glVertex2i(x + 55, y + 10);
    glEnd();

    // Hospital Text
    glColor3f(0.0, 0.0, 0.0); // Black text
    print("Hospital", x - 40, y - 5, 10); // Text on the banner
}








// Lake parameters
const GLint LAKE_CENTER_X = 400; // X position of the lake
const GLint LAKE_CENTER_Y = -300; // Y position of the lake
const GLint LAKE_RADIUS_X = 100;  // Horizontal radius of the lake
const GLint LAKE_RADIUS_Y = 60;   // Vertical radius of the lake

// Function to draw a smoother random lake
void drawRandomLake(GLint x, GLint y, GLint radiusX, GLint radiusY) {
    int numSegments = 100; // Number of segments to approximate the shape
    float angle, dx, dy, randomFactorX, randomFactorY;

    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.5f, 0.8f); // Blue color for the lake

    // Generate points with random variations in the radii for a smoother, organic shape
    for (int i = 0; i <= numSegments; ++i) {
        angle = 2.0f * M_PI * i / numSegments; // Calculate the angle

        // Smooth out the random factor with smaller variation
        randomFactorX = 1.0f + ((rand() % 3) - 5) / 100.0f; // Random factor between 0.95 and 1.05
        randomFactorY = 1.0f + ((rand() % 3) - 5) / 100.0f; // Random factor between 0.95 and 1.05

        // Calculate the random radius for this point
        dx = radiusX * randomFactorX * cos(angle); // X coordinate with slight random variation
        dy = radiusY * randomFactorY * sin(angle); // Y coordinate with slight random variation

        glVertex2f(x + dx, y + dy);
        //grass2(x+dx, y+dy);
    }

    glEnd();
}


// Function to interpolate points for creating smooth curves (Bézier-like)
void interpolate(float t, float* p0, float* p1, float* p2, float* p3, float* result) {
    float u = 1 - t;
    result[0] = u * u * u * p0[0] + 3 * u * u * t * p1[0] + 3 * u * t * t * p2[0] + t * t * t * p3[0];
    result[1] = u * u * u * p0[1] + 3 * u * u * t * p1[1] + 3 * u * t * t * p2[1] + t * t * t * p3[1];
}

// Function to draw cave using curves
void drawCave(float x, float y, float width, float height) {
    // Define control points for the top curve (irregular cave roof)
    float topCurve[4][2] = {
        {x, y + height / 2},          // Starting point
        {x + width * 0.25f, y + height}, // Control point 1
        {x + width * 0.75f, y + height}, // Control point 2
        {x + width, y + height / 2}    // Ending point
    };

    // Define control points for the bottom curve (irregular cave floor)
    float bottomCurve[4][2] = {
        {x, y},                       // Starting point
        {x + width * 0.3f, y - height * 0.3f}, // Control point 1
        {x + width * 0.7f, y - height * 0.3f}, // Control point 2
        {x + width, y}                // Ending point
    };

    glColor3f(0.36f, 0.25f, 0.20f); // Brownish rock color
    glBegin(GL_POLYGON);

    // Draw the top curve
    for (float t = 0; t <= 1.0; t += 0.05) {
        float result[2];
        interpolate(t, topCurve[0], topCurve[1], topCurve[2], topCurve[3], result);
        glVertex2f(result[0], result[1]);
    }

    // Draw the bottom curve
    for (float t = 1.0; t >= 0; t -= 0.05) {
        float result[2];
        interpolate(t, bottomCurve[0], bottomCurve[1], bottomCurve[2], bottomCurve[3], result);
        glVertex2f(result[0], result[1]);
    }

    glEnd();
}


// Function to draw a road (as a rectangle)
void drawRoad(GLint x1, GLint y1, GLint x2, GLint y2) {
    glColor3f(0.3f, 0.3f, 0.3f); // Dark gray color for the road
    glBegin(GL_POLYGON);
        glVertex2i(x1 - 10, y1 - 10);  // Slight offset for road width
        glVertex2i(x1 + 10, y1 + 10);
        glVertex2i(x2 + 10, y2 + 10);
        glVertex2i(x2 - 10, y2 - 10);
    glEnd();
}

void stone(GLint x, GLint y, int width, int height) {
    markObstacle(x, y,width/2, height/2);
    y = y-height/2;
    // Base color for the stone with gradient for light and shadow
    glBegin(GL_POLYGON);

    // Light side of the stone (sunlit side)
    glColor3f(0.75f, 0.70f, 0.65f);  // Lighter grayish tone
    glVertex2i(x, y + height / 2);    // Top center

    // Gradually shift the color for the shadow
    glColor3f(0.65f, 0.60f, 0.55f);  // Mid tone
    glVertex2i(x + width / 4, y + height / 4);   // Mid right
    glVertex2i(x + width / 2, y - height / 4);   // Bottom right

    // Darker side of the stone (shadowed side)
    glColor3f(0.45f, 0.40f, 0.35f);  // Darker grayish tone
    glVertex2i(x, y - height / 2);   // Bottom center (darker part)

    // Left side with shadow
    glColor3f(0.55f, 0.50f, 0.45f);  // Dark mid-tone
    glVertex2i(x - width / 3, y - height / 4);   // Bottom left
    glVertex2i(x - width / 2, y);    // Mid left (shadow)

    // Blend the light and shadow with a mid-tone on the top-left
    glColor3f(0.65f, 0.60f, 0.55f);  // Mid-light tone
    glVertex2i(x - width / 4, y + height / 3);  // Top-left

    glEnd();

    // Add texture with random darker spots to simulate a rocky surface
    glColor3f(0.35f, 0.30f, 0.25f);  // Darker patches for rock texture

    // Random texture patches
    glBegin(GL_POLYGON);
        glVertex2i(x - width / 6, y + height / 6);   // Patch 1 top
        glVertex2i(x - width / 8, y - height / 8);   // Patch 1 bottom
        glVertex2i(x - width / 10, y);               // Patch 1 center
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(x + width / 5, y + height / 8);   // Patch 2 top
        glVertex2i(x + width / 8, y);                // Patch 2 mid
        glVertex2i(x + width / 10, y - height / 6);  // Patch 2 bottom
    glEnd();

    // More texture for realism
    glBegin(GL_POLYGON);
        glVertex2i(x + width / 6, y + height / 8);   // Patch 3 top
        glVertex2i(x + width / 5, y);                // Patch 3 mid
        glVertex2i(x + width / 8, y - height / 5);   // Patch 3 bottom
    glEnd();
}


#include <cstdlib> // for rand()

void drawSandPatch(int x1, int y1, int x2, int y2) {
    // Random variation in sand color for texture
    float r = 0.98f + (rand() % 10) / 500.0f;
    float g = 0.85f + (rand() % 10) / 500.0f;
    float b = 0.59f + (rand() % 10) / 500.0f;

    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y1);
        glVertex2i(x2, y2);
        glVertex2i(x1, y2);
    glEnd();
}

















// -----------------------------------------------------------------------------------------------------------------------------------------------------------

//Snow Land:

void house3(GLint x, GLint y) {
    // Mark grid as obstacle for the house
    markObstacle(x - 120, y - 150, 240, 260);  // Adjusted to fit the new design

    // Roof (Aflat Roof)
    glBegin(GL_POLYGON);
        glColor3f(0.2f, 0.4f, 0.1f); // Dark green for roof
        glVertex2i(x - 120, y + 50); // Left corner of the roof
        glVertex2i(x + 120, y + 50); // Right corner of the roof
        glVertex2i(x + 120, y);       // Right edge of the body
        glVertex2i(x - 120, y);       // Left edge of the body
    glEnd();

    // Body (Wider and with stripes)
    glBegin(GL_POLYGON);
        glColor3f(0.9f, 0.9f, 0.9f); // Light gray color for the house body
        glVertex2i(x - 100, y);      // Bottom-left corner
        glVertex2i(x + 100, y);      // Bottom-right corner
        glVertex2i(x + 100, y - 150); // Lower-right corner
        glVertex2i(x - 100, y - 150); // Lower-left corner
    glEnd();

    // Vertical stripes on the body
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glColor3f(0.5f, 0.5f, 0.5f); // Darker gray for stripes
        for (int i = -90; i <= 90; i += 20) { // Stripes spaced every 20 units
            glVertex2i(x + i, y);
            glVertex2i(x + i, y - 150);
        }
    glEnd();

    // Door (Centered, Taller)
    glBegin(GL_POLYGON);
        glColor3f(0.5f, 0.3f, 0.1f); // Brown for the door
        glVertex2i(x - 25, y - 60);  // Top-left corner of the door
        glVertex2i(x + 25, y - 60);  // Top-right corner
        glVertex2i(x + 25, y - 150); // Bottom-right corner
        glVertex2i(x - 25, y - 150); // Bottom-left corner
    glEnd();

    // Add a doorknob
    glPointSize(5.0);  // Increase point size for knob
    glBegin(GL_POINTS);
        glColor3f(1.0f, 0.8f, 0.2f); // Gold color for the doorknob
        glVertex2i(x + 10, y - 100); // Doorknob position
    glEnd();

    // Windows (One larger window on each side)
    // Left window
    glBegin(GL_POLYGON);
        glColor3f(0.4f, 0.6f, 0.8f); // Light blue for windows
        glVertex2i(x - 70, y - 40);  // Top-left corner
        glVertex2i(x - 20, y - 40);  // Top-right corner
        glVertex2i(x - 20, y - 80);  // Bottom-right corner
        glVertex2i(x - 70, y - 80);  // Bottom-left corner
    glEnd();

    // Right window
    glBegin(GL_POLYGON);
        glColor3f(0.4f, 0.6f, 0.8f); // Light blue for windows
        glVertex2i(x + 20, y - 40);  // Top-left corner
        glVertex2i(x + 70, y - 40);  // Top-right corner
        glVertex2i(x + 70, y - 80);  // Bottom-right corner
        glVertex2i(x + 20, y - 80);  // Bottom-left corner
    glEnd();
}


void mountain(GLint x, GLint y, int width, int height) {
    // Draw the main mountain body
    glColor3f(0.36, 0.69, 0.34); // Brown color for the mountain body
    glBegin(GL_TRIANGLES);
        glVertex2i(x, y); // Base point
        glVertex2i(x + width / 2, y - height); // Peak point
        glVertex2i(x - width / 2, y - height); // Other base point
    glEnd();

    // Draw ice formations
    glColor3f(0.73, 0.83, 0.94); // Light blue for ice
    glBegin(GL_TRIANGLES);
        // Right ice formation
        glVertex2i(x + width / 4, y - height + 10); // Right peak point
        glVertex2i(x + width / 2 - 20, y - height + 30); // Ice point
        glVertex2i(x + width / 2, y - height + 10); // Right base point
    glEnd();

    glBegin(GL_TRIANGLES);
        // Left ice formation
        glVertex2i(x - width / 4, y - height + 10); // Left peak point
        glVertex2i(x - width / 2 + 20, y - height + 30); // Ice point
        glVertex2i(x - width / 2, y - height + 10); // Left base point
    glEnd();

    // Draw snow cap on the mountain peak
    glColor3f(1.0, 1.0, 1.0); // White color for snow
    glBegin(GL_TRIANGLES);
        glVertex2i(x, y - height + 10); // Slightly below the peak
        glVertex2i(x + width / 4, y - height + 30); // Right point for snow cap
        glVertex2i(x - width / 4, y - height + 30); // Left point for snow cap
    glEnd();

    // Additional details for rocky areas
    glColor3f(0.8, 0.8, 0.8); // Light gray for rocky areas
    glBegin(GL_TRIANGLES);
        glVertex2i(x + width / 4, y - height + 10); // Right rocky point
        glVertex2i(x + width / 4, y - height + 20); // Snowy right point
        glVertex2i(x + width / 2, y - height + 10); // Lower right point
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2i(x - width / 4, y - height + 10); // Left rocky point
        glVertex2i(x - width / 4, y - height + 20); // Snowy left point
        glVertex2i(x - width / 2, y - height + 10); // Lower left point
    glEnd();

    // Jagged edges to simulate ruggedness
    glColor3f(0.64, 0.45, 0.06); // Brown color again for jagged edges
    glBegin(GL_TRIANGLES);
        glVertex2i(x + 30, y - height + 15); // Jagged point
        glVertex2i(x + 20, y - height + 25); // Upper jagged point
        glVertex2i(x + 50, y - height + 15); // Lower jagged point
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2i(x - 30, y - height + 15); // Jagged point
        glVertex2i(x - 20, y - height + 25); // Upper jagged point
        glVertex2i(x - 50, y - height + 15); // Lower jagged point
    glEnd();
}










// Function to mark obstacles in the grid (to be defined as per your grid management)
//void markObstacle(int x, int y, int width, int height);

void drawNorwaySpruce(GLint x, GLint y) {
    // Mark grid as obstacle for the tree
    markObstacle(x - 40, y - 220, 80, 220);  // Adjust height to fit tree size

    // Draw the trunk
    glBegin(GL_POLYGON);
        glColor3f(0.54f, 0.27f, 0.07f); // Dark brown for the trunk
        glVertex2i(x - 10, y - 200); // Bottom left of the trunk
        glVertex2i(x - 10, y - 150); // Top left of the trunk
        glVertex2i(x + 10, y - 150); // Top right of the trunk
        glVertex2i(x + 10, y - 200); // Bottom right of the trunk
    glEnd();

    // Draw the foliage (conical shape)
    int numLayers = 5; // Number of layers for foliage
    for (int layer = 0; layer < numLayers; ++layer) {
        glBegin(GL_TRIANGLES);
        glColor3f(0.0f, 0.5f, 0.5f); // Teal green for foliage, icy theme
        int layerHeight = 40; // Height for each layer
        int baseWidth = 80 - (layer * 10); // Decrease base width for each layer

        // Define the three vertices of the triangle
        glVertex2i(x, y + layer * layerHeight); // Peak of the triangle
        glVertex2i(x - baseWidth / 2, y - (layer + 1) * layerHeight); // Left base point
        glVertex2i(x + baseWidth / 2, y - (layer + 1) * layerHeight); // Right base point
        glEnd();
    }

    // Add snow effect on the foliage
    glBegin(GL_POLYGON);
        glColor3f(1.0f, 1.0f, 1.0f); // White for snow
        glVertex2i(x - 50, y + 30); // Left snow point
        glVertex2i(x + 50, y + 30); // Right snow point
        glVertex2i(x + 30, y + 20); // Right snow higher point
        glVertex2i(x - 30, y + 20); // Left snow higher point
    glEnd();


}



void mysterious_house(GLint x, GLint y) {
    // Mark grid as obstacle for the hotel
    markObstacle(x - 120, y - 150, 240, 300);  // Adjust obstacle for the hotel size

    // Roof top
    glBegin(GL_POLYGON);
        glColor3f(1.0, 0.8, 0.6); // Soft peach for the roof
        glVertex2i(x - 120, y + 150); // Left roof point
        glVertex2i(x + 120, y + 150); // Right roof point
        glVertex2i(x + 150, y + 100); // Right roof lower point
        glVertex2i(x - 150, y + 100); // Left roof lower point
    glEnd();

    // 3rd Floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.9); // Light cream for the third floor
        glVertex2i(x - 100, y + 100); // Bottom left
        glVertex2i(x - 100, y + 50);  // Bottom left lower
        glVertex2i(x + 100, y + 50);  // Bottom right lower
        glVertex2i(x + 100, y + 100); // Bottom right
    glEnd();

    // 2nd Floor
    glBegin(GL_POLYGON);
        glColor3f(0.9, 0.8, 0.7); // Light beige for the second floor
        glVertex2i(x - 100, y + 50); // Bottom left
        glVertex2i(x - 100, y);      // Bottom left lower
        glVertex2i(x + 100, y);      // Bottom right lower
        glVertex2i(x + 100, y + 50); // Bottom right
    glEnd();

    // 1st Floor
    glBegin(GL_POLYGON);
        glColor3f(0.95, 0.93, 0.85); // Very light tan for the first floor
        glVertex2i(x - 120, y); // Bottom left
        glVertex2i(x - 120, y - 100); // Top left
        glVertex2i(x + 120, y - 100); // Top right
        glVertex2i(x + 120, y); // Bottom right
    glEnd();

    // Main Entrance Door
    glBegin(GL_POLYGON);
        glColor3f(0.4, 0.2, 0.1); // Rich chocolate brown for the door
        glVertex2i(x - 30, y - 100); // Left side of door
        glVertex2i(x + 30, y - 100); // Right side of door
        glVertex2i(x + 30, y - 60);  // Top-right
        glVertex2i(x - 30, y - 60);  // Top-left
    glEnd();

    // Left Window on 1st floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.8); // Light yellow for windows
        glVertex2i(x - 100, y - 40); // Top-left of the window
        glVertex2i(x - 60, y - 40);  // Top-right
        glVertex2i(x - 60, y - 80);  // Bottom-right
        glVertex2i(x - 100, y - 80); // Bottom-left
    glEnd();

    // Right Window on 1st floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.8); // Light yellow for windows
        glVertex2i(x + 60, y - 40); // Top-right of the window
        glVertex2i(x + 100, y - 40); // Top-left
        glVertex2i(x + 100, y - 80); // Bottom-left
        glVertex2i(x + 60, y - 80); // Bottom-right
    glEnd();

    // Left Window on 2nd floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.8); // Light yellow for windows
        glVertex2i(x - 100, y + 10); // Top-left of the window
        glVertex2i(x - 60, y + 10);  // Top-right
        glVertex2i(x - 60, y - 30);  // Bottom-right
        glVertex2i(x - 100, y - 30); // Bottom-left
    glEnd();

    // Right Window on 2nd floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.8); // Light yellow for windows
        glVertex2i(x + 60, y + 10); // Top-right of the window
        glVertex2i(x + 100, y + 10); // Top-left
        glVertex2i(x + 100, y - 30); // Bottom-left
        glVertex2i(x + 60, y - 30); // Bottom-right
    glEnd();

    // Left Window on 3rd floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.8); // Light yellow for windows
        glVertex2i(x - 100, y + 60); // Top-left of the window
        glVertex2i(x - 60, y + 60);  // Top-right
        glVertex2i(x - 60, y + 20);  // Bottom-right
        glVertex2i(x - 100, y + 20); // Bottom-left
    glEnd();

    // Right Window on 3rd floor
    glBegin(GL_POLYGON);
        glColor3f(1.0, 1.0, 0.8); // Light yellow for windows
        glVertex2i(x + 60, y + 60); // Top-right of the window
        glVertex2i(x + 100, y + 60); // Top-left
        glVertex2i(x + 100, y + 20); // Bottom-left
        glVertex2i(x + 60, y + 20); // Bottom-right
    glEnd();

    // Hotel Sign
    glBegin(GL_POLYGON);
        glColor3f(1.0, 0.7, 0.7); // Light coral for the sign
        glVertex2i(x - 70, y + 130); // Bottom left
        glVertex2i(x - 70, y + 110); // Bottom left lower
        glVertex2i(x + 70, y + 110); // Bottom right lower
        glVertex2i(x + 70, y + 130); // Bottom right
    glEnd();

    // Hotel Text
    glColor3f(0.0, 0.0, 0.0); // Black text for contrast
    print("  ", x - 50, y + 120, 10); // Text on the sign
}





#endif // ASSETS_H
