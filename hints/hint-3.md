Read only after you tried for 10 minutes.

Pseudo-code for Update. Plain steps, no secrets: tuning the speeds is your job.

1. Work out whether a piece is seen: the beam break reads false while a piece blocks it.
2. Start with 0 volts as the answer (a plain `double`).
3. If an eject is requested, the answer is a negative voltage for the eject speed. Stop here: eject wins.
4. Otherwise, if an intake is requested and no piece is seen, the answer is a positive voltage for the intake speed.
5. In every other case (nothing requested, or a piece already seen) the answer stays 0 volts.
6. Send the answer to the motor as a voltage, once, at the end of the method: `motor_.SetVoltage(wpi::units::volt_t{answer})`.

Then run the grade and read the tips. If the roller keeps pulling after the piece is held, check step 4: it must look at the beam break.
