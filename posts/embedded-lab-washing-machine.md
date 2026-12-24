# Embedded lab 2: a washing machine controller with one button

The second experiment was a washing machine controller on an Arduino Uno. It washes, rinses and spins in order, and the time for each step depends on the mode. The user gets one push button for everything.

## One button, two jobs

A short press moves to the next mode. Holding the button for 1.5 seconds confirms the mode, and the cycle starts when it is let go.

- Quick Wash: 5 s wash, 3 s rinse, 3 s spin
- Normal Wash: 8 s wash, 5 s rinse, 5 s spin
- Heavy Wash: 12 s wash, 6 s rinse, 6 s spin

These are seconds and not minutes because the point was the sequence, not clean clothes.

![State diagram: idle, washing, rinsing, spinning, cycle complete](posts/images/embedded-washing-fsm.png)

The idle state reacts to an input, and every state after it runs on a timer. So the machine is a mix: Mealy while it waits for the user, Moore once it is running.

## Why the motor needs a relay

An Arduino pin cannot supply the current a motor draws. A motor can also push a voltage spike back into the circuit when it switches off. So the motor runs from its own pair of 18650 cells, and pin 8 only tells a relay module when to close that circuit.

![The motor, its battery holder and the relay module, wired to the Uno](posts/images/embedded-washing-relay.jpg)

Two green LEDs mark washing and rinsing, and a red one marks spinning. The button is on pin 2 with the internal pull-up, so it reads LOW when pressed.

![The bench partway through wiring, before the button and LED wires went into the Uno](posts/images/embedded-washing-wiring.jpg)

## Result

My lab record has all three modes completing in their set times: 11, 18 and 24 seconds. After the spin, the motor stops, all three LEDs blink three times, and the controller goes back to idle.

## What I would fix

**The debounce is in the wrong place.** A push button does not close cleanly. Its contacts bounce for a few milliseconds. My sketch waits 30 ms after a release, but it does nothing about bounce at the start of a press. A bouncy press can be read as a release, count once, and then count again when the finger lifts, so the machine skips a mode. The fix is to accept a change only after the pin has held steady for about 20 ms.

**There is no way to stop it.** The cycle runs on `delay()`, so the button is ignored until the cycle ends. For an LED demo that is fine. For anything with a spinning drum it is a safety fault. The stop input should be able to cut the motor in any state.

The full sketch is in [washing-machine.ino](https://github.com/Raavi29/raavi29.github.io/blob/main/posts/code/washing-machine.ino).

*Embedded System lab, Semester 3, DBS Global University. Experiment 2, September 2026. Arduino Uno, SRD-05VDC relay module, DC gear motor.*
