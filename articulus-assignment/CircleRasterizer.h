// CircleRasterizer.h - Problem 1: pick the grid points that best represent a circle.
//
// Selection strategy (documented design choice):
//   For every grid point compute its distance d from the exact circle center and
//   the radial error e = |d - r|. A point is selected when e <= tolerance, where
//   the default tolerance is half the grid spacing. This yields a ring one grid
//   spacing wide centered on the circle, so the result has no gaps and does not
//   fill the interior.
//
// Inner / outer circles (documented interpretation):
//   Both use the original center. Inner radius = minimum distance among the
//   selected points; outer radius = maximum distance among the selected points.
//   If nothing is selected the result is marked invalid and no circles are drawn.
#pragma once
#include <vector>
#include "GridModel.h"

struct RasterResult {
    std::vector<int> indices;  // selected grid point indices
    double innerRadius;
    double outerRadius;
    bool valid;                // false when nothing was selected
    RasterResult() : innerRadius(0.0), outerRadius(0.0), valid(false) {}
};

// tolerance <= 0 means "use half the grid spacing".
RasterResult rasterizeCircle(const GridModel& grid, const Point2D& center,
                             double radius, double tolerance = -1.0);
