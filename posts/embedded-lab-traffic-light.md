# Embedded lab 1: a four-way traffic light as a state machine

The first experiment in my Embedded System lab was a traffic light for a junction of four roads. It is twelve LEDs and one Arduino Uno. The LEDs are the easy part. What I wanted from it was the habit of drawing the states first and writing the code second.

## The circuit

Each road has a red, a yellow and a green LED, and each LED sits in series with a 220 ohm resistor. They take digital pins 2 to 13, three pins per road:

- Road 1: pins 2, 3, 4
- Road 2: pins 5, 6, 7
- Road 3: pins 8, 9, 10
- Road 4: pins 11, 12, 13

I built it in Tinkercad first, ran the sketch there, and then wired the same circuit on a breadboard.

![Twelve LEDs with their resistors on the breadboard](posts/images/embedded-traffic-leds.jpg)

## Eight states and one timer

Every road has two states of its own, green for 5 seconds and yellow for 2. The other three roads stay red. That gives eight states, and a full cycle takes 28 seconds.

![State diagram: eight states in a ring, 5 seconds for each green and 2 for each yellow](posts/images/embedded-traffic-fsm.png)

There is no button and no sensor, so only time moves it forward. The output depends on the state and nothing else, which makes it a Moore machine.

The pins sit in three arrays, so one index picks a road and the loop body is written once:

```
int red[]    = {2, 5, 8, 11};
int yellow[] = {3, 6, 9, 12};
int green[]  = {4, 7, 10, 13};
```

For each road, the loop sets everything to red, turns that road green, waits, turns it yellow, waits, and puts it back to red.

## Result

The board ran the same sequence as the simulation. In the photo below it is in a green state: one green LED is lit, and the other three roads show red.

![The circuit running: one road green, three roads red](posts/images/embedded-traffic-board.jpg)

## What a real junction would need

Reading the sketch again, I can see two things I would not accept at a real crossing.

**There is no all-red gap.** When one road's yellow ends, the next road turns green almost immediately. A car that entered late on yellow is still in the junction at that point. A one-second state where all four roads are red would fix it, and it would take the machine from eight states to twelve.

**`delay()` blocks everything.** While the Uno waits five seconds it cannot read a button, so a pedestrian request or an emergency override has nowhere to go. Checking `millis()` against the time the state started would keep the loop free.

The full sketch is in [traffic-light.ino](https://github.com/Raavi29/raavi29.github.io/blob/main/posts/code/traffic-light.ino).

*Embedded System lab, Semester 3, DBS Global University. Experiment 1, September 2026. Arduino Uno R3 and Tinkercad Circuits.*
