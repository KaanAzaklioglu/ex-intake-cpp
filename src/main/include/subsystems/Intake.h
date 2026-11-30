// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Constants.h"
#include "wpi/drivers/motor/PWMSparkMax.hpp"
#include "wpi/hardware/discrete/DigitalInput.hpp"

// Intake subsystem. Your job: fill in the four TODO markers (all in Intake.cpp) so the roller pulls a piece in, stops
// when the beam break sees it, holds it, and ejects it on request. There is no encoder: the beam break is your only
// sensor. Positive volts pull a piece in and negative volts push it out. Run ./gradlew test for a quick check and
// ./gradlew grade for a score.
class Intake {
 public:
  Intake() = default;

  // Run the logic for one 20 ms step. The grader calls this every step with the two requests:
  // intakeRequested is true while the driver wants a piece pulled in, ejectRequested while the driver wants the held
  // piece pushed out.
  void Update(bool intakeRequested, bool ejectRequested);

  // Stop the motor output.
  void Stop();

 private:
  // Hardware lives in members: the destructor of each one frees its port when the Intake is destroyed (nothing for
  // you to write), so the grader can build a fresh Intake for every scenario.
  wpi::DigitalInput beam_{constants::kBeamChannel};
  wpi::PWMSparkMax motor_{constants::kMotorPort};
};
