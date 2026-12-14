// GridModel.h - the shared 20 x 20 grid of points used by both problems.
#pragma once
#include <vector>
#include "Geometry.h"

struct GridPoint {
    int row;
    int col;
    double x;        // canvas (pixel) X
    double y;        // canvas (pixel) Y
    bool selected;   // false = gray, true = blue
};

class GridModel {
public:
    static const int kRows = 20;
    static const int kCols = 20;
    static const int kCount = kRows * kCols;

    GridModel();

    // Centers the grid inside a canvas of the given pixel size.
    void layout(double canvasWidth, double canvasHeight, double margin = 60.0);

    const std::vector<GridPoint>& points() const { return points_; }
    double spacing() const { return spacing_; }

    // Index of grid point (row, col).
    static int indexOf(int row, int col) { return row * kCols + col; }

    // Coordinate conversion: logical (col,row) <-> canvas pixels.
    Point2D gridToCanvas(double col, double row) const;
    Point2D canvasToGrid(double x, double y) const;

    // Nearest grid point to (mx,my) within maxDist pixels, or -1.
    int nearestPoint(double mx, double my, double maxDist) const;

    void toggle(int index);
    void clearSelection();
    void setSelected(int index, bool selected);

    // Canvas positions of all currently selected points.
    std::vector<Point2D> selectedPositions() const;

private:
    std::vector<GridPoint> points_;
    double originX_;
    double originY_;
    double spacing_;
};
