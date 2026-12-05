# ACL network segmentation in Cisco Packet Tracer

This is the first project I have finished from the HCLTech training project list. The goal was to block one specific kind of traffic without breaking anything else: one PC should lose HTTPS access to a server, while HTTP, ping and every other host keep working. I built it myself in Packet Tracer 8.1.1, using the two-router layout from the class ACL session.

## The network

Two LANs joined by two routers running EIGRP 100:

- R1 Gig0/0: `192.168.10.1/24`, the left LAN with PC0 (`.10.2`) and PC1 (`.10.3`)
- R1 Gig0/1 to R2 Gig0/0: `192.168.20.0/24`
- R2 Gig0/1: `192.168.30.1/24`, the right LAN with PC2 (`.30.2`) and Server0 (`.30.3`, HTTP and HTTPS on)

![The topology with all links up](posts/images/acl-topology.jpg)

Before adding the ACL I checked that routing worked: R2's `show ip route` learned `192.168.10.0/24` through EIGRP (`D 192.168.10.0/24 [90/5376] via 192.168.20.1`), and PC1 could load the server over HTTPS.

## The ACL

On R1, an extended ACL applied inbound on the LAN-facing interface:

```
access-list 100 deny tcp host 192.168.10.3 host 192.168.30.3 eq 443
access-list 100 permit ip any any
interface g0/0
 ip access-group 100 in
```

![The ACL configured on R1](posts/images/acl-r1-config.jpg)

It is an extended ACL, so it goes close to the source. Inbound on R1 Gig0/0, PC1's HTTPS packets are dropped as soon as they enter the router and never cross the link to R2.

The second line matters most. Every ACL ends with an implicit `deny any`, so without `permit ip any any` the whole left LAN would have lost access to everything.

## Testing

- PC1 to the server over HTTPS: worked before the ACL, **Request Timeout** after.
- PC1 to the server over HTTP: still works.
- PC1 ping to the server: 4 of 4 replies, TTL 126.
- PC0 to the server over HTTPS: still works.

![PC1 over HTTPS after the ACL: Request Timeout](posts/images/acl-https-blocked.jpg)

![PC1 over plain HTTP: the page still loads](posts/images/acl-http-works.jpg)

So the rule is precise. It blocks one protocol (TCP), one port (443), from one host to one host. TTL 126 on the ping is 128 minus two router hops, which also says the server is a Windows-style host two hops away.

## The audit trail

`show ip access-list` afterwards showed 12 matches on the deny rule and 14 on the permit rule.

![Hit counters on R1: 12 matches on the deny rule, 14 on the permit rule](posts/images/acl-hit-counters.jpg)

Those counters are a small audit trail: they prove the block was hit and that normal traffic kept flowing. They do not say who or when. Adding `log` to the deny line would make the router write a syslog message for each hit, with source and destination, which is what an investigator would actually want afterwards.

## What I would do next

Add `log` to the deny rule and send it to a syslog server, so each blocked attempt has a timestamp and a source. That turns a configuration exercise into something an investigation could use.

*Lab environment: Cisco Packet Tracer 8.1.1. Project 4 of the HCLTech Cyber Security project list, Semester 3.*
