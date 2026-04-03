#include "VectorProcessor.hpp"

namespace Slic3r {
namespace Laser {

Polyline VectorProcessor::polygon_to_closed_polyline(const Polygon& polygon)
{
    Polyline pl;
    if (polygon.points.empty())
        return pl;
    pl.points = polygon.points;
    // Close the loop: append the first point at the end
    pl.points.push_back(polygon.points.front());
    return pl;
}

ExPolygons VectorProcessor::apply_kerf(const ExPolygon& expoly) const
{
    if (m_kerf_width <= 0.0)
        return { expoly };

    // Offset inward by half kerf width to compensate for material removed by laser
    double offset_value = -scale_(m_kerf_width / 2.0);
    return offset_ex(expoly, float(offset_value));
}

std::vector<Polyline> VectorProcessor::extract_holes(const ExPolygons& expolygons)
{
    std::vector<Polyline> result;
    for (const auto& expoly : expolygons) {
        for (const auto& hole : expoly.holes) {
            result.push_back(polygon_to_closed_polyline(hole));
        }
    }
    return result;
}

std::vector<Polyline> VectorProcessor::extract_contours(const ExPolygons& expolygons)
{
    std::vector<Polyline> result;
    for (const auto& expoly : expolygons) {
        result.push_back(polygon_to_closed_polyline(expoly.contour));
    }
    return result;
}

std::vector<Polyline> VectorProcessor::process(const ExPolygons& input) const
{
    // Apply kerf compensation to all input ExPolygons
    ExPolygons compensated;
    for (const auto& expoly : input) {
        ExPolygons kerf_result = apply_kerf(expoly);
        append(compensated, kerf_result);
    }

    // Extract paths with inner-before-outer ordering:
    // Cut holes first (so material doesn't shift), then outer contours.
    std::vector<Polyline> result;

    // 1. Inner contours (holes) first
    std::vector<Polyline> holes = extract_holes(compensated);
    append(result, std::move(holes));

    // 2. Outer contours
    std::vector<Polyline> contours = extract_contours(compensated);
    append(result, std::move(contours));

    return result;
}

} // namespace Laser
} // namespace Slic3r
