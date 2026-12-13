#pragma once
// The player camera's values that need no game access (unit-tested).
#include <cmath>
#include <cstdint>
#include <numbers>
#include <string>

namespace gyro4all::illusion {

// The player camera's modes, in the order of /config/gameCamera/playerCamera.xml: Stay, StayAim, Run, RunAim, Crouch,
// CrouchAim, CrouchRun, CrouchRunAim, Sprint, ZoomStay, ZoomRun, ZoomCrouch, ZoomCrouchRun, Fight, Climb. The aiming
// ones zoom: their FOV is not the unzoomed reference.
inline bool is_aim_mode(uint32_t mode) { return mode <= 12 && (mode >= 9 || (mode < 8 && (mode & 1))); }

// The modes whose settled FOV is the unzoomed reference: not the aiming ones, and not Sprint, which widens the FOV
// while running (seen: 96.5 against 80.7 horizontal).
inline bool is_reference_mode(uint32_t mode) { return !is_aim_mode(mode) && mode != 8; }

// The player's weapon by the name its inventory item keeps (32 bytes from the item's +4, e.g. "Colt 1911",
// "Remington 870"; seen in game). Empty hands are "Prazdne ruce" (Czech): "Fists". Empty: not a printable name.
// The name GyroOffWeapons= uses.
inline std::string weapon_name(const char (&raw)[32]) {
    std::string name;
    for (char c : raw) {
        if (!c) break;
        if (c < 0x20 || c > 0x7e) return {};
        name += c;
    }
    return name == "Prazdne ruce" ? "Fists" : name;
}

// An angle in radians to [-pi, pi], as the game keeps its yaw.
inline float wrap_pi(float radians) {
    const float pi = std::numbers::pi_v<float>;
    return radians > pi || radians < -pi ? radians - 2 * pi * std::round(radians / (2 * pi)) : radians;
}

}  // namespace gyro4all::illusion
