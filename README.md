# Reaction Timer Game

A microcontroller-based Reaction Timer Game developed using **Arduino libraries** and **Register-Level Programming (AVR C)**.

The objective of this project is to measure how quickly a player reacts to an LED signal after a random waiting period. The project was implemented separately using two programming approaches to understand the difference between high-level hardware abstraction and direct microcontroller register manipulation.

**Don't Miss Out to watch both codes done using Arduino libraries and Register-Level Programming.**

## Project Overview

1. The game starts when the player presses the push button.
2. The system waits for a randomly generated time between 2 and 5 seconds.
3. The LED turns ON after the waiting period.
4. The player must press the button as quickly as possible.
5. The reaction time is calculated and displayed in milliseconds.
6. The best reaction time is stored during the game.
7. Pressing the button before the LED turns ON results in a false start, and the round restarts.

## Hardware / Simulation Setup

- Microcontroller: ATmega328P (Arduino Uno)
- LED: Connected to PB0 (Digital Pin 8)
- Push Button: Connected to PD2 (Digital Pin 2)
- Internal Pull-up Resistor: Enabled for the push button
- Serial Monitor: Used to display game results

## Project Implementations

### 1. Arduino Library Implementation

This version uses the Arduino framework and its built-in functions for hardware control and timing.

**Concepts used:**
- `pinMode()` for GPIO configuration
- `digitalWrite()` and `digitalRead()` for LED and button control
- `millis()` for non-blocking time measurement
- `random()` and `randomSeed()` for random waiting periods
- State machine using `enum` and `switch-case`
- Serial communication using `Serial`

### 2. Register-Level Implementation

This version directly accesses the ATmega328P hardware registers using AVR C.

**Concepts used:**
- GPIO configuration using `DDRB`, `DDRD` and `PORTD`
- Pin monitoring using `PIND`
- Timer1 configuration using `TCCR1A`, `TCCR1B` and `TCNT1`
- Timer1 overflow interrupt using `TIMSK1`
- Interrupt Service Routine (ISR)
- Global interrupt control using `cli()` and `sei()`
- SREG for saving and restoring interrupt status
- UART configuration using `UCSR0A`, `UCSR0B`, `UCSR0C` and `UBRR0`
- Pseudorandom number generation using a Linear Congruential Generator (LCG)

## 3. Key Learning Outcomes

- Understanding the difference between Arduino library functions and direct register-level programming.
- Understanding GPIO configuration and internal pull-up resistors.
- Implementing non-blocking timing logic.
- Working with 16-bit hardware timers and extending timer measurements using overflow interrupts.
- Understanding interrupt handling.
- Configuring UART communication without using the Arduino Serial library.
- Implementing a state machine for controlling game operation.
- Understanding pseudorandom number generation in embedded C.

## 4. Technologies Used

- C / Embedded C
- Arduino Framework
- ATmega328P
- Timer1 and UART
- Tinkercad Simulation
## 5. Tinkercad Simulation
Click the link to view simulation:
https://www.tinkercad.com/things/ikxSKIUM4rZ-reaction-timer-game?sharecode=X6P73AL1tppVxQAWoLz7Dh9_GwSnjoPIfb5evc6g5o8

**Project Goal:** To gain practical experience in embedded systems by implementing the same application using both high-level Arduino libraries and low-level register manipulation.
