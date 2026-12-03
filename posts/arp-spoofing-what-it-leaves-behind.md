# ARP spoofing: what the attack leaves behind

This week I am in HCLTech's one-week training on networks and operating systems, part of my Cyber Security specialisation. The first two days were networking: IP addressing, NAT, DHCP, DNS, switching and ARP. Days 3 and 4 moved to virtualisation, Windows Server and the firewall, then back to the switch for router passwords and port security. Most of it is groundwork, but the ARP session ended with an attack on a protocol that every LAN depends on, and I wanted to read it the way an investigator would.

The ARP spoofing attack was demonstrated on the whiteboard in class. I did not run it. The labs I did were the switch MAC table, the router as a DHCP server, and the topology below, in Cisco Packet Tracer 8.1.1. The password and firewall material was demonstrated on the instructor's screen. The forensic reading of all of it is my own.

It stood out to me how little the attacker needs here: no exploit and no malware, only a reply that nobody checks.

## The lab network

Three laptops and a router share one Cisco 2960 switch on `192.168.10.0/24`. The router at `192.168.10.1` is the gateway and hands out addresses over DHCP. The board used short labels instead of real MAC addresses:

- Fa0/1: router (gateway), 192.168.10.1, MAC 1:1:1
- Fa0/2: Laptop0, 192.168.10.3, MAC 3:3:3
- Fa0/3: Laptop1, 192.168.10.2, MAC 2:2:2
- Fa0/4: Laptop2, 192.168.10.4, MAC 4:4:4

![The lab topology in Cisco Packet Tracer. Laptop3, on the router's second interface, is a separate network](posts/images/arp-topology-packet-tracer.jpg)

The router's DHCP pool:

```
ip dhcp pool sale
 network 192.168.10.0 255.255.255.0
 default-router 192.168.10.1
 dns-server 8.8.8.8
 domain-name abc.com
```

## Two tables that run a LAN

**The switch's CAM table maps MAC to port.** A switch learns by watching traffic. It records each frame's source MAC against the port the frame came in on. To forward a frame it looks up the destination MAC: if it knows the port, the frame goes out of that port only, and if not, the frame is flooded out of every port.

In the lab you could watch it fill. Right after `clear mac address-table` the table was empty. After one laptop talked to the gateway there were two entries. Once every device had sent traffic there were four:

```
Switch# show mac address-table
Vlan  Mac Address     Type     Ports
1     0009.7c7e.ab82  DYNAMIC  Fa0/4
1     0050.0f92.1432  DYNAMIC  Fa0/3
1     0050.0fdc.db68  DYNAMIC  Fa0/2
1     00d0.9788.8a01  DYNAMIC  Fa0/1
```

![The switch's MAC address table in Packet Tracer, first with two entries and then with four](posts/images/arp-cam-table.jpg)

The switch only knows about devices that have sent something. That matters later.

**Each host's ARP cache maps IP to MAC.** Laptop1 knows its gateway's IP, but a frame needs a MAC address, so it uses ARP:

1. ARP request, sent as a broadcast: "Who has 192.168.10.1? Tell 2:2:2." The switch floods it to every port.
2. ARP reply, sent as unicast: the router answers "192.168.10.1 is at 1:1:1."

Laptop1 caches the answer so it does not have to ask again.

## The flaw: ARP believes anyone

ARP has no authentication. A host accepts a reply from anyone who claims an IP, and most hosts accept replies they never asked for.

Suppose the device on Fa0/4 (MAC 4:4:4) is hostile. When Laptop1 asks who has 10.1, the attacker answers as well, or keeps sending unrequested replies: "10.1 is at 4:4:4." Laptop1's cache entry for the gateway changes from 1:1:1 to 4:4:4.

Every frame Laptop1 sends to "the gateway" now reaches the attacker. If the attacker poisons the router too and forwards the traffic on, the victim notices nothing. That is a man-in-the-middle position, where the attacker can read, log or change the traffic.

![ARP spoofing on the lab network: a forged reply poisons Laptop1's cache, and its gateway traffic passes through the attacker](posts/images/arp-spoofing-diagram.png)

One unauthenticated protocol sits under everything else on the LAN, so encryption higher up the stack is what protects the content once ARP has been fooled.

## Where the evidence lives

ARP spoofing needs no malware on the victim, but it still leaves records, spread across several devices.

**The victim's ARP cache.** `arp -a` on Windows or `ip neigh` on Linux. The sign to look for is two IPs mapped to the same MAC, especially when one of them is the gateway. With the board's short labels, a poisoned cache would look something like this (illustrative, not a capture):

```
192.168.10.1    4-4-4   dynamic    <- gateway
192.168.10.4    4-4-4   dynamic    <- an ordinary laptop
```

A gateway should never share a MAC with a workstation. The ARP cache is volatile: it is gone after a reboot or when the entry expires, so it has to be collected early.

**The switch's CAM table.** `show mac address-table` says which physical port a MAC lives on. If the "gateway" MAC from the victim's cache sits on Fa0/4 instead of the router's Fa0/1, you have found the attacker's port, and from there the device. Dynamic entries age out after about five minutes without traffic, so this one is time-sensitive too.

**The DHCP server's bindings.** `show ip dhcp binding` maps each leased IP to the MAC that requested it. Checked against the victim's ARP cache, it shows which MAC legitimately owns which address and which one is lying.

**A packet capture.** If traffic was being captured, a Wireshark `arp` filter would show a stream of unrequested ARP replies from one MAC claiming another host's IP. Wireshark flags this with a "duplicate use of 192.168.10.1 detected" warning.

Together these give a timeline: when the cache changed, which port the poisoned MAC is on, and which address that MAC should have had.

## A quieter route to the same position

ARP poisoning is not the only way to become someone's gateway. On day 4 the class lab showed a rogue DHCP server handing out itself as the gateway, which gets the same man-in-the-middle position without any ARP tricks. I wrote that one up separately: [Rogue DHCP: taking the gateway without touching ARP](/post.html?p=rogue-dhcp-taking-the-gateway).

## How networks defend against it

These defences live on the switch, which is also why the switch is one of the first places to look.

- **DHCP snooping** splits switch ports into trusted (where the real DHCP server is) and untrusted (everything else), and records which IP and MAC belong on which port. The class lab for it is in the [rogue DHCP note](/post.html?p=rogue-dhcp-taking-the-gateway).
- **Dynamic ARP Inspection** builds on the snooping binding table. It checks every ARP reply against it, so "10.1 is at 4:4:4" is dropped before it reaches Laptop1.
- **Port security** limits how many MAC addresses a port can learn. That defeats MAC flooding, where a tool such as `macof` fills the CAM table with fake MACs until the switch floods every frame like a hub and sniffing works again. A violation can shut the port down (err-disabled), which leaves a log entry behind.
- **PortFast with BPDU Guard** on access ports. If someone plugs a switch into a desk port, the port shuts down instead of joining, or looping, the spanning tree.
- **Static ARP entries** for critical hosts such as the gateway.

## The rest of the week, briefly

The other sessions moved from the wire to the hosts and devices themselves. A few things I noted with DFIR in mind:

- **TTL is a free OS fingerprint.** Each router hop lowers TTL by one, and operating systems start from different values: Cisco IOS 255, Windows 128, Linux 64. A ping reply with TTL 124 most likely came from a Windows host four hops away. That helps an attacker doing recon, and it helps an investigator trying to identify an unknown host.
- **"Encrypted" router passwords often are not.** `enable password` is stored in plain text in the running config. `service password-encryption` only turns it into type 7, which is reversible encoding, not a hash. If a router config turns up in an investigation, any type 7 secret in it should be treated as exposed. `enable secret` stores a real hash instead.

![show running-config after service password-encryption: the enable password is now type 7](posts/images/cisco-type7-show-run.jpg)

- **Firewall state is evidence.** On the class PC's Windows Defender Firewall console, the active profile (Public) was switched off. A responder would write that down as a finding straight away. Changes are logged in the `Windows Firewall With Advanced Security/Firewall` event log, with event 2003 when a profile setting changes, plus events for rules being added or deleted (the exact IDs differ between Windows versions).

![Windows Defender Firewall overview: the Public profile is active and off](posts/images/windows-firewall-profiles.jpg)

- **Domain controllers** (AD DS was set up in the Windows Server demo) hold the Security logs for domain logons: event IDs 4624 and 4625, plus 4768 and 4769 for Kerberos.
- **Host-only networking** in VirtualBox is the setting my own malware analysis lab already uses: the VMs reach each other and the host, and nothing reaches the internet.

What connects these is that each one is a setting somebody can change, and the change itself is the evidence.

I will add to this note if the last sessions of the week add anything.

## What I am taking away

The useful habit from this week was not a command. It was asking, for each protocol, what record it leaves and where. Next I am turning the class labs into small projects of my own, starting with a Windows host-compromise investigation that puts the same question to the host side. Running ARP spoofing and a rogue DHCP server myself in an isolated Host-only lab, with real `arp -a` and Wireshark evidence, is on that list too.

*Lab environment: Cisco Packet Tracer 8.1.1, Oracle VirtualBox and Windows Server, HCLTech Cyber Security specialisation, Semester 3. The ARP spoofing diagram is my redrawing of the class demo.*
