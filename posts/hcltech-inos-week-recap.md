# Five days of networks and OS: what stuck

HCLTech's one-week "Introduction to Networks and Operating System" training, part of my Cyber Security specialisation, finished on 4 December. The two topics that deserved their own notes were [ARP spoofing](/post.html?p=arp-spoofing-what-it-leaves-behind) and [rogue DHCP](/post.html?p=rogue-dhcp-taking-the-gateway). This is the rest, kept to what I would actually use as someone heading into DFIR.

Everything here was taught or demonstrated in class unless I say I built it. The forensic reading is my own.

## Hosts and devices

- **TTL is a free OS fingerprint.** Each router hop lowers TTL by one, and operating systems start from different values: Cisco IOS 255, Windows 128, Linux 64. A ping reply with TTL 124 most likely came from a Windows host four hops away. That helps an attacker doing recon, and it helps an investigator trying to identify an unknown host.
- **"Encrypted" router passwords often are not.** `enable password` is stored in plain text in the running config. `service password-encryption` only turns it into type 7, which is reversible encoding, not a hash. If a router config turns up in an investigation, any type 7 secret in it should be treated as exposed. `enable secret` stores a real hash instead.

![show running-config after service password-encryption: the enable password is now type 7](posts/images/cisco-type7-show-run.jpg)

- **Firewall state is evidence.** On the class PC's Windows Defender Firewall console, the active profile (Public) was switched off. A responder would write that down as a finding straight away. Changes are logged in the `Windows Firewall With Advanced Security/Firewall` event log, with event 2003 when a profile setting changes, plus events for rules being added or deleted (the exact IDs differ between Windows versions).

![Windows Defender Firewall overview: the Public profile is active and off](posts/images/windows-firewall-profiles.jpg)

- **Domain controllers** (AD DS was set up in the Windows Server demo) hold the Security logs for domain logons: event IDs 4624 and 4625, plus 4768 and 4769 for Kerberos.
- **Host-only networking** in VirtualBox is the setting my own malware analysis lab already uses: the VMs reach each other and the host, and nothing reaches the internet.

## Wi-Fi security

Wi-Fi is IEEE 802.11 and uses CSMA/CA, collision avoidance, because a radio cannot hear a collision the way wired Ethernet can. The security history runs WEP (broken), WPA, WPA2 with AES-CCMP, then WPA3, which replaces the shared-key handshake with SAE so a captured handshake cannot be cracked offline.

The class also split **Personal** mode, one shared passphrase, from **Enterprise** mode, 802.1X with a RADIUS server so each user logs in with their own account. For an investigator that difference matters: with Enterprise, the RADIUS log says which user was on the network, while with Personal everyone looks the same. WPA also only protects the hop from laptop to access point. HTTPS is what protects the data end to end.

## SSH instead of Telnet

Telnet (TCP 23) sends the password in plain text. SSH (TCP 22) encrypts the session. On a Cisco router, SSH needs a hostname, `ip domain-name`, an RSA key of at least 768 bits for SSH version 2, a local username, and `transport input ssh` on the vty lines, which is the line that actually shuts Telnet out. `login block-for 120 attempts 3 within 60` slows down password guessing, and each block shows up in the router log.

## Access control lists

An ACL is an ordered list of permit and deny rules, checked top to bottom, and the first match wins. There is an invisible `deny any` at the end, so an ACL with no `permit` line blocks everything. Standard ACLs (1 to 99) only look at the source address and go near the destination. Extended ACLs (100 to 199) look at protocol, source, destination and port, and go near the source.

For forensics, the useful part is the hit counter: `show access-lists` shows how many packets matched each rule, so you can see whether blocked traffic was actually attempted. I built this one myself as my first project from the training: [ACL network segmentation](/post.html?p=hcl-04-acl-network-segmentation).

## VLANs and trunking

A VLAN splits one switch into separate broadcast domains, so the HR ports and the Sales ports cannot see each other at layer 2. Access ports carry one VLAN for an end device. A trunk port carries many VLANs between switches, and each frame gets an IEEE 802.1Q tag with its VLAN ID. In the class lab, HR was VLAN 10 and Sales was VLAN 20 across two switches joined by a trunk on Fa0/3.

![The class VLAN lab: HR (VLAN 10) and Sales (VLAN 20) across two switches joined by a trunk](posts/images/vlan-lab-topology.jpg)

`show interfaces trunk` confirmed VLANs 1, 10 and 20 crossing the trunk:

![show interfaces trunk on the first switch: Fa0/3 trunking with 802.1Q, VLANs 1, 10 and 20 active](posts/images/vlan-show-interfaces-trunk.jpg)

The attack on this setup, which was not shown in class, is VLAN hopping: a port left on its default setting can negotiate itself into a trunk through DTP and then see every VLAN. The fix is plain configuration: set user ports to `switchport mode access`, turn off negotiation on trunks, and do not leave the native VLAN as VLAN 1.

VLANs also connect back to ARP spoofing. ARP never leaves its VLAN, so segmenting a network shrinks how many hosts one poisoner can reach.

## Malware and hardening

The last quiz summed up the week well. A virus needs a host file and a user to run it, a worm spreads by itself, a trojan pretends to be legitimate software, and ransomware encrypts files and demands payment. The hardening answer was the same three things every time: patch, give users only the access they need, and turn off services and ports nobody uses.

## What connects it

Almost everything this week was a setting somebody can change: a firewall profile, a password type, a trunk mode, an ACL line. For an investigator, the change itself is the evidence, and most of these devices log it if you know where to look. I am now turning the class labs into small projects of my own, one repository each, starting with the ACL lab above and building towards a Windows host-compromise investigation.

*Lab environment: Cisco Packet Tracer 8.1.1, Oracle VirtualBox and Windows Server, HCLTech Cyber Security specialisation, Semester 3.*
