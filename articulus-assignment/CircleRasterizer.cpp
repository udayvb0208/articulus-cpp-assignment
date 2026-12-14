#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>

RasterResult rasterizeCircle(const GridModel& grid, const Point2D& center,
                             double radius, double tolerance) {
    RasterResult result;
    if (!(radius > 1e-9) || !std::isfinite(radius)) return result;  // zero/invalid radius

    if (tolerance <= 0.0) tolerance = 0.5 * grid.spacing();

    double minD = 0.0, maxD = 0.0;
    const std::vector<GridPoint>& pts = grid.points();
    for (size_t i = 0; i < pts.size(); ++i) {
        const double d = distanceBetween(center.x, center.y, pts[i].x, pts[i].y);
        const double e = std::fabs(d - radius);
        if (e <= tolerance) {
            if (result.indices.empty()) {
                minD = maxD = d;
            } else {
                minD = std::min(minD, d);
                maxD = std::max(maxD, d);
            }
            result.indices.push_back(static_cast<int>(i));
        }
    }

    if (!result.indices.empty()) {
        result.innerRadius = minD;
        result.outerRadius = maxD;
        result.valid = true;
    }
    return result;
}
