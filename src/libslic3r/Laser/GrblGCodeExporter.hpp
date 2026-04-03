#pragma once

#include "../libslic3r.h"
#include "LaserToolpath.hpp"
#include "GrblConstants.hpp"
#include <string>
#include <fstream>

namespace Slic3r {

class DynamicPrintConfig;

namespace Laser {

// Exports a LaserToolpath to GRBL-compatible G-code file
class GrblGCodeExporter {
public:
    GrblGCodeExporter() = default;

    // Export toolpath to a G-code file.
    // Config provides laser_power, laser_speed, laser_smax, laser_spindle_mode, etc.
    bool export_gcode(const LaserToolpath& toolpath,
                      const DynamicPrintConfig& config,
                      const std::string& filepath) const;

    // Export toolpath to a string (for preview/testing)
    std::string export_gcode_to_string(const LaserToolpath& toolpath,
                                        const DynamicPrintConfig& config) const;

private:
    // Compute integer S value from power percentage and Smax
    static int compute_s_value(float power_percent, int smax);

    // Format a G0 rapid move
    static std::string format_rapid(double x, double y);

    // Format a G1 cutting move with S power and F feed rate
    static std::string format_cut_move(double x, double y, int s_value, double feed_rate);

    // Write preamble (G21, G90, M3/M4 S0)
    void write_preamble(std::ostream& out, const DynamicPrintConfig& config) const;

    // Write postamble (M5, G0 X0 Y0)
    void write_postamble(std::ostream& out) const;

    // Write all toolpath segments
    void write_toolpath(std::ostream& out, const LaserToolpath& toolpath,
                        const DynamicPrintConfig& config) const;

    // Write job info comment header
    void write_header(std::ostream& out, const LaserToolpath& toolpath,
                      const DynamicPrintConfig& config) const;
};

} // namespace Laser
} // namespace Slic3r
