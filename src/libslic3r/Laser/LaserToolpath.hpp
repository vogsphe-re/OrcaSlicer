#pragma once

#include "../libslic3r.h"
#include "../Polyline.hpp"
#include "../Point.hpp"
#include <vector>
#include <string>

namespace Slic3r {
namespace Laser {

// Type of laser operation for a toolpath segment
enum class SegmentType {
    Rapid,          // G0 travel move (laser off)
    Cut,            // G1 vector cut (through-cut)
    VectorEngrave,  // G1 vector engrave (score/mark)
    RasterEngrave,  // G1 raster scanline
};

// A single laser toolpath segment: a polyline with associated laser parameters
struct LaserToolpathSegment {
    Polyline    polyline;       // The path geometry
    SegmentType type;           // Operation type
    float       power;          // Laser power 0-100%
    float       speed;          // Feed rate mm/min
    int         pass;           // Pass number (0-indexed)

    LaserToolpathSegment() : type(SegmentType::Rapid), power(0.f), speed(0.f), pass(0) {}

    LaserToolpathSegment(Polyline pl, SegmentType t, float pwr, float spd, int p = 0)
        : polyline(std::move(pl)), type(t), power(pwr), speed(spd), pass(p) {}

    // Length of this segment's polyline in mm
    double length_mm() const { return unscale<double>(polyline.length()); }

    // Start point in unscaled mm
    Vec2d start_point_mm() const {
        return polyline.empty() ? Vec2d::Zero() : unscale(polyline.front());
    }

    // End point in unscaled mm
    Vec2d end_point_mm() const {
        return polyline.empty() ? Vec2d::Zero() : unscale(polyline.back());
    }
};

// A complete laser toolpath: ordered collection of segments for one job
class LaserToolpath {
public:
    LaserToolpath() = default;

    void add_segment(LaserToolpathSegment segment) {
        m_segments.push_back(std::move(segment));
    }

    void add_rapid(const Point& from, const Point& to) {
        Polyline pl;
        pl.append(from);
        pl.append(to);
        m_segments.emplace_back(std::move(pl), SegmentType::Rapid, 0.f, 0.f, 0);
    }

    const std::vector<LaserToolpathSegment>& segments() const { return m_segments; }
    std::vector<LaserToolpathSegment>&       segments()       { return m_segments; }

    bool   empty() const { return m_segments.empty(); }
    size_t size()  const { return m_segments.size(); }
    void   clear()       { m_segments.clear(); }

    // Total distance of cutting/engraving moves (mm)
    double total_cut_distance_mm() const {
        double dist = 0;
        for (const auto& seg : m_segments)
            if (seg.type != SegmentType::Rapid)
                dist += seg.length_mm();
        return dist;
    }

    // Total distance of rapid/travel moves (mm)
    double total_rapid_distance_mm() const {
        double dist = 0;
        for (const auto& seg : m_segments)
            if (seg.type == SegmentType::Rapid)
                dist += seg.length_mm();
        return dist;
    }

    // Estimated job time in seconds (does not account for acceleration)
    double estimated_time_seconds(double rapid_speed_mm_per_min = 5000.0) const {
        double time = 0;
        for (const auto& seg : m_segments) {
            double len = seg.length_mm();
            double spd = (seg.type == SegmentType::Rapid) ? rapid_speed_mm_per_min : seg.speed;
            if (spd > 0)
                time += (len / spd) * 60.0; // Convert mm/min to seconds
        }
        return time;
    }

private:
    std::vector<LaserToolpathSegment> m_segments;
};

} // namespace Laser
} // namespace Slic3r
