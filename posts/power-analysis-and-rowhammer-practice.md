# Practice work: power traces on a ChipWhisperer Nano and Rowhammer in simulation

Two exercises from my time at IIT Bhilai in 2026. Neither one is a successful attack on a real device. The first got as far as a power trace that I could not trust, and working out why taught me more than a clean result would have.

## ChipWhisperer Nano

### The idea

A chip uses slightly different amounts of power depending on the data it handles. Record the power while it encrypts, repeat with many known inputs, and the recordings can be compared with a guess for each byte of the key. The correct guess fits better than the other 255. The [demo on my homepage](/#demo) simulates this.

The ChipWhisperer Nano is a small training board with both halves on it: a target chip that runs AES, and the circuit that measures its power. I worked on it over two days, 12 and 13 July 2026, in a Jupyter notebook on Ubuntu.

### Day one: getting it to connect

Linux saw the board straight away. Python did not.

![lsusb listing the board as NewAE Technology ChipWhisperer Nano, ID 2b3e:ace0](posts/images/cwnano-lsusb.png)

I added a udev rule for the vendor ID so that my user could open the device, and still got "Could not find ChipWhisperer. Is it connected?" more than once before it opened. Then parts of my code failed because they were written for a different board. The Nano's object has no `get_id` and no `clk` setting, and examples for the bigger ChipWhisperers assume both.

### Day two: a trace that proves nothing

Captures started with USB errors. Then the notebook drew a trace, but the chip failed to acknowledge the key I sent it, which suggested that it was not running the AES program at all.

So I went looking for that program. The compiled firmware was not on my machine, although the compiler was. I downloaded the source, but the build command failed. I tried to program the chip anyway. The tool found the chip, sent the erase command, and then stopped because the firmware file did not exist.

After that I ran the capture again and got a trace: 5,000 samples, about 667 microseconds at 7.5 MHz.

![Lower part of the captured power trace, 5,000 samples](posts/images/cwnano-trace.png)

It looks like a result. The next check says that it is not one. I sent the chip a plaintext, read back its answer, and compared that with AES calculated on the computer.

![The check: the chip's output does not match the expected AES output, and the next read returns nothing](posts/images/cwnano-match-false.png)

The first answer did not match. The second read returned nothing. The board was measuring power, but nothing showed that the chip was running AES with my key, and it may have had no working program on it. A trace of an unknown operation cannot be used to recover a key.

### What I would do in order next time

1. Build the target firmware and confirm that the file exists.
2. Program the chip and verify it.
3. Send one known plaintext and check the answer against AES on the computer.
4. Only then capture traces.

I did step 4 before step 3. A picture of a waveform is convincing, and that is the danger. The same rule holds for forensic tools: check the tool on a known input before believing what it says about an unknown one.

I have not recovered a key from hardware, and I have not captured power traces on TROPIC01. Both are still ahead of me.

## Rowhammer in simulation

DRAM stores each bit as charge in a tiny cell, arranged in rows, and refreshes it many times a second. Opening one row again and again disturbs the rows next to it. If that happens often enough between two refreshes, a bit in a neighbouring row can flip, although no program wrote to it.

This matters because memory protection assumes that a program changes only the memory it owns. In 2015 Google's Project Zero showed that such flips could be used to gain kernel privileges on Linux.

I implemented the attack in a simulated environment, using university course labs and simulators. A simulation shows the logic: which rows to hammer, and why the refresh interval matters. It does not show that a particular memory module is vulnerable, because that depends on the physical chip, its layout and its built-in defences. I have not flipped a bit in real DRAM.

## What connects them

Both attacks go under the software. The code can be correct and the chip still leaks through its power use, or changes a bit that nobody wrote. That is why I want to work on hardware, and it is why "the program is correct" is not enough for me as an answer.

*Updated 23 December 2026.*
