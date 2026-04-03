#include "LaserJob.hpp"

namespace Slic3r {
namespace Laser {

void LaserJob::add_rapid_if_needed(const Point& current, const Point& target)
{
    if (current != target)
        m_toolpath.add_rapid(current, target);
}

bool LaserJob::compute_cut_toolpaths()
{
    m_toolpath.clear();

    if (m_artwork.empty())
        return false;

    // Step 1: Process artwork through VectorProcessor (kerf compensation + contour extraction)
    VectorProcessor vp;
    vp.set_kerf_width(m_kerf_width);
    std::vector<Polyline> cut_paths = vp.process(m_artwork);

    if (cut_paths.empty())
        return false;

    // Step 2: Optimize travel order
    std::vector<Polyline> optimized = TravelOptimizer::optimize(cut_paths, Point(0, 0));

    // Step 3: Generate toolpath segments for each pass
    for (int pass = 0; pass < m_passes; ++pass) {
        Point current_pos(0, 0);

        for (const auto& path : optimized) {
            if (path.empty())
                continue;

            // Add rapid move to the start of this cut path
            add_rapid_if_needed(current_pos, path.front());

            // Add the cutting segment
            m_toolpath.add_segment(LaserToolpathSegment(
                path,
                SegmentType::Cut,
                m_power,
                m_speed,
                pass
            ));

            current_pos = path.back();
        }
    }

    return !m_toolpath.empty();
}

} // namespace Laser
} // namespace Slic3r
