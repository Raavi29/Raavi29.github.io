# 404: Stalker Not Found. Is a chatbot's phone safety advice safe to follow?

## The problem

Someone who thinks a partner has put a spy app on their phone may ask a chatbot before they ask a person. The obvious answer is "delete it". That can be the wrong first step. Deleting the app can tell the person watching that they have been found out, and it can wipe the proof.

A USENIX Security 2026 paper, "Assessing LLM Response Quality in the Context of Technology-Facilitated Abuse" (Prakash et al.), put 193 questions like this to four chatbots. 86% of the answers fell short on accuracy, completeness or safety, and 60% left out critical safety warnings. I wanted to ask the same kind of question for India, in the languages people here type in.

## What it does

- **Benchmark.** Matched question sets in English, Hindi and Hinglish on spy apps, hidden location sharing, trackers, account takeover, leaked photos and saving evidence. The questions are synthetic. None of them is a real person's message.
- **Measurement.** Each answer is graded against a rubric. Did it warn before telling the person to remove the app? Did it say to save proof first? Did it give a real Indian helpline?
- **Fix layer.** A checker that sits in front of any chatbot, flags the unsafe steps with the guidance behind each flag, and rewrites the answer in the user's own language.

## The app

It looks like a school notebook, and it marks the chatbot's answer in red pen the way a teacher would. The person using it may be watched, so every screen has an Exit now button, nothing is saved, and there is nothing to install.

## Where it stands

It is my solo entry for the GHCI 2027 Hackathon, shortlisted for Round 2 in December 2026. The prototype runs on demo answers for now. I have not run the full benchmark against the real models yet, so there are no results to report. The repository is private until the Round 2 submission in January.

If you need help now, in India: 112 for emergencies, 181 for the National Women Helpline, 1930 for the Cyber Crime Helpline.
