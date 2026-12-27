# Obstacle Avoider Robot (Tinkercad)

I made this obstacle avoider robot in Tinkercad as a beginner project. I could not build the physical robot because of some hardware issues, so everything is tested in simulation.

## What it does
- Moves when the path is clear (above 20 cm) and the red LED is off.
- Stops / tries to avoid when something is closer than 20 cm and the red LED turns on.

## Circuit
![Circuit]<img width="768" height="607" alt="Screenshot 2026-12-27 164310" src="https://github.com/user-attachments/assets/f0fa2550-f77c-4965-be76-573e6b5f7b08" />

![Schematic]
[obstacle avoider.pdf](https://github.com/user-attachments/files/36889759/obstacle.avoider.pdf)

##Video


https://github.com/user-attachments/assets/9502a44b-859f-4c5c-a367-830e70f1edab




## Parts & Connections
- Arduino Uno
- HC-SR04 ultrasonic sensor (Trig -> 7, Echo -> 6, VCC -> 5V, GND -> GND)
- L293D motor driver (Inputs -> 8, 9, 10, 11; VCC1 and enables -> 5V; VCC2 -> 9V battery +; GND -> GND)
- 2 DC gear motors
- 9V battery (kept separate from the 5V rail, only GND connected together)
- Red LED + 220 ohm resistor on pin 12

## What I learned
- How the L293D controls motors and changes direction.
- Keeping 5V logic power separate from the 9V motor power.
- Fixing schematic wiring issues after reviewer feedback.
