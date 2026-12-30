# Xret ransomware at a hospital: what I recovered and what I could not prove

In December 2026 ransomware called Xret locked the servers of a hospital. I ran the technical side of the response and the recovery: checks on two machines over a remote connection, then the disks themselves on a Linux lab PC. The hospital's IT team isolated the machines, and the vendor of its management software is reinstalling the application. The incident was reported to CERT-In.

I used an AI assistant for most of the commands and scripts, and to help read their output. I ran them, handled the disks and passed the findings to the hospital.

The hospital is not named here, and some details are left out because the case is still open. Nothing in this note comes from patient records.

## The short version

- Three live databases survived. I rebuilt backups from them, checked them and handed them over.
- About 35 hours of entries were lost and have to be typed in again.
- No locked file was decrypted. I found no public decryptor for Xret and no weakness in its encryption.
- The way in was probably Remote Desktop. The logs that could prove it were cleared.

## What happened

The times come from Defender's logs, file timestamps and PowerShell output. I give the order and not the clock times.

1. Microsoft Defender was turned off on the main server. A minute later a program called `ns.exe` ran, and a minute after that 178 `.exe` files on the data drive were modified within the same minute.
2. Files on the backup server's data drive were locked over several hours of the same night.
3. Defender on an office PC flagged a fake `RuntimeBroker.exe` as HackTool PsAttack. On the main server, hidden PowerShell kept `RuntimeBroker.exe` and `RuntimeBrokerHelper.exe` running.
4. The main server's data drive was encrypted in about half an hour, and the originals were deleted.
5. Staff noticed in the morning. About 80 minutes later the main server's event logs were cleared.

I do not have a settled start time for the encryption. Two of my sources disagree, so I left it open.

## What is confirmed and what is not

**Confirmed: it spread over shared folders.** The shares were open to Everyone and the Guest account was enabled. The locked files on the backup server were owned by Guest, which means they were written over the network and not by a program running on that server.

**Likely: Remote Desktop was the way in.** It was reachable from the internet, and an unused local account was there to log in with. With the logs gone, I cannot prove it.

**Suspected: Neshta, an old virus that infects `.exe` files.** On the main server, 178 programs changed in one minute and there was a Temp folder named `3582-490`, which is a known Neshta trace. That check is not finished. On the backup server Defender did name Neshta, but the detections I saw were old copies inside a backup folder and Neshta's usual markers were missing, so it probably never ran there.

**Claimed by the attacker: data theft.** I found no evidence for it and none against it.

## The encryption

Locked files get the extension `.XRET`, and the ransom note is called `$ Decode $.html`. It claims AES-256 with RSA-4096.

My first guess was the Chaos family, because public reports from 2023 pointed there. The locked files did not fit. A Chaos file carries `<EncryptedKey>` tags and these had none. The sample I checked was 31,808 bytes, divisible by 16, with close to 8 bits of entropy per byte.

Some files still had their originals, so I could compare pairs:

- Each locked file is 512 bytes larger than the original, plus padding. 512 bytes is the size of one RSA-4096 block, so this fits what the note claims.
- Files that began with the same content came out different every time. That points to a separate key for each file.
- Ten locked database files had no repeated 16-byte blocks. That rules out plain ECB mode, where equal blocks would give equal output.

All of this comes from the outside, by looking at the files. I have not reverse engineered the malware. The quarantined sample is untouched until I can open it in an isolated lab.

## Handling the disks

I attached the disks to an Ubuntu PC as read-only: `blockdev --setro`, udev rules, automount off, and NTFS mounted read-only. Copies were hashed with SHA-256. The backup server's disk has a full E01 image. The main server's image is partial, because it stopped near 250 GB.

The read-only setup had a hole. My udev rule looked for `ID_BUS=usb`. One disk sat behind a USB adapter that reports itself as `ata`, so the rule skipped it and the disk showed `RO 0`, which means writable. Matching on the parent device fixed it:

```
SUBSYSTEMS=="usb"
```

I found no desktop mounts logged in the period I checked. The lesson is to read the RO flag on every disk, every time, and not to trust the rule.

## What came back

**Three databases.** They were still intact on the backup server, most likely because they were in use when the files around them were locked. I loaded them in SQL Server 2022 in Docker. `DBCC CHECKDB` passed on all three, and `RESTORE VERIFYONLY` passed on the new backups. They are labelled as rebuilt from the clean copy, because they are not the hospital's original backups.

**An old PC backup.** 33,322 of its 33,326 locked files still had the original beside them.

**Some report files and page sources.** Only a part of the application's pages could be recovered, from compiled copies.

**Ten newer database files, still locked.** I copied and hashed them in case a key appears one day.

## What did not

The backup server had 41,756 locked files on its data drive, and the main server about 100,700.

The main server's deleted originals are gone. It uses an SSD, and TRIM clears deleted blocks. I sampled 40,000 places in the free space and found no SQL Server pages. There was no shadow copy of the data drive either.

I also set up a practice kit that searches for Chaos and HiddenTear keys. It opened its own test files and never a real one.

## What I would tell another small organisation

- Take Remote Desktop off the internet, and delete the accounts nobody uses.
- Turn Guest off, and do not share folders with Everyone.
- Keep one backup that the network cannot reach. Here the backup server was locked in the same night.
- Send logs to another machine. Clearing them on the server should not be enough to erase the story.
- Isolate first. The logs were cleared after people already knew.

## Still open

The Neshta check, a full image of the main server, the firewall and router logs, the data theft question, and the sample itself. I will update this note when one of them closes.
