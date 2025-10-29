#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <iostream>
using namespace std;



// Window size in pixels
const int WINDOW_W = 640;
const int WINDOW_H = 480;

// Default drawing center (Overwritten by user)
int centerX = 320;
int centerY = 240;


int numCircles      = 10;   // how many concentric circles
int startRadius     = 20;   // radius of innermost circle
int radiusStep      = 15;   // radius increases each next circle
int startThickness  = 2;    // thickness of innermost circle
int thicknessStep   = 1;    // thickness increases each next circle


// User-defined gradient colors (default to Red and Blue)
float r1 = 1.0f, g1 = 0.0f, b1 = 0.0f; // Inner Color
float r2 = 0.0f, g2 = 0.0f, b2 = 1.0f; // Outer Color


void putPixel(int x, int y)
{
    glVertex2i(x, y);
}

/**
 * @brief Plots the 8 symmetric points for a given offset (x, y) from the center.
 */
void plotCircleOctants(int cx, int cy, int x, int y)
{
    putPixel(cx + x, cy + y); // Octant 1 ( +x, +y )
    putPixel(cx - x, cy + y); // Octant 2 ( -x, +y )
    putPixel(cx + x, cy - y); // Octant 4 ( +x, -y )
    putPixel(cx - x, cy - y); // Octant 3 ( -x, -y )

    putPixel(cx + y, cy + x); // Octant 8 ( +y, +x )
    putPixel(cx - y, cy + x); // Octant 7 ( -y, +x )
    putPixel(cx + y, cy - x); // Octant 5 ( +y, -x )
    putPixel(cx - y, cy - x); // Octant 6 ( -y, -x )
}


/**
 * @brief Draws a thick circle using the Midpoint Circle Algorithm.
 * Thickness is achieved by drawing multiple concentric single-pixel circles (a filled ring).
 */
void drawThickCircle(int cx, int cy, int R, int thickness)
{
    // Loop for each layer of thickness: radii R, R+1, ..., R+thickness-1
    for (int t = 0; t < thickness; t++)
    {
        int r = R + t;      
        
        // Midpoint Circle Algorithm initialization
        int x = 0;
        int y = r;
        int d = 1 - r;      // Initial decision parameter (p0)

        glBegin(GL_POINTS);
        while (y >= x)
        {
            // Draw the 8 symmetric points for the current radius r
            plotCircleOctants(cx, cy, x, y);

            // Update decision parameter and coordinates
            if (d < 0)
            {
                // Choose East pixel (d_new = d + 2*x + 3)
                d += 2 * x + 3;
            }
            else
            {
                // Choose South-East pixel (d_new = d + 2*(x - y) + 5)
                d += 2 * (x - y) + 5;
                y--;
            }
            x++;
        }
        glEnd();
    }
}


/**
 * @brief Linear Interpolation function for color components.
 */
float lerp(float startC, float endC, float t)
{
    // t should be between 0.0 and 1.0
    return startC + t * (endC - startC);
}


/**
 * @brief Draws multiple concentric circles with increasing radius, thickness, and a color gradient. (Task 02)
 */
void drawConcentricGradient()
{
    for (int i = 0; i < numCircles; i++)
    {
        // Calculate dynamic radius and thickness for the i-th circle
        int R     = startRadius    + i * radiusStep;
        int thick = startThickness + i * thicknessStep;

        // Calculate the interpolation factor (t)
        float t = 0.0f;
        if (numCircles > 1)
            // t ranges from 0.0 (for i=0) to 1.0 (for i=numCircles-1)
            t = (float)i / (float)(numCircles - 1);

        // Interpolate color components
        float rr = lerp(r1, r2, t);
        float gg = lerp(g1, g2, t);
        float bb = lerp(b1, b2, t);

        // Set current drawing color
        glColor3f(rr, gg, bb);

        // Draw the thick circle with the calculated color
        drawThickCircle(centerX, centerY, R, thick);
    }
}


void display()
{
    // Clear the screen (background set to white in initGL)
    glClear(GL_COLOR_BUFFER_BIT);

    drawConcentricGradient();

    glFlush();
}


void initGL()
{
    // Set background to white
    glClearColor(1.0, 1.0, 1.0, 0.0);

    // How big each plotted pixel will look
    glPointSize(2.0);

    // Switch to projection matrix and set it
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Set up 2D coordinate system
    gluOrtho2D(0.0, WINDOW_W, 0.0, WINDOW_H);
}


int main(int argc, char** argv)
{
    // --- Collect runtime parameters from user ---
    cout << "Enter centerX centerY (e.g. 320 240): ";
    if (!(cin >> centerX >> centerY)) return 1;

    cout << "Enter number of circles (e.g. 10): ";
    if (!(cin >> numCircles)) return 1;
    if (numCircles < 1) numCircles = 1;

    cout << "Enter startRadius and radiusStep (e.g. 20 15): ";
    if (!(cin >> startRadius >> radiusStep)) return 1;

    cout << "Enter startThickness and thicknessStep (e.g. 2 1): ";
    if (!(cin >> startThickness >> thicknessStep)) return 1;
    if (startThickness < 1) startThickness = 1;

    cout << "Enter inner color RGB (0..1 each), e.g. 1 0 0 for red: ";
    if (!(cin >> r1 >> g1 >> b1)) return 1;

    cout << "Enter outer color RGB (0..1 each), e.g. 0 0 1 for blue: ";
    if (!(cin >> r2 >> g2 >> b2)) return 1;

    // Echo back the configuration
    cout << "\n--- Configuration ---\n";
    cout << " Center: (" << centerX << ", " << centerY << ")\n";
    cout << " Circles: " << numCircles << "\n";
    cout << " Radius: " << startRadius << " (step " << radiusStep << ")\n";
    cout << " Thickness: " << startThickness << " (step " << thicknessStep << ")\n";
    cout << " Inner Color: (" << r1 << ", " << g1 << ", " << b1 << ")\n";
    cout << " Outer Color: (" << r2 << ", " << g2 << ", " << b2 << ")\n";
    cout << "---------------------\n";

    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);             
    glutInitWindowSize(WINDOW_W, WINDOW_H);                  
    glutInitWindowPosition(100, 100);                        
    glutCreateWindow("CSE 426 - Task 02: Concentric Circles with Gradient");  

    initGL();              
    glutDisplayFunc(display);      

    
    glutMainLoop();

    return 0;
}
