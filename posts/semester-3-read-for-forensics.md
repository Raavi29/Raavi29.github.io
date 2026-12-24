# Semester 3, read by a future investigator

My third semester had Theory of Computation, Discrete Maths, DBMS, Advance Java, Embedded Systems, Technical Communication and a week of networks and operating systems from HCLTech. None of them has forensics in the title. I went back through all of it with one question: which parts will I use when I am looking at evidence? This note is the list, with what I built and what I have not done yet.

## The parts I will use every week

### Patterns, from Theory of Computation

Every regular expression has a finite automaton that accepts exactly the same strings. In class that is a theorem. In an investigation it is how you search a log: the tool walks a small state machine along each line and keeps the lines that reach the end. Detection rules for files and network traffic use the same idea.

The other half of the course is useful as a warning. The halting problem says no program can decide everything about every other program, so no scanner can promise to catch all malware.

### Protocols, from networks and operating systems

This was the most direct one. ARP has no way to check who is answering, DHCP trusts whoever replies first, and a TTL gives away the operating system. I wrote up [ARP spoofing](/post.html?p=arp-spoofing-what-it-leaves-behind) and [rogue DHCP](/post.html?p=rogue-dhcp-taking-the-gateway) by asking what each attack leaves behind, and built an [ACL lab](/post.html?p=hcl-04-acl-network-segmentation) where the hit counters are the proof.

### Queries, from DBMS

Browsers and phone apps keep a lot of their data in SQLite, so SQL is a forensic tool. My assignment was a campus placement database with triggers, a stored procedure and a transaction that rolls back when the last seat is gone. The trigger is the part I think about most, for it writes down the old value and the new one whether or not anyone wants it to. If the ids in a log table jump from 13 to 18, the gap is evidence too.

## The parts that join up with my hardware work

### State machines, from Embedded Systems

My [traffic light](/post.html?p=embedded-lab-traffic-light) has eight states and one allowed order. A door controller is no different. If its log goes from locked to open with nothing in between, either the sensor failed or somebody forced it, and the diagram is how you know to ask. The labs also gave me UART, which is often the first way to talk to an unknown board.

### Login code, from Advance Java

[CyberShield](https://github.com/Raavi29/cybershield) is our group project, a portal for reporting security incidents. Every login attempt goes into an audit log, five wrong passwords lock the account, and queries use parameters so that typed text cannot become SQL. After building the login page, it is much easier to see an attack on one in a web log.

### False alarms, from Discrete Maths

Our group project simulated login attacks. Say 2% of logins are attacks, the monitor catches 90% of them, and it wrongly flags 3% of normal logins. Then only 38% of its alerts are real. I ran into the same thing with my [intrusion detection system](/post.html?p=nids-isolation-forest-real-traffic), and now I ask for the false alarm rate before the accuracy.

### Reports, from Technical Communication

Know who is reading, put the answer first, and keep facts apart from opinion. An examiner who finds everything and explains it badly has not helped anyone.

## What the semester did not cover

Memory forensics, file systems such as NTFS and ext4, and the collection tools that responders use at work. I have to learn those myself.

## What I am doing next

1. A practice case with server logs, a packet capture, two SQLite databases and a door controller log, written up as one report.
2. A Windows virtual machine that I break into myself and then investigate from its event logs.
3. The flash memory of my own NodeMCU, to see what a lost device gives away.

I will link each one here when it is finished.

*24 December 2026.*
