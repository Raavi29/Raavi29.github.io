# Embedded lab 5: a soil moisture monitor, and how far to trust it

This experiment puts a soil probe on Wi-Fi. A NodeMCU ESP8266 reads how wet the soil is, decides whether the plant needs water, and shows the answer live on a web page that the board serves itself. It also syncs the readings to Arduino Cloud.

## The hardware

The probe is a YL-69, two exposed prongs that go into the soil. Water carries current between them, so wet soil has a low resistance and dry soil a high one. An LM393 module turns that into a voltage for the analog pin and a plain wet or dry signal for a digital pin.

![Wiring: YL-69 probe to LM393 module to NodeMCU, with AO on A0 and DO on D5](posts/images/embedded-soil-wiring.png)

The module runs from 3.3 V and not 5 V, so its output stays inside the range the NodeMCU's analog pin can take.

![The probe in the pot, with the module's green LED behind it](posts/images/embedded-soil-probe.jpg)

## From a voltage to a percentage

Every 3 seconds the board takes ten samples and averages them. Two calibration points turn the average into a percentage: 1023 for dry air and 350 for water.

```
moisture % = (1023 - raw) / (1023 - 350) x 100
```

A raw value of 607 gives 61%, and 387 gives 94%. Both match what the dashboard showed. Below 30% is dry and needs water, 30 to 69% is moist, and 70% or more is wet.

## Results

![The dashboard at 94 percent, raw 387, status Wet](posts/images/embedded-soil-dashboard.jpg)

These are the readings I can time from the photos of the dashboard, all within a minute and a half:

- 3:24:36 PM: 94%, raw 387, wet
- 3:25:09 PM: 61%, raw 607, moist
- 3:25:49 PM: 52%, moist
- 3:25:57 PM: 0%, dry, with the probe lifted into the air

Back in the soil, the reading climbed to 73%.

## What the numbers do not say

The pot did not lose a third of its water in 33 seconds. The soil was soaked the whole time, and the reading still fell from 94% to 61% and then to 52%. A probe like this measures the contact between two prongs and whatever touches them, so how deep it sits and where it sits change the answer.

So I read the percentage as a position between my two calibration points, and not as the water content of the soil. It is good enough to tell dry from wet. It is not good enough to compare two pots.

The prongs also corrode when they stay powered in wet soil. Powering the probe only while a reading is taken would slow that down.

## The security side

I work on hardware security, so I read my own sketch the way I would read someone else's device.

- **The dashboard has no login.** Anyone on the same Wi-Fi can open the page or read `/data`.
- **`/data` allows every origin.** The board sends `Access-Control-Allow-Origin: *`, so the browser lets a script on another website read it, if that site can reach the board.
- **The ThingSpeak upload uses plain HTTP, with the write key in the URL.** Anyone who can see that traffic can copy the key and send false readings to the channel.

For a flower pot the damage is small. If a pump trusted that channel, a false "dry" would flood a field and a false "wet" would let it die. The fixes are ordinary ones: HTTPS for the upload, a login on the page, and no wildcard origin.

The sketch is in [smart-agriculture.ino](https://github.com/Raavi29/raavi29.github.io/blob/main/posts/code/smart-agriculture.ino). The dashboard's HTML is cut out of that copy, and so is the key.

*Embedded System lab, Semester 3, DBS Global University. Experiment 5, 26 November 2026. NodeMCU ESP8266, YL-69 probe, LM393 module, Arduino Cloud.*
