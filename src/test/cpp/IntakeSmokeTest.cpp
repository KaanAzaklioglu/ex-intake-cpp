// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include <cmath>
#include <memory>

#include <catch2/catch_test_macros.hpp>

#include "Constants.h"
#include "Robot.h"
#include "subsystems/Intake.h"
#include "wpi/simulation/PWMMotorControllerSim.hpp"

// Visible smoke tests. They are a quick check before you ask for a score: the robot builds, the hardware is released
// when the Intake is destroyed, the roller is quiet with nothing requested, and an eject request turns it backwards.

TEST_CASE("robot constructs and is destroyed", "[smoke]") {
  auto robot = std::make_unique<Robot>();
  REQUIRE(robot != nullptr);
  robot.reset();
  SUCCEED();
}

TEST_CASE("construct, destroy, construct again", "[smoke]") {
  // If the Intake keeps the motor or the beam break outside the class (a raw handle that is never freed), the
  // second construction fails because the port is still in use.
  auto first = std::make_unique<Intake>();
  first.reset();
  INFO("Building a second Intake failed: keep the motor and the beam break as members so they are freed with it.");
  std::unique_ptr<Intake> second;
  REQUIRE_NOTHROW(second = std::make_unique<Intake>());
}

TEST_CASE("roller is quiet when nothing is requested", "[smoke]") {
  Intake intake;
  intake.Update(false, false);
  const double throttle = wpi::sim::PWMMotorControllerSim(constants::kMotorPort).GetThrottle();
  INFO("With nothing requested the roller must not be driven.");
  REQUIRE(std::fabs(throttle) < 1e-9);
}

TEST_CASE("eject runs the roller backwards", "[smoke]") {
  Intake intake;
  intake.Update(false, true);
  const double throttle = wpi::sim::PWMMotorControllerSim(constants::kMotorPort).GetThrottle();
  INFO("TODO 4: an eject request does not turn the roller backwards yet. Add the logic and send the result with "
       "motor_.SetVoltage(...).");
  REQUIRE(throttle < 0.0);
}
