#pragma once

#include "../libslic3r.h"
#include "../ExPolygon.hpp"
#include "../Polyline.hpp"
#include "../ClipperUtils.hpp"
#include "LaserToolpath.hpp"
#include <vector>

namespace Slic3r {
namespace Laser {

// Processes ExPolygons into vector cutting toolpath segments with kerf compensation
class VectorProcessor {
public:
    VectorProcessor() = default;

    // Set kerf width in mm. Contours will be offset inward by kerf/2.
    void set_kerf_width(double kerf_mm) { m_kerf_width = kerf_mm; }

    // Process ExPolygons into ordered cutting polylines.
    // Returns polylines ordered: inner contours (holes) first, then outer contours.
    // Each polyline is a closed loop (first point == last point).
    std::vector<Polyline> process(const ExPolygons& input) const;

private:
    double m_kerf_width = 0.0;

    // Apply kerf compensation to a single ExPolygon.
    // Returns compensated polygons (outer shrunk, holes expanded).
    ExPolygons apply_kerf(const ExPolygon& expoly) const;

    // Convert a closed Polygon to a Polyline (append first point to close)
    static Polyline polygon_to_closed_polyline(const Polygon& polygon);

    // Extract inner contours (holes) from ExPolygons
    static std::vector<Polyline> extract_holes(const ExPolygons& expolygons);

    // Extract outer contours from ExPolygons
    static std::vector<Polyline> extract_contours(const ExPolygons& expolygons);
};

} // namespace Laser
} // namespace Slic3r
