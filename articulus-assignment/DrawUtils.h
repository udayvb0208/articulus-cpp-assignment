// DrawUtils.h - thin OpenGL/GLUT drawing helpers shared by both programs.
// If you integrate with the supplied Canvas class, replace these calls with the
// Canvas point/circle helpers (wrapping line width with glLineWidth as needed).
#pragma once
#include <cmath>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

namespace draw {

inline void point(double x, double y, float size, float r, float g, float b) {
    glPointSize(size);
    glColor3f(r, g, b);
    glBegin(GL_POINTS);
    glVertex2d(x, y);
    glEnd();
}

inline void circle(double cx, double cy, double radius, float lineWidth,
                   float r, float g, float b, int segments = 180) {
    if (!(radius > 0.0)) return;
    const double kTwoPi = 6.283185307179586;
    glLineWidth(lineWidth);
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double a = kTwoPi * i / segments;
        glVertex2d(cx + radius * std::cos(a), cy + radius * std::sin(a));
    }
    glEnd();
    glLineWidth(1.0f);  // restore default width
}

inline void text(double x, double y, const std::string& s, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for (size_t i = 0; i < s.size(); ++i)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, s[i]);
}

}  // namespace draw
