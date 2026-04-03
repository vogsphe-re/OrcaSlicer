#pragma once

#include "../libslic3r.h"
#include "../ExPolygon.hpp"
#include "LaserToolpath.hpp"
#include "VectorProcessor.hpp"
#include "TravelOptimizer.hpp"
#include <vector>

namespace Slic3r {
namespace Laser {

// Orchestrates the laser toolpath generation from input geometry to final ordered paths
class LaserJob {
public:
    LaserJob() = default;

    // Set input artwork as ExPolygons (from SVG import)
    void set_artwork(const ExPolygons& shapes) { m_artwork = shapes; }

    // Set cutting parameters
    void set_power(float power_percent) { m_power = power_percent; }
    void set_speed(float speed_mm_per_min) { m_speed = speed_mm_per_min; }
    void set_passes(int passes) { m_passes = passes; }
    void set_kerf_width(double kerf_mm) { m_kerf_width = kerf_mm; }

    // Compute vector cutting toolpaths from the artwork
    // Returns true on success
    bool compute_cut_toolpaths();

    // Get the computed toolpath
    const LaserToolpath& toolpath() const { return m_toolpath; }
    LaserToolpath&       toolpath()       { return m_toolpath; }

    bool has_toolpath() const { return !m_toolpath.empty(); }

private:
    ExPolygons     m_artwork;
    LaserToolpath  m_toolpath;

    float  m_power      = 80.f;     // Laser power 0-100%
    float  m_speed      = 1000.f;   // Feed rate mm/min
    int    m_passes     = 1;        // Number of passes
    double m_kerf_width = 0.1;      // Kerf width mm

    // Add rapid move from current position to target if they differ
    void add_rapid_if_needed(const Point& current, const Point& target);
};

} // namespace Laser
} // namespace Slic3r
