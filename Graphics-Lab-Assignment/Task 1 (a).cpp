#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cstdlib>
#include <cmath>
#include <iostream>
#include <algorithm> // Required for std::swap

using namespace std;

// --------- SETTINGS ---------
const int WIN_W = 640;
const int WIN_H = 480;

// Global coordinates (will be set by user input in main)
int X1_USER = 0;
int Y1_USER = 0;
int X2_USER = 0;
int Y2_USER = 0;

// Line Color (R, G, B) - Now set to Red for distinction
const float LINE_COLOR[] = {1.0f, 0.0f, 0.0f}; 

// Draw a single pixel with specified color
void putPixel(int x, int y, const float color[])
{
    glColor3fv(color); // Set the color for this pixel
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

/**
 * @brief Generalized Bresenham Line Drawing Algorithm (Task 01.a)
 * Handles all line orientations (positive/negative slopes, vertical, horizontal).
 * * @param x1, y1 Start point
 * @param x2, y2 End point
 * @param color RGB color array
 */
void bresenhamLine(int x1, int y1, int x2, int y2, const float color[])
{
    // Step 1: Calculate deltas
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    // Step 2: Decide the direction to step in x and y
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    // Step 3: Choose driving axis (Handle steep lines by swapping roles of x and y)
    bool steep = dy > dx;

    if (steep)
    {
        // Swap x<->y in both points so we always "drive" the larger delta (dx)
        std::swap(x1, y1);
        std::swap(x2, y2);
        std::swap(dx, dy);
        std::swap(sx, sy);
    }

    // Bresenham error term
    int err = 2 * dy - dx;

    int x = x1;
    int y = y1;

    for (int i = 0; i <= dx; i++)
    {
        if (steep)
        {
            // If we swapped earlier, swap back when plotting (y is now the x-coordinate, x is the y-coordinate)
            putPixel(y, x, color);
        }
        else
        {
            putPixel(x, y, color);
        }

        // Standard Bresenham update
        if (err > 0)
        {
            y += sy;
            err -= 2 * dx;
        }

        x += sx; // Primary axis step
        err += 2 * dy;
    }
}

// Display callback
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Call Bresenham with user-defined points and the chosen color
    bresenhamLine(X1_USER, Y1_USER, X2_USER, Y2_USER, LINE_COLOR);

    glFlush();
}

// Setup projection, background, etc.
void initGL()
{
    glClearColor(0.0, 0.0, 0.0, 1.0); // black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // set up a 2D orthographic projection where (0,0) is bottom-left
    gluOrtho2D(0, WIN_W, 0, WIN_H);

    glPointSize(2.0f); // make the pixels a bit larger
}

int main(int argc, char** argv)
{
    // USER INPUT BLOCK
    cout << "Enter x1 y1 x2 y2: ";
    if (cin >> X1_USER >> Y1_USER >> X2_USER >> Y2_USER)
    {
        cout << "Drawing line from (" << X1_USER << ", " << Y1_USER << ") to ("
             << X2_USER << ", " << Y2_USER << ") in Red.\n";
    }
    else
    {
        cerr << "Error reading input. Exiting.\n";
        return 1; 
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("CSE 426 - Task 1.a: Bresenham Line");

    initGL();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
