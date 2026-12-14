// Problem2_main.cpp - Best-fit circle.
// Left-click grid points to select / deselect (blue / gray).
// G = fit and show best-fit circle, C = clear grid, ESC = exit.
#include <cstdlib>
#include <string>
#include "DrawUtils.h"
#include "GridModel.h"
#include "CircleFitter.h"

namespace {

GridModel g_grid;
CircleFit g_fit;
bool g_showFit = false;
std::string g_status = "Click points, then press G to fit a circle. C clears.";
int g_width = 800, g_height = 800;

void display() {
    glClearColor(1.f, 1.f, 1.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    const std::vector<GridPoint>& pts = g_grid.points();
    for (size_t i = 0; i < pts.size(); ++i) {
        if (pts[i].selected) draw::point(pts[i].x, pts[i].y, 8.f, 0.f, 0.f, 1.f);
        else                 draw::point(pts[i].x, pts[i].y, 5.f, 0.5f, 0.5f, 0.5f);
    }

    if (g_showFit && g_fit.ok())
        draw::circle(g_fit.cx, g_fit.cy, g_fit.radius, 2.f, 1.f, 0.f, 0.f, 360);

    draw::text(10, 18, g_status, 0.f, 0.f, 0.f);
    glutSwapBuffers();
}

void reshape(int w, int h) {
    g_width = w; g_height = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, w, h, 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    g_grid.layout(w, h);   // selection state is preserved
    g_showFit = false;     // fitted circle was in old pixel coordinates
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
    const int idx = g_grid.nearestPoint(x, y, 0.4 * g_grid.spacing());
    if (idx >= 0) {
        g_grid.toggle(idx);
        g_showFit = false;  // selection changed; press G again
        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == 'g' || key == 'G') {
        g_fit = fitCircle(g_grid.selectedPositions());
        g_showFit = g_fit.ok();
        g_status = fitStatusMessage(g_fit.status);
        glutPostRedisplay();
    } else if (key == 'c' || key == 'C') {
        g_grid.clearSelection();
        g_fit = CircleFit();
        g_showFit = false;
        g_status = "Grid cleared.";
        glutPostRedisplay();
    }
}

}  // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(g_width, g_height);
    glutCreateWindow("Problem 2 - Best-Fit Circle");
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
