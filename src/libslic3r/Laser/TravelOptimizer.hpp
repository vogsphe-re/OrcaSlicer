#pragma once

#include "../libslic3r.h"
#include "../Polyline.hpp"
#include "../Point.hpp"
#include <vector>
#include <algorithm>
#include <limits>

namespace Slic3r {
namespace Laser {

// Optimizes travel order of laser path segments using nearest-neighbor heuristic
class TravelOptimizer {
public:
    TravelOptimizer() = default;

    // Reorder polylines to minimize total rapid (travel) distance.
    // Uses nearest-neighbor heuristic starting from the origin (0,0).
    // May reverse open polylines if the end point is closer than the start point.
    static std::vector<Polyline> optimize(const std::vector<Polyline>& polylines, const Point& start_pos = Point(0, 0));

private:
    // Find the index of the nearest polyline (by start or end point) to the given position.
    // Sets `reverse` to true if the end point is closer (meaning the polyline should be reversed).
    static size_t find_nearest(const std::vector<Polyline>& polylines,
                               const std::vector<bool>& visited,
                               const Point& current_pos,
                               bool& reverse);
};

} // namespace Laser
} // namespace Slic3r
