Read only after you tried for 10 minutes.

# Hint 1: a nudge

Think of the intake as a small machine with four states: waiting, pulling, holding and ejecting.

What tells you that a piece has arrived? You have no encoder, only the beam break. What does `beam_.Get()` return while a piece blocks the beam: true or false? Check the data sheet and the class comment.

Once the piece has arrived, should the roller keep turning? Imagine the piece sitting against the end stop while the motor keeps pulling. What would that do to the motor?

And when nobody asked for anything, what should the roller do?

One more question: if both an intake and an eject are requested at once, which one should win, and why?
