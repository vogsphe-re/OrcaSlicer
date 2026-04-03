#include "TravelOptimizer.hpp"

namespace Slic3r {
namespace Laser {

size_t TravelOptimizer::find_nearest(const std::vector<Polyline>& polylines,
                                      const std::vector<bool>& visited,
                                      const Point& current_pos,
                                      bool& reverse)
{
    size_t best_idx = 0;
    double best_dist = std::numeric_limits<double>::max();
    reverse = false;

    for (size_t i = 0; i < polylines.size(); ++i) {
        if (visited[i] || polylines[i].empty())
            continue;

        // Distance to start point
        double dist_start = (current_pos - polylines[i].front()).cast<double>().squaredNorm();
        if (dist_start < best_dist) {
            best_dist = dist_start;
            best_idx = i;
            reverse = false;
        }

        // Distance to end point (reversed path)
        // Only consider reversal for open polylines (first != last)
        if (polylines[i].front() != polylines[i].back()) {
            double dist_end = (current_pos - polylines[i].back()).cast<double>().squaredNorm();
            if (dist_end < best_dist) {
                best_dist = dist_end;
                best_idx = i;
                reverse = true;
            }
        }
    }

    return best_idx;
}

std::vector<Polyline> TravelOptimizer::optimize(const std::vector<Polyline>& polylines, const Point& start_pos)
{
    if (polylines.size() <= 1)
        return polylines;

    std::vector<Polyline> result;
    result.reserve(polylines.size());

    std::vector<bool> visited(polylines.size(), false);
    Point current_pos = start_pos;

    for (size_t n = 0; n < polylines.size(); ++n) {
        bool should_reverse = false;
        size_t idx = find_nearest(polylines, visited, current_pos, should_reverse);
        visited[idx] = true;

        Polyline pl = polylines[idx];
        if (should_reverse)
            pl.reverse();

        if (!pl.empty())
            current_pos = pl.back();

        result.push_back(std::move(pl));
    }

    return result;
}

} // namespace Laser
} // namespace Slic3r
