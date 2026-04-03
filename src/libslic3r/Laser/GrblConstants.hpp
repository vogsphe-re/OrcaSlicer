#pragma once

// GRBL 1.1h protocol constants
namespace Slic3r {
namespace Laser {

// Serial communication
constexpr int    GRBL_BAUD_RATE         = 115200;
constexpr int    GRBL_RX_BUFFER_SIZE    = 128;
constexpr int    GRBL_MAX_LINE_LENGTH   = 80;

// Real-time commands (single byte, bypass serial buffer)
constexpr char   GRBL_CMD_STATUS        = '?';    // 0x3F - Request status report
constexpr char   GRBL_CMD_HOLD          = '!';    // 0x21 - Feed hold (pause)
constexpr char   GRBL_CMD_RESUME        = '~';    // 0x7E - Cycle start / resume
constexpr char   GRBL_CMD_RESET         = 0x18;   // Ctrl-X - Soft reset

// Extended real-time commands
constexpr unsigned char GRBL_CMD_SAFETY_DOOR      = 0x84;
constexpr unsigned char GRBL_CMD_JOG_CANCEL        = 0x85;
constexpr unsigned char GRBL_CMD_FEED_OVR_RESET    = 0x90;
constexpr unsigned char GRBL_CMD_FEED_OVR_PLUS10   = 0x91;
constexpr unsigned char GRBL_CMD_FEED_OVR_MINUS10  = 0x92;
constexpr unsigned char GRBL_CMD_SPINDLE_OVR_RESET = 0x99;
constexpr unsigned char GRBL_CMD_SPINDLE_OVR_PLUS10   = 0x9A;
constexpr unsigned char GRBL_CMD_SPINDLE_OVR_MINUS10  = 0x9B;
constexpr unsigned char GRBL_CMD_SPINDLE_STOP      = 0x9E;
constexpr unsigned char GRBL_CMD_COOLANT_FLOOD     = 0xA0;
constexpr unsigned char GRBL_CMD_COOLANT_MIST      = 0xA1;

// GRBL settings numbers
constexpr int    GRBL_SETTING_LASER_MODE = 32; // $32 - laser mode enable

// G-code coordinate precision
constexpr int    GRBL_COORD_PRECISION    = 3;  // decimal places for X/Y coordinates
constexpr int    GRBL_SPEED_PRECISION    = 0;  // decimal places for F feed rate (integer)

} // namespace Laser
} // namespace Slic3r
