#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;


// --- GLOBALS / CONFIG ---


// Clipping window boundaries (Set by user input in main)
float xmin_win = 100.0f;
float ymin_win = 100.0f;
float xmax_win = 400.0f;
float ymax_win = 300.0f;

// Window size for OpenGL
const int WINDOW_W = 600;
const int WINDOW_H = 600;

// A simple 2D point
struct Point2D {
    float x;
    float y;
};

// A line segment defined by 2 points (P1 -> P2)
struct Segment {
    Point2D p1;
    Point2D p2;
};

// Storage for all user-defined line segments
vector<Segment> segments;


// Draw a single line in OpenGL from (x1,y1) to (x2,y2)
void drawLine(float x1, float y1, float x2, float y2)
{
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}


// Draw the rectangular clipping window as an outline
void drawRect(float xmin, float ymin, float xmax, float ymax)
{
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();
}


/**
 * @brief Implements the Liang–Barsky Line Clipping Algorithm.
 * * @param xmin, ymin, xmax, ymax The clipping window boundaries.
 * @param P0, P1 The start and end points of the original line segment.
 * @param outP0, outP1 The start and end points of the resulting clipped segment (by reference).
 * @return true if the line is partially or fully visible, false otherwise.
 */
bool liangBarskyClip(
    float xmin, float ymin, float xmax, float ymax,
    Point2D P0, Point2D P1,
    Point2D &outP0, Point2D &outP1
){
    // Direction of the line (P = P0 + u * (P1 - P0))
    float dx = P1.x - P0.x;
    float dy = P1.y - P0.y;

    float u1 = 0.0f; // start of visible interval
    float u2 = 1.0f; // end of visible interval

    // Helper lambda function to test boundary intersection
    auto clipTest = [&](float p, float q) -> bool {
        
        // Parallel line case (p is 0)
        if (fabs(p) < 1e-9f) {
            if (q < 0.0f) {
                return false; // Parallel and outside (Trivial Reject)
            }
            return true;
        }

        float r = q / p;

        if (p < 0.0f) {
            // Outside -> Inside (potentially entering)
            if (r > u2) return false; // Entirely outside
            if (r > u1) u1 = r;       // Update u1 (clip start)
        } else {
            // Inside -> Outside (potentially exiting)
            if (r < u1) return false; // Entirely outside
            if (r < u2) u2 = r;       // Update u2 (clip end)
        }

        return true;
    };

    // Test the 4 boundaries: Left, Right, Bottom, Top
    if (!clipTest(-dx, P0.x - xmin)) return false; // Left boundary (p1, q1)
    if (!clipTest( dx, xmax - P0.x)) return false; // Right boundary (p2, q2)
    if (!clipTest(-dy, P0.y - ymin)) return false; // Bottom boundary (p3, q3)
    if (!clipTest( dy, ymax - P0.y)) return false; // Top boundary (p4, q4)

    // Final check for trivial rejection
    if (u2 < u1) return false;

    // Calculate final clipped endpoints
    outP0.x = P0.x + u1 * dx;
    outP0.y = P0.y + u1 * dy;
    outP1.x = P0.x + u2 * dx;
    outP1.y = P0.y + u2 * dy;

    return true;
}


// draws everything

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. Draw the clipping window rectangle (CYAN)
    glColor3f(0.0f, 1.0f, 1.0f);
    drawRect(xmin_win, ymin_win, xmax_win, ymax_win);

    // 2. Process and draw each segment
    for (const auto &seg : segments)
    {
        // Draw original un-clipped line (RED)
        glColor3f(1.0f, 0.0f, 0.0f); // Changed from Gray to RED
        drawLine(seg.p1.x, seg.p1.y, seg.p2.x, seg.p2.y);

        // Compute its clipped version
        Point2D c0, c1;
        bool visible = liangBarskyClip(
            xmin_win, ymin_win, xmax_win, ymax_win,
            seg.p1, seg.p2,
            c0, c1
        );

        // Draw the visible portion (GREEN)
        if (visible) {
            glColor3f(0.0f, 1.0f, 0.0f); // Changed from Yellow to GREEN
            drawLine(c0.x, c0.y, c1.x, c1.y);
        }
    }

    glFlush();
}



void initGL()
{
    // Set background to black and opaque
    glClearColor(0.0, 0.0, 0.0, 1.0);

    // Set up a 2D orthographic view
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WINDOW_W, 0.0, WINDOW_H);

    // Set line thickness
    glLineWidth(2.0f);
}

// take user input, init GLUT, start render loop

int main(int argc, char** argv)
{
    // --- USER INPUT BLOCK ---
    cout << "x-min y-min x-max y-max: ";
    if (!(cin >> xmin_win >> ymin_win >> xmax_win >> ymax_win)) return 1;

    // Fix if user accidentally entered reversed corners
    if (xmin_win > xmax_win) std::swap(xmin_win, xmax_win);
    if (ymin_win > ymax_win) std::swap(ymin_win, ymax_win);

    int n;
    cout << "How many line segments? ";
    if (!(cin >> n)) return 1;

    segments.resize(n);

    cout << "--- Enter Segments ---\n";
    for (int i = 0; i < n; i++) {
        cout << "Segment " << i+1 << " (x1 y1 x2 y2): ";
        if (!(cin >> segments[i].p1.x
                 >> segments[i].p1.y
                 >> segments[i].p2.x
                 >> segments[i].p2.y)) return 1;
    }

    cout << "\nOriginal Lines (RED), Clipped Lines (GREEN), Window (CYAN).\n";

    // GLUT init
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_W, WINDOW_H);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("CSE 426 - Task 03: Liang-Barsky Line Clipping");

    initGL();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
