// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "Robot.h"

void Robot::TeleopPeriodic() { intake_.Update(joystick_.GetTrigger(), joystick_.GetRawButton(2)); }

void Robot::DisabledInit() { intake_.Stop(); }

#ifndef RUNNING_WPILIB_TESTS
int main() {
  return wpi::StartRobot<Robot>();
}
#endif
