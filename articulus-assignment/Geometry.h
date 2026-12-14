// Geometry.h - small shared geometry helpers (no OpenGL dependency).
#pragma once
#include <cmath>

struct Point2D {
    double x;
    double y;
    Point2D() : x(0.0), y(0.0) {}
    Point2D(double px, double py) : x(px), y(py) {}
};

// Euclidean distance between two points.
inline double distanceBetween(double x1, double y1, double x2, double y2) {
    return std::sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

inline double distanceBetween(const Point2D& a, const Point2D& b) {
    return distanceBetween(a.x, a.y, b.x, b.y);
}
