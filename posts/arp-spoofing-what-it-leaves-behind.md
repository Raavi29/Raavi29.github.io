# ARP spoofing: what the attack leaves behind

This week I am in HCLTech's one-week training on networks and operating systems, part of my Cyber Security specialisation. The first two days were networking: IP addressing, NAT, DHCP, DNS, switching and ARP. Day 3 moved to virtualisation and Windows Server. Most of it is groundwork, but the ARP session ended with an attack on a protocol that every LAN depends on, and I wanted to read it the way an investigator would.

The attack was demonstrated on the whiteboard in class. I did not run it. The labs I did were the switch MAC table, the router as a DHCP server, and the topology below, in Cisco Packet Tracer 8.1.1. The evidence and defence sections are my own reading, not class material.

It stood out to me how little the attacker needs here: no exploit and no malware, only a reply that nobody checks.

## The lab network

Three laptops and a router share one Cisco 2960 switch on `192.168.10.0/24`. The router at `192.168.10.1` is the gateway and hands out addresses over DHCP. The board used short labels instead of real MAC addresses:

- Fa0/1: router (gateway), 192.168.10.1, MAC 1:1:1
- Fa0/2: Laptop0, 192.168.10.3, MAC 3:3:3
- Fa0/3: Laptop1, 192.168.10.2, MAC 2:2:2
- Fa0/4: Laptop2, 192.168.10.4, MAC 4:4:4

![Lab topology sketched on the class whiteboard, with the CAM table on the right](posts/images/arp-topology-board.jpg)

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

![ARP request and reply, with the laptop's ARP table, on the class whiteboard](posts/images/arp-request-reply-board.jpg)

## The flaw: ARP believes anyone

ARP has no authentication. A host accepts a reply from anyone who claims an IP, and most hosts accept replies they never asked for.

Suppose the device on Fa0/4 (MAC 4:4:4) is hostile. When Laptop1 asks who has 10.1, the attacker answers as well, or keeps sending unrequested replies: "10.1 is at 4:4:4." Laptop1's cache entry for the gateway changes from 1:1:1 to 4:4:4.

Every frame Laptop1 sends to "the gateway" now reaches the attacker. If the attacker poisons the router too and forwards the traffic on, the victim notices nothing. That is a man-in-the-middle position, where the attacker can read, log or change the traffic.

![The attack on the whiteboard: the gateway entry crossed out and replaced with the attacker's MAC](posts/images/arp-spoofing-board.jpg)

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

## How networks defend against it

The defences rely on the same tables:

- **DHCP snooping** builds a trusted record of which IP and MAC belong on which switch port.
- **Dynamic ARP Inspection** checks each ARP reply against that record and drops the ones that do not match, so "10.1 is at 4:4:4" never reaches Laptop1.
- **Port security** limits which MACs a port accepts.
- **Static ARP entries** for critical hosts such as the gateway.

## Day 3: from the network to the host

Day 3 covered Type 1 and Type 2 hypervisors, VirtualBox's Bridged, NAT and Host-only modes, and Windows Server roles (AD DS, DHCP and DNS). Two things I noted with DFIR in mind:

- Host-only networking is the setting my own malware analysis lab already uses: the VMs reach each other and the host, and nothing reaches the internet.
- Domain controllers keep the Security logs for domain logons (event IDs 4624 and 4625, and 4768 and 4769 for Kerberos), which makes them an early stop after a compromise.

I will add to this note as the rest of the week's sessions happen.

## What I am taking away

The useful habit from this week was not a command. It was asking, for each protocol, what record it leaves and where. Next I want to run ARP spoofing myself in an isolated Host-only lab and capture the real `arp -a` and Wireshark evidence, and to practise the same question on the host side with a small Windows compromise investigation.

*Lab environment: Cisco Packet Tracer 8.1.1, HCLTech Cyber Security specialisation, Semester 3. Whiteboard images are from the class session.*
