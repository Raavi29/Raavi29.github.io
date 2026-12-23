# Saheli: paid work for women who cannot leave home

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

The app is a website with five roles: worker, factory, shop, customer and administrator. The version on GitHub was finished in December 2026, after the hackathon.

- **Factory work.** A factory posts a job with the number of pieces, the rate and a deadline. A worker takes it and sends a photo when it is done. The factory approves it or sends it back with a reason.
- **Shops.** A customer buys from several shops in one cart, each shop accepts its own order, and a Saheli delivers it.
- **The score.** It is counted from finished work, and her page shows which work it came from.
- **Language.** The interface switches between Hindi and English, and voice commands turn "order honey" or "शहद ऑर्डर करो" into an action.

React in front, Node.js and Express behind, and one SQLite file. The colony map uses Leaflet and OpenStreetMap, so it needs no paid map key.

![A worker's page: factory work, deliveries and the score. Demo data](posts/images/saheli-my-work.jpg)

![The administrator's page. The names and figures are demo data](posts/images/saheli-admin-dashboard-2.jpg)

## What is not real

The people, orders, earnings and survey answers are demo data. No money moves, because no payment company is connected. The WhatsApp chat is a written example of the idea, not a live bot. The totals on screen are counted from the database, so they change as the app is used.

## Three bugs from the hackathon version

The first code was written to a hackathon deadline. Tested again in December 2026, it had three problems that had to be fixed before any real person could use it. All three are fixed in the version on GitHub.

- **Any worker could approve any task.** The server checked that the caller was a worker, but not whose task it was. Now only the factory that posted the job can approve it.
- **The server trusted the price it was sent.** The order total came from the browser. Now it is calculated from the products table, and a price sent by the browser is ignored.
- **The worker list was public.** The map returned names, areas and phone numbers with no login. Now only the administrator can see them.

The role checks did work where they existed. The gap was between "what role are you?" and "is this yours?", and only the second question protects one worker from another.

## What I took from it

The hard part of Saheli is trust, not software. A business has to trust a stranger's work, and a woman has to trust that she will be paid. A score helps with the first. For the second, the approval step has to be something nobody can tamper with, which is why that first bug bothered me the most.

*Hackathon project, finished afterwards. Updated 24 December 2026.*
