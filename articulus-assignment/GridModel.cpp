#include "GridModel.h"
#include <algorithm>

GridModel::GridModel() : points_(kCount), originX_(0.0), originY_(0.0), spacing_(1.0) {
    layout(800.0, 800.0);
}

void GridModel::layout(double canvasWidth, double canvasHeight, double margin) {
    const double side = std::min(canvasWidth, canvasHeight) - 2.0 * margin;
    spacing_ = std::max(side, 1.0) / (kCols - 1);
    const double gridSize = spacing_ * (kCols - 1);
    originX_ = (canvasWidth - gridSize) / 2.0;
    originY_ = (canvasHeight - gridSize) / 2.0;

    for (int r = 0; r < kRows; ++r) {
        for (int c = 0; c < kCols; ++c) {
            GridPoint& p = points_[indexOf(r, c)];
            const bool keep = p.selected;  // keep state if re-laid out (e.g. resize)
            p.row = r;
            p.col = c;
            p.x = originX_ + c * spacing_;
            p.y = originY_ + r * spacing_;
            p.selected = keep;
        }
    }
}

Point2D GridModel::gridToCanvas(double col, double row) const {
    return Point2D(originX_ + col * spacing_, originY_ + row * spacing_);
}

Point2D GridModel::canvasToGrid(double x, double y) const {
    return Point2D((x - originX_) / spacing_, (y - originY_) / spacing_);
}

int GridModel::nearestPoint(double mx, double my, double maxDist) const {
    int best = -1;
    double bestDist = maxDist;
    for (int i = 0; i < kCount; ++i) {
        const double d = distanceBetween(mx, my, points_[i].x, points_[i].y);
        if (d <= bestDist) {
            bestDist = d;
            best = i;
        }
    }
    return best;
}

void GridModel::toggle(int index) {
    if (index >= 0 && index < kCount) points_[index].selected = !points_[index].selected;
}

void GridModel::setSelected(int index, bool selected) {
    if (index >= 0 && index < kCount) points_[index].selected = selected;
}

void GridModel::clearSelection() {
    for (GridPoint& p : points_) p.selected = false;
}

std::vector<Point2D> GridModel::selectedPositions() const {
    std::vector<Point2D> out;
    for (const GridPoint& p : points_) {
        if (p.selected) out.push_back(Point2D(p.x, p.y));
    }
    return out;
}
