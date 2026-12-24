# Green Light: adaptive traffic signals for Smart India Hackathon 2025

## The project

Green Light is an adaptive traffic-signal system. Team Void Pointers, six students from DBS Global University, built it for Smart India Hackathon 2025 and reached the national finals at IIIT Dharwad. I was the primary presenter. I built the frontend and the SUMO simulations.

## How it works

The final code is about 3,400 lines of Python. It detects vehicles in camera feeds with a YOLO model, tracks them with an IoU matcher and a Kalman filter, and passes the result to a decision engine and a risk evaluator. The evaluator weighs five behaviours: gap insertion, side cutting, wrong-way driving, red-light jumping and speeding. It then recommends extending the green phase, raising an alert or an emergency stop. The system also has emergency-vehicle detection, a FastAPI server with one engine per camera, a threaded multi-camera manager and a WebSocket viewer. The code includes the SUMO network, routes, detectors and signal plan.

## The detector

As a team we trained a YOLOv5l model for 50 epochs at 640 px on the India Driving Dataset, with 31,569 training and 10,225 validation images and 15 classes, including autorickshaws and riders. The last of three training runs reached precision 0.78, recall 0.35 and mAP@0.5 of 0.40 on validation.

![Precision and recall of the final model on the validation set](posts/images/green-light-pr-curve.png)

Recall is the weak point. At 0.35, the model misses about two in three labelled objects in the validation images. For a traffic signal that matters more than precision does, because a queue that nobody counts gets no green time.

## The four hours before the demo

With about four hours left, the team's work was falling apart. My mentor asked me to build a SUMO simulation that showed the team's model. I had never used SUMO and knew only basic terminal commands. I read up on the commands that control SUMO, got it running, and it worked well. My professor was proud of it.

## Does it save time?

For a long time I could not answer this. The hackathon simulation showed the system working and measured nothing. So in December 2026 I finished the backend and ran the fair test: the same SUMO traffic, once with fixed timers and once with the adaptive signal, for ten one-hour runs each.

Average waiting time per vehicle:

- Fixed timer, 30 seconds each way: 12.8 s
- Best of 25 fixed timers, 10 seconds each way: 7.5 s
- SUMO's own actuated signal: 6.5 s
- **Green Light: 5.9 s**

That is 54% less waiting than the 30-second timer. Against the best fixed timer it is 21% less, and that is the fairer number, for nobody should be proud of beating a badly set clock.

These are simulation results for one junction. Green Light has not run on a real road, and it has never controlled a real light. The trained detector has no ambulance class either, so emergency priority works only in the simulation.

## What runs now

The backend and the dashboard work together. A simulated junction stands in for the camera, so the whole thing runs on a laptop with no camera and no GPU. Counting, forecasting and the signal decisions are the same code in both cases.

![The dashboard showing the simulated junction](posts/images/green-light-dashboard.jpg)

## Where the code is

- Detection, tracking, decision engine and SUMO files: [Raavi29/SIH-2025](https://github.com/Raavi29/SIH-2025)
- React dashboard: [Raavi29/Green_Light_Team_Void_Pointers](https://github.com/Raavi29/Green_Light_Team_Void_Pointers)

*Updated 24 December 2026.*
