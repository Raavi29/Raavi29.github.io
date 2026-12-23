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
4. **Inclusive Matching** scores the fit. Formal skills carry 40% of the weight, transferable skills 35% and informal skills 25%.
5. **Employer Readiness** reads the job posting for biased wording, such as "young and energetic" or "native speaker", and scores the employer.
6. **Compliance** checks seven rules, including whether the profile is active and whether serious bias findings were reviewed.

Every agent run is saved with its input, output, confidence and flags. If one agent fails, the error is recorded and the rest continue.

It is built on SAP's Cloud Application Programming Model in Node.js, with a data model of 15 entities and SAP Fiori apps on top. We built the prototype in SAP Business Application Studio.

## They are rules, not a language model

"Agent" suggests an LLM, so I want to be clear. Each agent runs fixed logic: pattern matching and weighted scores. Every one keeps its decision inside a single function with a defined input and output, so a model could replace it later without changing the rest. For a demo in front of judges, fixed rules also meant the same input always gave the same answer.

## What it does on the sample data

Two of the sample profiles, run through the pipeline, show what works and what does not.

**The caregiver.** This person is CPR certified and wants a healthcare assistant job. The pipeline finds five more skills in the text and scores the match at 77%. Then it stops for review: the profile is marked inactive, and the compliance agent reads that as missing consent. A good match does not override a missing yes, and it should not.

**The developer.** This one is self-taught, has built three websites and is comfortable with React. The Software Developer job asks for JavaScript, React and web development. The score is 28%. The matcher sees JavaScript and misses the rest, because React never makes it from the text into the skill list. Knowing Python then lowers the score, because the job does not mention it.

That second result is the same keyword problem the project set out to fix, moved one step along. Word matching also makes odd guesses in the other direction: it gave the restaurant owner a "caregiving" skill because the text said "family restaurant".

## Where a human comes in

Any agent can ask for a human review, and the run then ends as "review needed" instead of "completed". It is not every match. In the pitch we said a person reviews each one, and the prototype only stops when a rule raises a flag. The developer's 28% went through as completed. For a system that affects who gets a job, low scores need a person as much as risky ones do.

## What I would change

- Count skills that the job does not ask for as neutral, so that knowing more never lowers a score.
- Use a language model for the first step only, reading the text, and keep the scoring and compliance rules fixed so they can be audited.
- Send low scores to review along with the flagged ones.
- Repair the automated tests. The test file in the repository has syntax errors, so it does not run.

*Hackathon prototype, sample data only. Updated 23 December 2026.*
