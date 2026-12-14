// CircleFitter.h - Problem 2: algebraic least-squares circle fit.
//
// Model:  x^2 + y^2 + A x + B y + C = 0
// Minimizing sum (x^2+y^2+Ax+By+C)^2 gives a 3x3 normal-equation system that is
// solved with Gaussian elimination (partial pivoting). Then
//   a = -A/2,  b = -B/2,  r = sqrt((A^2+B^2)/4 - C).
// Points are centered on their centroid and scaled before solving to keep the
// system well conditioned. This module has no OpenGL dependency.
#pragma once
#include <vector>
#include "Geometry.h"

enum class FitStatus {
    Ok,
    NoPoints,
    TooFewPoints,   // fewer than 3 distinct points
    Collinear,      // degenerate (singular) system
    Unstable        // nearly collinear / non-finite / non-positive r^2
};

struct CircleFit {
    FitStatus status;
    double cx;
    double cy;
    double radius;
    CircleFit() : status(FitStatus::NoPoints), cx(0.0), cy(0.0), radius(0.0) {}
    bool ok() const { return status == FitStatus::Ok; }
};

const char* fitStatusMessage(FitStatus status);
CircleFit fitCircle(const std::vector<Point2D>& points);
