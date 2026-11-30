# Falcon-Inspired Adaptive Perching Gripper

**Abu Dhabi University · MEC 482 Introduction to Mechatronics · Project A3**

A three-finger robotic gripper designed to grasp and release horizontal rods. A single servo turns a spool that pulls a tendon cable, curling the hinged fingers around the perch. An Arduino Uno controls the gripper using potentiometer feedback and supports manual operation and ultrasonic-triggered closing.

**Prototype status** · The team built and functionally bench-tested the prototype. Quantitative perching results have yet to be reported here.

![SOLIDWORKS assembly showing the three-finger claw, servo housing, spool, and perch rods](media/claw-assembly.png)

*SOLIDWORKS model of the gripper and the 10, 20, and 30 mm test perches.*

### Additional SOLIDWORKS views

![Alternate view of the gripper assembly](media/claw-assembly-angle.png)

*Alternate view of the gripper assembly and test rods.*

![Close-up of the gripper fingers](media/claw-finger-closeup.png)

*Close-up of the hinged finger links and curved talon tips.*

## From bird talons to a robotic gripper

The design takes inspiration from how bird talons curl around a branch. The curved finger links reproduce that wrapping motion, and the cable acts like a tendon. One servo moves several finger joints through the cable. This is called **underactuation**.

The early concept explored pneumatic silicone fingers. The built design uses articulated PETG fingers, a cable, and a servo-driven spool. The main SOLIDWORKS assembly is `Claw.SLDASM`.

## Hardware

| Component | Arduino connection | Role |
| --- | --- | --- |
| Circular base and hinged PETG fingers | — | Support three curved fingers in a two-against-one layout |
| Continuous-rotation servo and spool | D9 | Wind or unwind the tendon cable |
| Potentiometer | A0 | Measure the drive mechanism's position |
| Three force-sensitive resistors (FSRs) | A1, A2, A3 | Detect contact while the gripper closes |
| Ultrasonic sensor | D5 trigger, D6 echo | Detect a nearby object in automatic mode |
| Open and close pushbuttons | D2 open, D3 close | Control the gripper without the Serial Monitor |
| Arduino Uno | — | Read sensors and buttons and command the servo |

## Arduino control

[View the Arduino sketch](firmware/sketch_nov22a/sketch_nov22a.ino)

- **Manual operation.** A short press of the **Open** button moves the gripper toward its open position. A short press of the **Close** button moves it toward its closed position.
- **Automatic closing.** Hold the **Open** button for **2 seconds** to arm automatic mode. The Arduino starts one closing attempt after three consecutive ultrasonic readings between **3 and 10 cm**.
- **Contact detection.** During closing, the Arduino checks all three FSRs. It stops the servo when any one sensor reaches **25 ADC counts** on two consecutive readings. These are raw sensor readings used to detect contact.
- **Position feedback.** The Arduino compares the potentiometer reading with the open or closed target. It stops movement within **±8 ADC counts** of the target, after a **3.5-second movement timeout**, or if the position reading is outside the configured range.

### Serial Monitor commands

Set the Serial Monitor to **9,600 baud**.

| Command | Action |
| --- | --- |
| `O` | Open the gripper |
| `C` | Close the gripper |
| `S` | Stop movement and disable automatic mode |
| `A` | Arm automatic closing |
| `P` | Print the current potentiometer reading |
| `F` | Print all three FSR readings |
| `D` | Print the latest ultrasonic distance reading |
| `R` | Clear the software fault flag and disable automatic mode while the motor is idle |

## Perching test

The prototype completed a functional bench check. For formal A3 testing, the gripper must grasp and release horizontal rods of **10, 20, and 30 mm** diameter and hold a declared test mass in **at least 7 of 10 attempts on each diameter**.

The test plan calls for recording grasp success, the load at first slip, closure time, and release time.

## Team

Khaled Alhameli · Saad Shahid · Saad Mulla · Sazzad Hosain Sayeed

## Inspiration and references

- **AydinLT00.** Design inspiration for using a tendon and a single actuator to move three fingers. [Soft-Robotic-Gripper](https://github.com/AydinLT00/Soft-Robotic-Gripper)
- **Zhu et al. (2022).** Technical reference on articulated and compliant bird-inspired perching mechanisms. [Perching and Grasping Mechanism Inspired by a Bird’s Claw](https://doi.org/10.3390/machines10080656)
- **Iida et al. (2025).** Preprint on a single-actuator, tendon-driven three-finger gripper for perching and grasping. [Adaptive Perching and Grasping by an Aerial Robot](https://arxiv.org/abs/2503.17711)

- **AydinLT00, [Soft-Robotic-Gripper](https://github.com/AydinLT00/Soft-Robotic-Gripper).** Design inspiration for using one actuator and a tendon to move three fingers.
- **Zhu et al. (2022), [Perching and Grasping Mechanism Inspired by a Bird’s Claw](https://doi.org/10.3390/machines10080656).** Technical reference on articulated and compliant bird-inspired perching mechanisms.
- **Iida et al. (2025), [Adaptive Perching and Grasping by an Aerial Robot](https://arxiv.org/abs/2503.17711).** Preprint on a single-actuator, tendon-driven three-finger design for perching and grasping.
