// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

// Ports and the numbers you tune. The physical intake (motor, roller, piece, beam break) is simulated by the grader,
// not by this project; its data sheet is in README.md. The roller speed is in radians per second of the roller
// itself, and positive volts pull a piece in. Plain doubles: seconds, volts, radians.
namespace constants {

inline constexpr int kMotorPort = 0;
inline constexpr int kBeamChannel = 0;
inline constexpr int kJoystickPort = 0;

// Published feedforward numbers (they match the data sheet in README.md). A roller has no gravity and no friction
// term, so only kV and kA are not zero.
inline constexpr double kKs = 0.0;     // volts (V)
inline constexpr double kKg = 0.0;     // volts (V)
inline constexpr double kKv = 0.154;   // volts per radian per second (V/(rad/s))
inline constexpr double kKa = 0.0124;  // volts per radian per second squared (V/(rad/s^2))

// Numbers you are expected to tune.
inline constexpr double kIntakeSpeedRadPerSec = 40.0;  // rad/s: roller speed while pulling a piece in
inline constexpr double kEjectSpeedRadPerSec = 40.0;   // rad/s: roller speed (backwards) while ejecting

}  // namespace constants
