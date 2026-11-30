// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "subsystems/Intake.h"

#include "wpi/units/voltage.hpp"

void Intake::Update([[maybe_unused]] bool intakeRequested, [[maybe_unused]] bool ejectRequested) {
  // TODO(1) Read the beam break. The sensor is active low: beam_.Get() is false while a piece blocks
  //         it. Keep the answer in a bool such as pieceSeen so the rest of the code reads clearly.

  // TODO(2) While an intake is requested and no piece is seen yet, run the roller forward. Pick the
  //         volts from the roller speed you want: kKv times kIntakeSpeedRadPerSec is a good start.

  // TODO(3) As soon as the piece is seen, stop the roller and keep it stopped, so the piece is held
  //         and the roller does not push it against the end stop.

  // TODO(4) While an eject is requested, run the roller backwards (it wins over an intake request).
  //         With nothing requested the roller stays off. Send the result with motor_.SetVoltage(...).

  // Placeholder so the project compiles: commands 0 volts until you finish the last step.
  motor_.SetVoltage(wpi::units::volt_t{0.0});
}

void Intake::Stop() { motor_.SetThrottle(0.0); }
