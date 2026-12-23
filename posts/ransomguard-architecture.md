# RansomGuard: ransomware detection that preserves evidence

*Updated 23 December 2026.*

## The idea

Most ransomware detectors stop at an alert. RansomGuard collects evidence at the same moment and seals it before it kills a process or restores a file, so an investigator gets the scene as it was when the detector fired.

## Constraints I set

- Linux only, and only ransomware that encrypts files. Data theft is out of scope.
- It runs only against synthetic ransomware-like behaviour. No live ransomware.
- The test program that encrypts files refuses to run outside a marked test folder, and it hands its key to the host first, so every test file can be recovered.

## The first version

It watches a sandbox folder over a rolling 60-second window and moves from normal to suspicious to confirmed as changes and renames pile up. On a confirmed incident it writes a package with a summary, the event timeline, copies of the affected files and a SHA-256 manifest. A small Flask dashboard shows the incidents.

It has two gaps that matter. It knows what happened but not which process did it, and it does not block anything.

## The second build

This one is in progress.

- **Sensor.** An eBPF probe traces file writes in the kernel and names the process behind each one.
- **Response.** It freezes the suspect processes, takes a snapshot, collects and seals the evidence, and gets a signed receipt from the host. Only then does it kill the processes and restore the files.
- **Network witness.** A second observer on the host reads the file-sharing traffic and keeps its own record, for ransomware that encrypts a file server from another computer.
- **Verifier.** A separate program checks the sealed package. I attack my own evidence in 13 ways, such as editing an entry, reordering the log or forging the receipt, and the verifier has to reject every one. It does.

## What I have measured

There are many ways to change a file on Linux. I tested 12 of them against three sensors:

- eBPF saw all 12 and named the process each time.
- fanotify saw 10 and named the process for those 10.
- inotify saw 11 and never knew the process.

These are container runs on one kernel. They are not a benchmark, so I make no claim about detection accuracy.

## Where it stands

The code is public and the second build is still moving. Next is a proper virtual machine lab, with Wazuh as the baseline to compare against. I submitted the proposal to UofT ProjectX and it was not selected. I plan to write it up as a paper.

Code: [Raavi29/RansomGuard](https://github.com/Raavi29/RansomGuard)
