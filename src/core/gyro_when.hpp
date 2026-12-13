#pragma once
// When the gyro may turn the camera by what the player is doing: aiming or not, first or third person
// (GyroAiming=, GyroNotAiming=, GyroFirstPerson=, GyroThirdPerson=; all on by default). No game access: unit-tested.

namespace gyro4all {

struct GyroWhen {
    bool aiming = true, not_aiming = true, first_person = true, third_person = true;
};

// person: 1 first, 3 third, 0 the engine can't tell (then only the aiming rule applies).
inline bool gyro_when_allows(const GyroWhen& w, bool aiming, int person) {
    return (aiming ? w.aiming : w.not_aiming) && (person == 1 ? w.first_person : person == 3 ? w.third_person : true);
}

}  // namespace gyro4all
