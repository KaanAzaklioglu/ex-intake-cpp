# Intake (C++)

Intake CAD: Codeblvd Intake (self-made), CC BY 4.0 (creativecommons.org/licenses/by/4.0/)

## Goal

Make a simulated roller intake pull a game piece in, stop the moment a beam break sees it, hold it, and push it out when asked. You write the logic in `Intake::Update`; a hidden grader drives it through several situations and gives you a score out of 100.

This exercise is about sequencing and sensors. The piece is a scripted object that the roller pulls in and pushes out by its surface speed. It is not contact physics: there is no squish, no slip and no wedging, only a piece, a roller and a beam break. A real intake is messier (see the last section).

## The real game

The replay CAD is a two-roller intake from FRC 2024 CRESCENDO. The piece is a Note: an orange foam ring, 14 in across and 2 in thick. It waits on the pickup tray, and the two rollers pull it in between them. The rollers turn in opposite directions, like the two gears on the far side. The red line across the path is the beam break.

| Named state | What you see on the CAD |
| ----------- | ----------------------- |
| Note at the mouth | the ring sits on the tray |
| Beam blocked | the front edge of the ring cuts the red line, 0.30 m in |
| Note stowed | the ring is inside the frame, between the deck and the cover |

## What is in this project

| Path | What it is |
| ---- | ---------- |
| `src/main/include/subsystems/Intake.h` | The class declaration. The motor and the beam break are members, so the destructor frees them for you. |
| `src/main/cpp/subsystems/Intake.cpp` | The class you finish. Four numbered `TODO` markers in `Update`. |
| `src/main/include/Constants.h` | Ports, the published feedforward numbers, and the numbers you tune. |
| `src/main/include/Robot.h`, `src/main/cpp/Robot.cpp` | Scaffolding robot (trigger pulls in, button 2 ejects). The grader does not use it. |
| `src/test/cpp/IntakeSmokeTest.cpp` | Four quick checks (Catch2) you can run any time. |
| `hints/` | Three hints, from a small nudge to a near-solution. |
| `CREDITS.md` | Where the CAD and the code come from. |

There is no physics model in this project. The simulated mechanism lives in the grader, so your code only talks to
motors and sensors, like on a real robot.

## Data sheet

| Item | Value |
| ---- | ----- |
| Motor | one NEO 550 |
| Gearing | 15 to 1 |
| Roller inertia | 0.015 kg m^2 |
| Roller radius | 0.025 m |
| Path length | 0.45 m from the mouth to the end stop |
| Beam break | 0.30 m from the mouth, active low (reads false while a piece blocks it) |
| Piece moves in | while the roller surface moves in faster than 0.30 m/s |
| Piece moves out | while the roller surface moves out faster than 0.30 m/s |
| Feedforward | kS 0, kG 0, kV 0.154, kA 0.0124 |
| Loop time | 20 ms |
| Motor | PWM channel 0 |
| Beam break | DIO channel 0 |

Positive volts pull a piece in. `Update(intakeRequested, ejectRequested)` is called every step with what the driver is asking for. There is no encoder: the beam break is your only sensor.

## What is scored

Each item below is worth part of the 100 points. The grader tells you what it measured, never the limits it compares against.

- Pulls a requested piece in until the beam break sees it.
- Stops the roller quickly once the beam break sees the piece.
- Keeps the piece: nothing leaves without an eject request.
- Ejects a held piece quickly when asked.
- Stays quiet when nothing is requested.
- Does not keep pushing the piece against the end stop.
- Still pulls the piece in when the piece comes late or the battery is weak.

A score of 85 or more out of 100 is a green. If the piece is never pulled in, the other checks are not scored, so start there.

## How to run it

1. `./gradlew test` builds your code and runs the four smoke tests (release build only). On the starter exactly one is red and its message names the step to do next. Make that one green first. The very first C++ build downloads about 140 MB of WPILib files, so give it a minute.
2. `./gradlew grade` downloads the grader (once), runs your `Intake` through the scenarios and prints a score table with a short tip for every check that lost points. Run it as often as you like. Type the whole word `grade`: a shortened name such as `gr` is refused with a message.

The C++ grader is built for Linux: x86_64 (Codespaces and x86_64 dev containers) and, when the template lists it, arm64 (an arm64 Linux dev container, for example one built on an Apple-silicon Mac; the starter picks the right grader by itself). On any other kind of computer `./gradlew grade` stops with a message that says so.

The grade also writes two files under `build/codeblvd/`:

- `score.json`: the table in machine-readable form.
- `trace.json`: the recorded run of the practice scenario (roller speed, piece position, beam, voltage, current over time). The Codeblvd viewer plays it back (see "See your run" below).

A line per grade is added to `.codeblvd/history.jsonl` in this project so you can see your own progress. It stays on your computer.

## See your run

1. `./gradlew grade` writes `build/codeblvd/trace.json`.
2. Get the file. On your own computer it is already in the project folder. In a Codespace, open `build/codeblvd`,
   right-click `trace.json` in the Explorer and choose Download. If you do not see Download, open the file, copy all
   its text and use the paste box in step 3.
3. Open the Codeblvd site, open the Intake page and choose "Watch a run on the real CAD". Then choose the file or
   drop it on the page, or open "Paste the file text" and paste it.
4. The score shown there comes from your file and is not verified. The real score is the one `./gradlew grade` prints
   and `score.json` holds.

## Hints

Try on your own for ten minutes first. Then open `hints/hint-1.md`. Still stuck? `hint-2.md`, then `hint-3.md`.

## A simplified model

This is a simplified simulation. A real intake also has contact: a game piece squishes, slips, wedges and gets pulled in at an angle. Beam breaks can flicker and need a short debounce, and rollers need current limits. None of that is modelled here, so passing this exercise does not make an intake ready for a robot.
