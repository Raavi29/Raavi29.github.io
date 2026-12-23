# Testing a secure element against its datasheet: TROPIC01

A secure element is a chip that makes a promise: it holds cryptographic keys and runs cryptographic operations, and even someone with the chip in their hand and a lab full of equipment should not be able to pull the keys out. TROPIC01, from the Czech company Tropic Square, is one of these. Over my internship at the de.ci.phe.red Lab, IIT Bhilai, under Dr. Dhiman Saha (June–August 2026), I spent the software phase doing one thing: taking the datasheet's promises one by one and checking them against the real hardware.

This note is the investigator's version of that work. It is not a break of the chip. Most of what I found is the chip behaving exactly as documented, which is its own kind of result, plus a cluster of findings that are really about the tooling and the devkit around the chip rather than the secure element itself.

The report covers the software phase only, as of 27 June 2026: 62 findings logged against 30 pieces of evidence. The hardware side-channel phase had not started at that point.

## What the device actually is

TROPIC01 is the secure element. It has a RISC-V application core and a dedicated coprocessor called SPECT for elliptic-curve work (Ed25519, X25519, P-256). On top of that it provides a hardware true random number generator, AES-256-GCM, SHA-256, HMAC, on-chip key storage, monotonic counters, PIN-protected operations, and a key-erasure mechanism called Mac-and-Destroy.

The unit I had was a USB devkit, revision TS1302. The important structural point is that the chip is not alone on the board. An STM32U535 microcontroller sits between the USB port and the secure element, and its only job is to translate USB into SPI. It has no security role. That gap between "the thing on the USB bus" and "the thing that holds the keys" turned out to matter.

The communication chain is worth drawing out, because the attack surface follows it:

```
Laptop (Ubuntu)
   |  USB-C  ->  /dev/ttyACM0   (CDC ACM, ASCII hex over serial, 115200 baud)
STM32U535 bridge   (parses ASCII, drives SPI)
   |  SPI  (MOSI / MISO / SCK / CS)
TROPIC01   (RISC-V core + SPECT coprocessor)
```

## Phase 1 and 2: who is this chip, really

The first surprise is on the USB descriptor. The device reports vendor ID `0x0483`, which belongs to **STMicroelectronics**, not Tropic Square. The strings "TropicSquare" and "SPI interface" are set in the STM32 firmware, so a forensic tool that goes looking for the device by Tropic Square's vendor ID finds nothing. The chip's real identity lives one layer down from where USB tools look.

A few more things readable before any authentication at all:

- The silicon revision field reads `0x41434142`. Decode that byte by byte as ASCII and it spells **ACAB**. The field is fixed at manufacture and far too specific to be an accident. It is returned on the first command you send to the chip, no login required.
- The factory provisioning data was all zeros and both firmware update banks were empty, which told me this was an untouched development sample running original factory firmware. Every observation after that is of a clean baseline, which matters for chain of custody.
- There are three independent firmware versions on one board: the STM32 bridge, the TROPIC01 application core, and the SPECT coprocessor. Three codebases, three update surfaces.

The most useful early finding was about the bridge protocol. It is plain ASCII hex over a serial line, one SPI transaction per line. The vendor SDK is a convenience layer on top of that; any serial terminal can drive the chip directly. That means the SDK is not a security boundary, and it is also the reason the whole analysis can be scripted cheaply.

## Phase 3: Mac-and-Destroy, read as evidence handling

The finding I kept coming back to is Mac-and-Destroy. It is the chip's answer to PIN brute-forcing, and it has a property that is unusual to think about as a forensic examiner.

The mechanism works like this. A master secret is generated from the hardware TRNG. Each wrong PIN attempt permanently destroys one NVM key slot. Enter the correct PIN while slots remain and the final key is recovered intact; run out of slots and the key is gone for good. I ran the full lifecycle on hardware: master secret from the TRNG, eleven wrong PIN attempts, each one destroying a slot, then the correct PIN on the twelfth attempt recovering the key.

Four things held up under testing. Wrong PINs really do destroy slots and return zeros, and the destruction cannot be reversed. The key survives partial destruction as long as the correct PIN arrives within the threshold. The TRNG is genuinely non-deterministic — the master secret differed on every run. And the key came back bit-for-bit identical across the store, partial-destroy and recover cycle.

The investigator's reading: **on this chip, brute-forcing a PIN is the same act as permanently destroying evidence.** An examiner who seizes one of these and starts guessing is not just failing to get in, they are burning the key slots one by one. That is a property you want to know about before you touch the device, not after.

## Firmware and the limits of software

I read the public source for the STM32 bridge in full, then decompiled five of its functions in Ghidra to check the binary against the source. The Ghidra output matched the source exactly, with no obfuscation and no hidden steps in the SPI transaction path — a clean result that says the published source is faithful to what actually ships.

The timing work set the boundary for the whole software phase. I timed the chip's operations from the host: cold start around 14 ms, warm runs 1–4 ms. But that noise is all Linux scheduler, USB polling and the VM — millisecond-scale. The chip's actual crypto finishes in microseconds, three orders of magnitude below what host timing can resolve. So software timing tells you nothing about the chip's internal operations. For that you need real power analysis with a ChipWhisperer, which is the hardware phase. The lab has a ChipWhisperer Husky and a PhyWhisperer USB waiting for it.

## The conformance suite: separating the chip from its tools

The last piece was a conformance test suite I built and delivered to the lab. The canonical run scored 31 pass and 6 fail across TRNG, ECC, memory and sequencing tests.

What made the failures interesting is that **almost none of them were the chip's fault.** Working through all six:

- The tool rejected one-byte TRNG requests with a "use 1–255" error while actually enforcing a 2–255 floor. A tool bug; the request never reached the chip.
- A session-management bug in the SDK dropped sessions non-deterministically during multi-frame operations. Same input, different result across runs — the SDK, not the chip.
- The tool reported inconsistent exit codes, exiting 0 on some genuine failures. That alone caused several tests to be scored as failures when the chip had actually responded correctly.
- One genuine chip behaviour: its user memory is write-once per erase cycle, and it correctly refused an overwrite and preserved the original data.
- Feeding an oversized file segfaulted the tool entirely.

The lesson is one I will carry into every hardware audit: a failing test is a claim about the whole stack, not about the chip. Most of what looked like the secure element misbehaving was the host-side tooling being fragile. Writing the findings so they pointed at the right layer was most of the value.

## Where it stands

The software analysis is complete. After that report I connected the lab's ChipWhisperer Husky and PhyWhisperer-USB and began the environment checks for the hardware phase. I have captured no power traces from TROPIC01, so there is no side-channel result to report. My first attempts at power traces were on a training board, and I wrote about [what went wrong there](/post.html?p=power-analysis-and-rowhammer-practice). The code and the full report belong to the lab, so there is no finding-by-finding dump or public repository here. What I can share is the shape of the work: take a chip that makes specific promises, check each one against the hardware, and be careful about which layer a surprise actually lives in.
