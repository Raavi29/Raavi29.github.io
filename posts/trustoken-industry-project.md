# TrusToken: when the key never actually leaves the device (except it does)

A hardware security token is sold on one sentence: the cryptographic key never leaves the device. Your laptop can ask the token to encrypt or sign, but even malware with full run of the machine cannot copy the key out, because the key only ever exists inside the chip. That promise is why these tokens sit under two-factor login, code signing, document signing and government digital-identity systems.

TrusToken is a USB security token from C-DAC (the Centre for Development of Advanced Computing), an Indian government R&D organisation, positioned for public-sector and enterprise use. Over my internship at the de.ci.phe.red Lab, IIT Bhilai, under Dr. Dhiman Saha (summer 2026), I did a security analysis of it. My job had three parts: replicate the attacks from an earlier B.Tech Honours thesis on the same device, extend the analysis with new work, and write it all up for both an academic audience and an engineering handoff to the vendor.

This note describes the shape of the project and the one finding that organises everything else. It deliberately does not include step-by-step reproduction, exact offsets, or the live command traces. The findings concern a deployed government token that has not been patched, and the right order is private disclosure to C-DAC before any public detail. The methodology and the architectural lesson are what belong in public.

## The one question that decides everything

Every other finding follows from a single architectural fact, so it is worth stating plainly.

A real hardware security module does the cryptography *inside* the device. You hand it plaintext, it hands you ciphertext, and the key never crosses the boundary into your computer's memory. That is the entire point of the hardware.

TrusToken's host-side library does the AES encryption **on the host CPU**, using a bundled software crypto library, not on the dongle. The dongle is used for PIN checking and challenge generation; the actual symmetric cryptography happens in your computer's memory. Which means the AES key *has* to be present in the host process's address space at the moment of encryption, because that is where the software needs to read it from.

Once you see that, the promise is already broken in principle. The key does leave the device, every single time it is used. Everything else in the analysis is working out exactly how exposed that makes it.

## Replication, then extension

The earlier thesis had identified two of these: the key being recoverable from host memory, and the user PIN crossing the USB bus in a form that can be captured. The first half of my project was confirming both on the lab hardware with my own evidence — disassembly on one side, direct protocol capture on the other — rather than taking the thesis's word for it. Both replicated.

Replication is unglamorous and it is most of real security work. A claim in a thesis is a hypothesis until you reproduce it on the hardware in front of you, with your own tooling, and can say precisely which layer the behaviour lives in. Doing that also turned up two small corrections to the original thesis's protocol details — the kind of thing that only shows up when you actually run the commands instead of reading about them.

The second half was new ground. The findings there fell into a few buckets:

- **Confirmed new weaknesses** in how the host-side cryptography was configured, which compound the central flaw above — an attacker who already has the ciphertexts can learn things about the plaintexts without decrypting anything.
- **A genuinely positive result.** I tested whether the PIN check leaks timing information, the classic one-byte-at-a-time attack. It does not — the verification is constant-time at the protocol layer. That is better than many commercial tokens manage, and reporting the things a device gets *right* is as much a part of an honest audit as reporting what it gets wrong.
- **Conditional findings** that depend on how the host is configured — one memory-reading attack is blocked by default on a modern Ubuntu host but fires on more permissive systems, and I documented exactly which conditions flip it.
- **Behaviour findings** about the token's PIN retry counter and how the library reports error states, which are more about availability and operator experience than secrecy.
- **Fresh-token live work**, including a finding that the newer firmware refuses to expose the vulnerable mechanism at all — so the chained attack does not work on it, though the static findings still hold for older firmware in the field.

## The one that taught me the most

Partway through the live phase, a device I thought I was attacking turned out to be a completely different chip — a flash-programmer kit that happens to enumerate over USB as a smartcard reader, sitting on the same USB port the token had been on. For a stretch I had been running tests against the wrong device.

The fix was procedural, not clever: I added a check for the exact USB vendor and product ID to the start of every live script, so that nothing runs unless the real token is present. But the lesson stuck harder than any of the crypto findings. In hardware work, "the device responded" is not the same as "*your* device responded," and evidence attributed to the wrong target is worse than no evidence. Chain of custody is not paperwork, it is a guard at the top of every script.

## Where it stands

The project produced a consolidated report and a presentation, both delivered to the lab, and Dr. Saha invited me to keep working on it after the internship. The headline recommendation to the vendor is the obvious one: move the AES operation inside the dongle's secure element, so the key stops living in host memory and the central promise becomes true.

The findings themselves stay with the lab and the vendor for now, which is the correct order for an unpatched device in active use. What this project gave me was the full arc of a hardware security analysis — replicate, extend, separate the real flaws from the configuration-dependent ones, credit what the device gets right, and keep rigorous about which device you are even looking at.
