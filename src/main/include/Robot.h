// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Constants.h"
#include "subsystems/Intake.h"
#include "wpi/driverstation/Joystick.hpp"
#include "wpi/framework/TimedRobot.hpp"

// Scaffolding robot: hold the trigger to pull a piece in, hold button 2 to eject it. The grader does not use this
// class; it drives your Intake class directly.
class Robot : public wpi::TimedRobot {
 public:
  Robot() = default;

  void TeleopPeriodic() override;
  void DisabledInit() override;

 private:
  wpi::Joystick joystick_{constants::kJoystickPort};
  Intake intake_;
};
