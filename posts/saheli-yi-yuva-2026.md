# Saheli: a WhatsApp-first marketplace for homebound women

## The problem

Selaqui, near Dehradun, has factories that need small jobs done: assembling pen caps, labelling bottles, checking stitching. A few streets away are women who want paid work and cannot leave home for a full shift. Saheli connects the two.

I led a team of five at the CII Yi Yuva hackathon, and we reached the national grand finale in 2026.

Code: [Raavi29/saheli](https://github.com/Raavi29/saheli)

## How it is meant to work

1. A woman joins over WhatsApp with her name and her block. There is no new app to install.
2. She is offered a job with the quantity, the pay per piece and the deadline, and replies yes or no.
3. She does the work at home and sends a photo as proof.
4. Someone checks the proof, and the payout goes to her over UPI.
5. Her trust score rises with finished work, which gives a business a reason to hand a job to someone it has not met.

Local shops can also list products, and a Saheli can earn by delivering orders in her own colony.

## What we built

The prototype is a web app with five roles: administrator, business owner, factory, worker and customer.

- **Backend:** Node.js and Express with a SQLite database of ten tables, covering users, workers, products, orders, piece-work tasks, deliveries and survey answers. Login uses bcrypt password hashes and JWT tokens, with a rate limit on attempts.
- **Frontend:** React, with a colony map built on Leaflet and OpenStreetMap, so it needs no paid map key.
- **Language:** the interface switches between Hindi and English. Voice commands use the browser's speech recognition, set to Indian Hindi or Indian English, and match words like "काम" or "map" to a screen.

![The login screen in Hindi, with one-tap demo accounts for each role](posts/images/saheli-login-hindi.jpg)

![The administrator dashboard. The names and figures are demo data](posts/images/saheli-admin-dashboard.jpg)

## What is simulated

The WhatsApp conversation is a scripted demo inside the web app, not a live bot. The UPI and card payments are screens with no payment behind them. The trust scores, the revenue chart and the people are seeded demo data. The database, the login and the order and task flows are real and run locally.

## What a security review of it found

The code was written to a hackathon deadline. Tested again in December 2026, it has three problems that have to be fixed before any real person uses it:

- **Any worker can approve any task.** The server checks that the caller is a worker, but not that the task is hers. A worker account could mark someone else's job as approved. This is broken access control, and it sits on the step that decides who gets paid.
- **The server trusts the price it is sent.** The order total and the item prices come from the browser. They should be calculated from the products table.
- **The worker list is public.** The map's endpoint returns names, areas and phone numbers with no login. With real users that would expose the people the platform is supposed to protect.

The role checks do work where they exist: a worker who asks for the admin statistics is refused. The gap is between "what role are you?" and "is this yours?", and only the second question protects one worker from another.

## What I took from it

The hard part of Saheli is trust, not software. A business has to trust a stranger's work, and a woman has to trust that she will be paid. A score helps with the first. For the second, the approval step has to be something nobody can tamper with, which is why that first bug bothers me the most.

*Hackathon prototype. Updated 23 December 2026.*
