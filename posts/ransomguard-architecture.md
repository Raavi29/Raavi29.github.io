# RansomGuard: ransomware detection that preserves evidence

*Updated 24 December 2026.*

## The idea

Most ransomware detectors stop at an alert. RansomGuard collects evidence at the same moment and seals it before it kills a process or restores a file, so an investigator gets the scene as it was when the detector fired.

## Constraints I set

- Linux only, and only ransomware that encrypts files. Data theft is out of scope.
- It runs only against synthetic ransomware-like behaviour. No live ransomware.
- The test program that encrypts files refuses to run outside a marked test folder, and it hands its key to the host first, so every test file can be recovered.

## The first version

It watches a sandbox folder and keeps a rolling 60-second window. Five rules decide what counts as an incident:

- 20 or more modifications. Suspicious.
- 15 or more renames. Suspicious.
- 30 or more distinct files touched. Confirmed.
- Renames divided by modifications at 0.7 or more. Confirmed.
- Deletions divided by modifications at 0.5 or more. Confirmed.

Each alert names the rule, the measured value and the threshold. It is designed to write a package with a summary, the event timeline, copies of the affected files, their SHA-256 hashes and a manifest, and a verifier hashes everything again. A small Flask dashboard shows the incidents.

## What the first version got wrong

The unit tests check the parts, and they pass once the `reports/` folder exists. The evaluator runs the whole pipeline on four scenarios, and on 23 December 2026 it flagged all four. Two of them were normal activity. The causes are specific:

1. **The evaluator triggers its own detector.** It starts the monitor and then creates 50 dummy files, which crosses the thresholds before the scenario begins. The measured latency came out slightly negative, which gives it away: the alert fired before the clock started.
2. **Evidence collection fails on real events.** The monitor logs an empty destination path for anything that is not a rename. The collector treats that empty value as a file and stops, so the package has no hashes, manifest or report.
3. **The timeline is empty.** The filter compares file paths with the field names of the event instead of the values, so nothing ever matches.

The second fault matters most, because the evidence package is the reason the project exists. The tests missed it because they feed the collector tidier events than the monitor really produces.

There are also two gaps in the design. It knows what happened but not which process did it, and it does not block anything.

## The second build

This one reached v1 in December 2026.

- **Sensor.** An eBPF probe traces file writes in the kernel and names the process behind each one.
- **Response.** It freezes the suspect processes, takes a snapshot, collects and seals the evidence, and gets a signed receipt from the host. Only then does it kill the processes and restore the files.
- **Network witness.** A second observer on the host reads the file-sharing traffic and keeps its own record, for ransomware that encrypts a file server from another computer.
- **Verifier.** A separate program checks the sealed package. I attack my own evidence in 13 ways, such as editing an entry, reordering the log or forging the receipt, and the verifier has to reject every one. It does.

## What I have measured

There are many ways to change a file on Linux. I tested 12 of them against three sensors:

- eBPF saw all 12 and named the process each time.
- fanotify saw 10 and named the process for those 10.
- inotify saw 11 and never knew the process.

Then I ran the whole system end to end, 101 runs on one cloud machine: 12 kinds of synthetic attack, 11 harmless jobs, and runs without the agent for comparison.

- In the runs where it was allowed to respond, it caught all 47 attacks. Every evidence package passed the separate verifier and every file came back, byte for byte.
- It raised a false alarm in both runs of one harmless job, a user encrypting many files with gpg on purpose. From the outside that looks a lot like ransomware. I have not solved it yet.
- The first pass of the trial missed one attack completely. The program closed a file right after mapping it into memory, and my sensor kept the old file name. That was my bug. It is fixed, and a test now fails if it comes back.

All of this is one container, one kernel and starting thresholds I have not tuned. It is a trial and not a benchmark, so I make no claim about detection accuracy.

## Where it stands

The code is public and v1 is on the main branch. Next is a proper lab with two virtual machines, tuned thresholds, and Wazuh as the baseline to compare against. I submitted the proposal to UofT ProjectX and it was not selected. I plan to write it up as a paper.

Code: [Raavi29/RansomGuard](https://github.com/Raavi29/RansomGuard)
