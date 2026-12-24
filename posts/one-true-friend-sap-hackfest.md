# One True Friend: an inclusive workforce platform for SAP Hackfest 2026

## The problem

A woman who has cared for a parent for five years has managed medication, appointments and a budget. A keyword filter sees a gap in her CV. One True Friend starts from what a person writes about their life, turns it into skills, and matches those skills to jobs.

I led the team in SAP Hackfest North Region 2026. We reached Round 2, the top five, and then the finale round.

Code: [Raavi29/One-True-Friend](https://github.com/Raavi29/One-True-Friend)

## Six agents in a row

One action takes a worker and a job and runs six agents in order. Each one receives what the earlier ones produced.

1. **Skills Discovery** reads the background text and lists formal, transferable and informal skills, with the phrase that each one came from.
2. **Market Intelligence** scores open jobs against those skills.
3. **Learning Pathway** finds the missing skills and suggests courses.
4. **Inclusive Matching** scores the fit, counting formal, transferable and informal skills.
5. **Employer Readiness** reads the job posting for biased wording, such as "young and energetic" or "native speaker", and scores the employer.
6. **Compliance** checks seven rules, including whether the profile is active and whether serious bias findings were reviewed.

Every agent run is saved with its input, output, confidence and flags. If one agent fails, the error is recorded and the rest continue.

It is built on SAP's Cloud Application Programming Model in Node.js, with a data model of 19 entities and SAP Fiori apps on top. We built the prototype in SAP Business Application Studio.

## They are rules, not a language model

"Agent" suggests an LLM, so I want to be clear. Each agent runs fixed logic: pattern matching and weighted scores. Every one keeps its decision inside a single function with a defined input and output, so a model could replace it later without changing the rest. For a demo in front of judges, fixed rules also meant the same input always gave the same answer.

## What the hackathon version got wrong

I ran two of the sample profiles through the version we took to the finale.

**The caregiver.** This person is CPR certified and wants a healthcare assistant job. The match scored 77%, and then the run stopped for review, because the profile is marked inactive and the compliance agent reads that as missing consent. A good match does not override a missing yes, and it should not.

**The developer.** This one is self-taught, has built three websites and is comfortable with React. The Software Developer job asks for JavaScript, React and web development. The score was 28%. The matcher saw JavaScript and missed the rest, and knowing Python then lowered the score, because the job did not mention it.

That second result is the same keyword problem the project set out to fix, moved one step along. Word matching also made odd guesses in the other direction: it gave the restaurant owner a "caregiving" skill because the text said "family restaurant".

## What I fixed in December 2026

I finished the project after the hackathon, and the matcher changed the most.

- The score is now mostly the share of the job's requirements that a person covers, with up to 10 points for how strong those skills are. Extra skills never lower it.
- The developer scores 91%, because JavaScript counts towards React and the websites count as web development.
- The caregiver scores 64%, and the app shows that a filter on formal skills alone would have given 40%. The run still stops for review, for the same good reason as before.
- "Family restaurant" is no longer caregiving.
- The server used to crash at the start, and two screens were empty. All seven apps work now, with 47 service tests and 7 browser tests.

## Where a human comes in

Any agent can ask for a human review, and the run then ends as "review needed" instead of "completed". A person can now approve or reject it with a note, and confirm or dismiss each bias finding.

It is still not every match. In the pitch we said a person reviews each one, and the app only stops when a rule raises a flag. A 0% match goes through as completed. For a system that affects who gets a job, low scores need a person as much as risky ones do.

## What I would change next

- Send low scores to review along with the flagged ones.
- Use a language model for the first step only, reading the text, and keep the scoring and compliance rules fixed so they can be audited.
- Deploy it on SAP's cloud. It has only run on my own setup so far.

*Sample data only. Updated 24 December 2026.*
