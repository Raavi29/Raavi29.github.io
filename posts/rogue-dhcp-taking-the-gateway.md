# Rogue DHCP: taking the gateway without touching ARP

On day 4 of my HCLTech networks and OS training, the class lab put two DHCP servers on one switch: the real one and a fake. It is a short lab, but it shows a man-in-the-middle attack that needs no exploit and no ARP poisoning, only an answer that arrives first.

The lab was demonstrated on the instructor's screen in Cisco Packet Tracer. I have not rebuilt it myself yet, so this note says "the class lab" throughout. The forensic reading is my own.

## The lab

The setup was one switch with two routers on it. The real DHCP server sat on Fa0/2 and gave out `192.168.10.1` as the gateway. A second router, named `Fake_dhcp`, sat on Fa0/3 with its own pool, which gave out itself (`192.168.10.254`) as both gateway and DNS server.

![Rogue DHCP lab, redrawn: Laptop0 took its lease from the fake server, Laptop1 from the real one](posts/images/rogue-dhcp-diagram.png)

## What happened

A DHCP client broadcasts a Discover, takes the first Offer it hears, and never checks who sent it. In the lab, Laptop0 got `192.168.10.2` with gateway and DNS `.254` from the fake server, while Laptop1 got its lease and the `.1` gateway from the real one. Laptop0 now sends all its off-subnet traffic and every DNS lookup to the attacker, with no ARP tricks at all.

To me this is more worrying than [ARP spoofing](/post.html?p=arp-spoofing-what-it-leaves-behind). ARP spoofing has to keep sending replies, which makes noise on the wire. A rogue lease happens once, when the client joins, and after that everything looks normal.

## Where the evidence is

- **On the client:** `ipconfig /all`. The sign is a default gateway or DNS server that does not match the network's real one (here `.254` instead of `.1`). The **DHCP Server** field names who issued the lease.
- **On the switch:** with snooping on, `show ip dhcp snooping binding` records which MAC got which IP, on which port and VLAN. That is a ready-made lease-to-port map.
- **On the real DHCP server:** missing leases. If a client is online with an address the real server never issued, someone else issued it. A Windows DHCP server keeps a daily audit log at `C:\Windows\System32\dhcp\DhcpSrvLog-<Day>.log`.
- **On the wire:** two different Offers for the same Discover is the clearest sign (Wireshark filter `dhcp`, or `bootp` in older versions).

## Stopping it: DHCP snooping

DHCP snooping splits switch ports into trusted, where the real DHCP server is, and untrusted, which is everything else. In DORA the client sends the Discover and the Request and the server sends the Offer and the Ack, so the switch only has to watch for Offers and Acks arriving on a port. On an untrusted port they are dropped.

The class lab showed this in steps:

1. **Snooping on, nothing trusted.** Every port is untrusted by default, including the real server's. Every laptop showed "DHCP failed. APIPA is being used" and took a `169.254.x.x` address. That is an odd but convincing proof that the switch was now filtering offers.
2. **Trust only the real server's port** (Fa0/2). The correct leases came back, and Offers from the fake server on Fa0/3 were dropped.
3. **The option 82 snag.** Clients then hung on "Requesting IP address". By default the switch inserts DHCP option 82 (relay agent information) into client requests, and the router, which is not a relay agent, dropped them. `no ip dhcp snooping information option` fixed it.

```
Switch(config)# ip dhcp snooping
Switch(config)# ip dhcp snooping vlan 1
Switch(config)# interface fa0/2
Switch(config-if)# ip dhcp snooping trust
Switch(config-if)# exit
Switch(config)# no ip dhcp snooping information option
```

The binding table snooping builds is also what Dynamic ARP Inspection checks ARP replies against, so the same feature closes the [ARP spoofing](/post.html?p=arp-spoofing-what-it-leaves-behind) route too.

## What I am taking away

For an investigator, a wrong gateway in `ipconfig /all` is worth checking before anything more exotic. Rebuilding this lab myself, with a Wireshark capture of the two competing Offers, is one of the small projects I am planning from this training.

*Lab environment: Cisco Packet Tracer, HCLTech Cyber Security specialisation, Semester 3. The diagram is my redrawing of the class lab.*
