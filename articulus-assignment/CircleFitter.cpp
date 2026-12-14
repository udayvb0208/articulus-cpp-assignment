#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

namespace {

// Solves M * v = rhs (3x3) with Gaussian elimination and partial pivoting.
// Returns false if the matrix is (numerically) singular.
bool solve3x3(double M[3][3], double rhs[3], double out[3]) {
    const double kPivotEps = 1e-9;  // system is normalized, so absolute is fine
    for (int col = 0; col < 3; ++col) {
        int pivot = col;
        for (int r = col + 1; r < 3; ++r)
            if (std::fabs(M[r][col]) > std::fabs(M[pivot][col])) pivot = r;
        if (std::fabs(M[pivot][col]) < kPivotEps) return false;
        if (pivot != col) {
            for (int k = 0; k < 3; ++k) std::swap(M[pivot][k], M[col][k]);
            std::swap(rhs[pivot], rhs[col]);
        }
        for (int r = col + 1; r < 3; ++r) {
            const double f = M[r][col] / M[col][col];
            for (int k = col; k < 3; ++k) M[r][k] -= f * M[col][k];
            rhs[r] -= f * rhs[col];
        }
    }
    for (int r = 2; r >= 0; --r) {  // back substitution
        double s = rhs[r];
        for (int k = r + 1; k < 3; ++k) s -= M[r][k] * out[k];
        out[r] = s / M[r][r];
    }
    return true;
}

size_t countDistinct(const std::vector<Point2D>& pts) {
    std::vector<Point2D> seen;
    for (const Point2D& p : pts) {
        bool dup = false;
        for (const Point2D& q : seen)
            if (std::fabs(p.x - q.x) < 1e-9 && std::fabs(p.y - q.y) < 1e-9) { dup = true; break; }
        if (!dup) seen.push_back(p);
    }
    return seen.size();
}

}  // namespace

const char* fitStatusMessage(FitStatus s) {
    switch (s) {
        case FitStatus::Ok:           return "Best-fit circle computed.";
        case FitStatus::NoPoints:     return "No points selected.";
        case FitStatus::TooFewPoints: return "Need at least 3 distinct points.";
        case FitStatus::Collinear:    return "Points are collinear - no circle fits.";
        case FitStatus::Unstable:     return "Points are nearly collinear - fit is unstable.";
    }
    return "";
}

CircleFit fitCircle(const std::vector<Point2D>& pts) {
    CircleFit fit;
    if (pts.empty()) { fit.status = FitStatus::NoPoints; return fit; }
    if (countDistinct(pts) < 3) { fit.status = FitStatus::TooFewPoints; return fit; }

    const double n = static_cast<double>(pts.size());

    // Center on the centroid and scale by RMS distance (conditioning).
    double mx = 0.0, my = 0.0;
    for (const Point2D& p : pts) { mx += p.x; my += p.y; }
    mx /= n; my /= n;

    double rms = 0.0;
    for (const Point2D& p : pts) rms += (p.x - mx) * (p.x - mx) + (p.y - my) * (p.y - my);
    rms = std::sqrt(rms / n);
    if (!(rms > 1e-12)) { fit.status = FitStatus::TooFewPoints; return fit; }

    // Normal-equation sums in normalized coordinates (u, v).
    double Su = 0, Sv = 0, Suu = 0, Svv = 0, Suv = 0;
    double Suz = 0, Svz = 0, Sz = 0;  // z = u^2 + v^2
    for (const Point2D& p : pts) {
        const double u = (p.x - mx) / rms;
        const double v = (p.y - my) / rms;
        const double z = u * u + v * v;
        Su += u; Sv += v; Suu += u * u; Svv += v * v; Suv += u * v;
        Suz += u * z; Svz += v * z; Sz += z;
    }

    double M[3][3] = { { Suu, Suv, Su }, { Suv, Svv, Sv }, { Su, Sv, n } };
    double rhs[3] = { -Suz, -Svz, -Sz };
    double sol[3] = { 0, 0, 0 };

    if (!solve3x3(M, rhs, sol)) { fit.status = FitStatus::Collinear; return fit; }

    const double A = sol[0], B = sol[1], C = sol[2];
    const double r2 = (A * A + B * B) / 4.0 - C;
    if (!std::isfinite(A) || !std::isfinite(B) || !std::isfinite(C) ||
        !std::isfinite(r2) || r2 <= 0.0) {
        fit.status = FitStatus::Unstable;
        return fit;
    }

    const double r = std::sqrt(r2);
    // In normalized units a healthy fit has r around 1; a huge r means ~collinear.
    if (r > 1e4) { fit.status = FitStatus::Unstable; return fit; }

    fit.cx = mx + (-A / 2.0) * rms;
    fit.cy = my + (-B / 2.0) * rms;
    fit.radius = r * rms;
    fit.status = FitStatus::Ok;
    return fit;
}
