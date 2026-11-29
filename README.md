# Falcon-Inspired Adaptive Perching Gripper

**Abu Dhabi University · MEC 482 Introduction to Mechatronics · A3 Bird-inspired adaptive perching gripper**

A three-finger robotic gripper for bench testing on horizontal rods. A single servo winds a tendon cable around a spool, curling the hinged fingers around the perch. An Arduino Uno uses potentiometer feedback to control opening and closing.

**Prototype status** · Built and functionally bench-tested by the team. Quantitative perching results have yet to be reported here.

![SOLIDWORKS assembly showing the three-finger claw, servo housing, spool and models of the three test rods](media/claw-assembly.png)

*SOLIDWORKS model of the gripper and the 10, 20 and 30 mm test perches.*

### Additional SOLIDWORKS views

![Alternate view of the gripper assembly](media/claw-assembly-angle.png)

*Alternate view of the gripper assembly and test rods.*

![Close-up of the gripper fingers](media/claw-finger-closeup.png)

*Close-up of the hinged finger links and curved talon tips.*
## From bird talons to a robotic gripper

The project takes inspiration from the way curved bird talons close around a branch. Hinged, curved finger links reproduce the wrapping motion, and the cable acts as a tendon. One actuator drives several joints, an arrangement known as underactuation. The finger joints can conform to the perch as the cable pulls.

The early concept explored pneumatic silicone fingers. The built prototype uses articulated PETG fingers, a cable and a servo-driven spool. The team modeled the revision in SOLIDWORKS as `Claw.SLDASM`.

| Component | Role |
| --- | --- |
| Circular base and hinged fingers | Support and guide the three talon-shaped fingers in a two-against-one layout |
| Continuous-rotation servo and grooved spool | Wind or unwind the tendon cable to close the claw or release cable tension |
| Potentiometer | Measures the drive mechanism's position for opening and closing |
| Arduino Uno | Reads the potentiometer and sends direction and stop pulses to the servo |

## Arduino position control

The [serial-control sketch](firmware/sketch_nov22a/sketch_nov22a.ino) reads the potentiometer on **A0** and sends the servo signal on **D9**. During a move, it compares the measured position with the target and commands rotation in the appropriate direction. The sketch sends a stop pulse when the reading is within **±8 ADC counts** of the target or when the move exceeds the **2.5 s timeout**. The feedback variable is position.

| Serial command at 9,600 baud | Action |
| --- | --- |
| `O` | Move to the open target |
| `C` | Move to the closed target |
| `S` | Stop the current movement |
| `P` | Print the current potentiometer reading |

## Perching test

The prototype has completed a functional bench check. For the formal A3 test, the gripper must grasp and release horizontal rods of **10, 20 and 30 mm** diameter and hold a declared test mass in **at least 7 of 10 attempts per diameter**. Each trial records whether the grip held, the load at first slip, the closure time and the release time.

## Team

Khaled Alhameli · Saad Shahid · Saad Mulla · Sazzad Hosain Sayeed

## Inspiration and references

- **AydinLT00, [Soft-Robotic-Gripper](https://github.com/AydinLT00/Soft-Robotic-Gripper).** Design inspiration for using one actuator and a tendon to move three fingers.
- **Zhu et al. (2022), [Perching and Grasping Mechanism Inspired by a Bird’s Claw](https://doi.org/10.3390/machines10080656).** Technical reference on articulated and compliant bird-inspired perching mechanisms.
- **Iida et al. (2025), [Adaptive Perching and Grasping by an Aerial Robot](https://arxiv.org/abs/2503.17711).** Preprint on a single-actuator, tendon-driven three-finger design for perching and grasping.
