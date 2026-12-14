// tests.cpp - console tests for the geometry logic (no OpenGL needed).
#include <cassert>
#include <cmath>
#include <cstdio>
#include "GridModel.h"
#include "CircleRasterizer.h"
#include "CircleFitter.h"

static bool near(double a, double b, double eps) { return std::fabs(a - b) < eps; }

int main() {
    GridModel grid;
    grid.layout(800, 800);
    assert(grid.points().size() == 400);
    int selected = 0;
    for (const GridPoint& p : grid.points()) selected += p.selected;
    assert(selected == 0);

    // nearest-point selection
    const GridPoint& p = grid.points()[GridModel::indexOf(5, 7)];
    assert(grid.nearestPoint(p.x + 3, p.y - 2, 0.4 * grid.spacing()) == GridModel::indexOf(5, 7));
    assert(grid.nearestPoint(p.x + grid.spacing() / 2, p.y + grid.spacing() / 2,
                             0.4 * grid.spacing()) == -1);  // far click selects nothing

    // ---- Problem 1 ----
    Point2D c(400.3, 399.7);
    RasterResult r = rasterizeCircle(grid, c, 200.0);
    assert(r.valid && !r.indices.empty());
    assert(r.innerRadius <= r.outerRadius);
    assert(r.innerRadius >= 200.0 - 0.5 * grid.spacing() - 1e-9);
    assert(r.outerRadius <= 200.0 + 0.5 * grid.spacing() + 1e-9);
    assert(r.indices.size() < 150);                       // ring, not a filled disc
    assert(!rasterizeCircle(grid, c, 0.0).valid);          // zero radius safe
    assert(!rasterizeCircle(grid, Point2D(5000, 5000), 10).valid);  // empty selection safe
    std::printf("Problem 1: %zu points, inner=%.2f outer=%.2f\n",
                r.indices.size(), r.innerRadius, r.outerRadius);

    // ---- Problem 2 ----
    assert(fitCircle({}).status == FitStatus::NoPoints);
    assert(fitCircle({Point2D(1, 1)}).status == FitStatus::TooFewPoints);
    assert(fitCircle({Point2D(1, 1), Point2D(2, 3)}).status == FitStatus::TooFewPoints);
    assert(fitCircle({Point2D(1, 1), Point2D(1, 1), Point2D(1, 1)}).status == FitStatus::TooFewPoints);
    assert(!fitCircle({Point2D(0, 0), Point2D(1, 1), Point2D(2, 2)}).ok());       // collinear
    assert(!fitCircle({Point2D(0, 0), Point2D(100, 0), Point2D(200, 0.0000001)}).ok());  // ~collinear

    // exact circle: center (300, 250), radius 120
    std::vector<Point2D> pts;
    for (int i = 0; i < 8; ++i) {
        const double a = i * 0.7853981633974483;
        pts.push_back(Point2D(300 + 120 * std::cos(a), 250 + 120 * std::sin(a)));
    }
    CircleFit f = fitCircle(pts);
    assert(f.ok());
    assert(near(f.cx, 300, 1e-6) && near(f.cy, 250, 1e-6) && near(f.radius, 120, 1e-6));

    // 3 points (right angle at origin): circle through (0,0),(4,0),(0,3) -> center (2,1.5), r=2.5
    CircleFit t = fitCircle({Point2D(0, 0), Point2D(4, 0), Point2D(0, 3)});
    assert(t.ok() && near(t.cx, 2, 1e-9) && near(t.cy, 1.5, 1e-9) && near(t.radius, 2.5, 1e-9));

    // noisy grid points: radius close to true value
    GridModel g2; g2.layout(800, 800);
    std::vector<Point2D> ring;
    RasterResult rr = rasterizeCircle(g2, Point2D(400, 400), 180.0);
    for (int idx : rr.indices) ring.push_back(Point2D(g2.points()[idx].x, g2.points()[idx].y));
    CircleFit nf = fitCircle(ring);
    assert(nf.ok() && near(nf.radius, 180.0, g2.spacing()));
    std::printf("Problem 2: noisy fit center=(%.2f,%.2f) r=%.2f (true 400,400 r=180)\n",
                nf.cx, nf.cy, nf.radius);

    std::printf("All tests passed.\n");
    return 0;
}
