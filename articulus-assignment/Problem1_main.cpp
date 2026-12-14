// Problem1_main.cpp - Circle rasterization.
// Press the left mouse button (exact center), drag to set the radius, release.
// Grid points closest to the circle turn blue; inner/outer circles drawn in red.
// A new press resets everything. ESC exits.
#include <cstdlib>
#include "DrawUtils.h"
#include "GridModel.h"
#include "CircleRasterizer.h"

namespace {

GridModel g_grid;
bool g_dragging = false;
bool g_hasCircle = false;     // a circle (preview or final) exists
Point2D g_center;             // exact mouse-down position, never snapped
double g_radius = 0.0;        // kept as double until drawing
RasterResult g_result;
int g_width = 800, g_height = 800;

void resetResult() {
    g_grid.clearSelection();
    g_result = RasterResult();
    g_hasCircle = false;
    g_radius = 0.0;
}

void display() {
    glClearColor(1.f, 1.f, 1.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. base grid + selected points
    const std::vector<GridPoint>& pts = g_grid.points();
    for (size_t i = 0; i < pts.size(); ++i) {
        if (pts[i].selected) draw::point(pts[i].x, pts[i].y, 8.f, 0.f, 0.f, 1.f);
        else                 draw::point(pts[i].x, pts[i].y, 5.f, 0.5f, 0.5f, 0.5f);
    }

    // 2. original circle (thick blue), preview while dragging or final
    if (g_hasCircle) draw::circle(g_center.x, g_center.y, g_radius, 3.f, 0.f, 0.f, 1.f);

    // 3. inner / outer circles (thin red) once rasterized
    if (!g_dragging && g_result.valid) {
        draw::circle(g_center.x, g_center.y, g_result.innerRadius, 1.f, 1.f, 0.f, 0.f);
        draw::circle(g_center.x, g_center.y, g_result.outerRadius, 1.f, 1.f, 0.f, 0.f);
    }

    draw::text(10, 18, "Drag with left mouse button to draw a circle. ESC = exit", 0.f, 0.f, 0.f);
    glutSwapBuffers();
}

void reshape(int w, int h) {
    g_width = w; g_height = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, w, h, 0.0, -1.0, 1.0);  // pixel coords, origin top-left
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    g_grid.layout(w, h);
    resetResult();  // grid moved, old circle no longer meaningful
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) return;
    if (state == GLUT_DOWN) {
        resetResult();
        g_center = Point2D(x, y);   // exact position, no snapping
        g_radius = 0.0;
        g_hasCircle = true;
        g_dragging = true;
    } else if (g_dragging) {
        g_radius = distanceBetween(g_center.x, g_center.y, x, y);
        g_dragging = false;         // preview ends
        g_result = rasterizeCircle(g_grid, g_center, g_radius);
        for (size_t i = 0; i < g_result.indices.size(); ++i)
            g_grid.setSelected(g_result.indices[i], true);
        if (g_radius <= 0.0) g_hasCircle = false;  // zero-radius click: nothing to show
    }
    glutPostRedisplay();
}

void motion(int x, int y) {
    if (!g_dragging) return;
    g_radius = distanceBetween(g_center.x, g_center.y, x, y);
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
}

}  // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(g_width, g_height);
    glutCreateWindow("Problem 1 - Circle Rasterization");
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);     // the mouse-motion callback the starter lacks
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
