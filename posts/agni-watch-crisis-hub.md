# Agni-watch: one map for India's emergencies

## The problem

When something goes wrong in India, the news of it arrives in pieces. CERT-In warns about cyber attacks, NDMA's SACHET about floods and cold waves, the US Geological Survey about earthquakes. The rest is headlines, some in English and some in Hindi. A person in a control room has to watch all of it and decide what matters.

Agni-watch puts those pieces on one page. It started as a plan for the DevBhoomi hackathon and was finished in December 2026.

The code is private for now.

## What happens to a message

1. **Collect.** It reads CERT-In, SACHET, the US Geological Survey, GDACS and news feeds. The public can send a report through a form.
2. **Sort.** It decides what kind of event this is (cyber, natural disaster, public safety, public health or other), a priority from 1 to 5, and the place. It works in English, Hindi and Hinglish.
3. **Join.** Messages about the same event become one alert. More separate sources make it surer. The same text copied around does not.
4. **Tell.** An operator writes rules, such as "if a cyber alert in Maharashtra is high, notify this phone".

![The live map on 24 December 2026, with real warnings](posts/images/agni-watch-live-day.jpg)

FastAPI and SQLite behind, React and TypeScript in front, and a map of India stored in the app, so it works offline and needs no map key.

## Why a word list and not a trained model

There was no labelled data to train on. And if a screen says "critical", the operator should be able to ask why. A word list can answer that, so every alert shows the reasons for its priority.

![One alert, with the reasons for its priority. This one is sample data](posts/images/agni-watch-alert.jpg)

## How well does it sort?

Two sets of messages were labelled before the sorter had seen them.

- **68 real headlines:** 64 sorted correctly on the first try. Of the 11 real events among them it found 8, and it raised one false alarm.
- **65 made-up messages, hard on purpose:** 46 correct on the first try.

The mistakes were fixed afterwards, so any later score on the same messages would only show that the fixes worked. These sets are small. Read the numbers as a rough idea, not as an accuracy claim.

On 24 December it read the real sources for the first time. Of 61 headlines it put two real events on the map, sent two unclear ones to an operator and raised no false alarm. It missed one: a train that hit a van in Assam.

## What it cannot do

- It is not an official warning service. In an emergency call 112.
- It reads words, not the world. A rumour that sounds real gets listed, marked as unconfirmed.
- The Hindu and the Times of India could not be reached from the test machine. SMS, email and posts from X have only been tested against stand-ins, because they need accounts.
- There is no connection to a real 112 control room. The calls in the sample data are made up.

*Finished prototype. Updated 24 December 2026.*
