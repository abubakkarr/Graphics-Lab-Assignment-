#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>
#include <cmath>
using namespace std;


// --- GLOBALS (values from user) ---

// These are initialized with default values but are overwritten by user input in main()
int x_start = 50;
int y_start = 50;
int x_end   = 400;
int y_end   = 300;
int LINE_WIDTH = 3;   // user chooses this

const int WINDOW_W = 500;
const int WINDOW_H = 500;

/*
    Put ONE pixel at (x,y)
*/
void putPixel(int x, int y)
{
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}


/**
 * @brief Draws a segment of pixels perpendicular to the line's direction to create thickness.
 * @param x, y The current Bresenham pixel location
 * @param steep True if dy > dx (major axis is y)
 * @param thickness The desired line width W
 */
void drawThickPixelBar(int x, int y, bool steep, int thickness)
{
    int half = thickness / 2; // integer division handles odd/even

    if (!steep)
    {
        // Shallow line (driving in X) -> thicken in Y direction
        // This corresponds to a vertical bar of thickness W
        for (int o = -half; o <= half; o++)
        {
            putPixel(x, y + o);
        }
    }
    else
    {
        // Steep line (driving in Y) -> thicken in X direction
        // This corresponds to a horizontal bar of thickness W
        for (int o = -half; o <= half; o++)
        {
            putPixel(x + o, y);
        }
    }
}

/**
 * @brief Generalized Bresenham that draws a line with thickness. (Task 01.b)
 * @param x1, y1 Start point
 * @param x2, y2 End point
 * @param thickness The width W
 */
void bresenhamLine(int x1, int y1, int x2, int y2, int thickness)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    // If dy > dx, slope magnitude > 1 -> "steep"
    bool steep = (dy > dx);

    // Initial Bresenham error term
    // p0 = 2*dy - dx (shallow) OR 2*dx - dy (steep)
    int err = (steep ? 2*dx - dy : 2*dy - dx);

    int x = x1;
    int y = y1;

    // The number of steps is the length of the major axis
    int steps = steep ? dy : dx;

    for (int i = 0; i <= steps; i++)
    {
        // Draw the thick bar at the current pixel position
        drawThickPixelBar(x, y, steep, thickness);

        if (!steep) // Shallow case (driving in X, stepping in Y)
        {
            if (err > 0)
            {
                y += sy;
                err -= 2 * dx; // Error reset/decrement for y step
            }
            x += sx;          // Always step in X
            err += 2 * dy;    // Error increment for x step
        }
        else // Steep case (driving in Y, stepping in X)
        {
            if (err > 0)
            {
                x += sx;
                err -= 2 * dy; // Error reset/decrement for x step
            }
            y += sy;          // Always step in Y
            err += 2 * dx;    // Error increment for y step
        }
    }
}

/*
    GLUT display callback
*/
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw axis lines (gray)
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINES);
        // horizontal mid
        glVertex2i(0, WINDOW_H/2);
        glVertex2i(WINDOW_W, WINDOW_H/2);
        // vertical mid
        glVertex2i(WINDOW_W/2, 0);
        glVertex2i(WINDOW_W/2, WINDOW_H);
    glEnd();

    // Draw our thick line (Changed to BLUE color for distinction)
    glColor3f(0.0f, 0.0f, 1.0f); // R=0, G=0, B=1.0 (Blue)
    bresenhamLine(x_start, y_start, x_end, y_end, LINE_WIDTH);

    glFlush();
}

/*
    Basic GL setup
*/
void initGL()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);   // black background
    glPointSize(3.0);                   // pixel size for plotting

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_W, 0, WINDOW_H); // left,right,bottom,top
}


int main(int argc, char** argv)
{
    // USER INPUT BLOCK
    cout << "Enter x1 y1 x2 y2: ";
    cin >> x_start >> y_start >> x_end >> y_end;

    cout << "Enter line thickness (e.g. 1, 3, 5): ";
    cin >> LINE_WIDTH;

    if (LINE_WIDTH < 1) LINE_WIDTH = 1; // safety

    cout << "Drawing line from (" << x_start << ", " << y_start << ") to ("
         << x_end << ", " << y_end << ") with thickness " << LINE_WIDTH << ".\n";

    // GLUT init
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_W, WINDOW_H);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("CSE 426 - Task 1.b: Bresenham Thick Line");

    initGL();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
