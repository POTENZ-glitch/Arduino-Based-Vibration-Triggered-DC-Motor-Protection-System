# Arduino-Based Vibration-Triggered DC Motor Protection System

## Project overview

This project demonstrates a basic vibration-triggered motor protection
system built around an Arduino Uno R3. When vibration is detected, the
system disables the DC motor through an L293D motor driver, activates a
buzzer, and keeps the fault condition latched until a manual reset is
pressed.

The control logic is implemented as a **two-state Finite State Machine
(FSM)**.

## Interactive simulation

[Open the Tinkercad
simulation](https://www.tinkercad.com/things/87VIImLIvkM-vibration-controlled-motor-protection-fsm?sharecode=A6hxTbQtM5ZZFFWRJbFY1jBXnVjt8LBqFI3YfsGJV-8)

### Important simulation note: pushbutton replaces the vibration sensor

The physical prototype uses an **SW-18020P vibration switch** as the
vibration input. In the Tinkercad simulation, that vibration sensor has
been **replaced with a pushbutton**.

This substitution is intentional: the pushbutton provides a convenient
way to manually trigger the same digital input event that the vibration
switch would produce in the physical circuit. Pressing it simulates a
vibration-detection event and causes the FSM to enter the `FAULT` state.

**The pushbutton in the simulation is not the actual vibration sensor,
and the simulation does not reproduce the physical behaviour or
sensitivity of the SW-18020P.** It demonstrates the circuit logic and
state transitions, not real vibration measurement.

## Hardware components

-   Arduino Uno R3
-   SW-18020P mechanical vibration switch (physical prototype)
-   L293D motor-driver IC
-   Brushed DC motor
-   Buzzer
-   Manual reset pushbutton
-   Breadboard, jumper wires and suitable power supply

## Pin configuration

  -----------------------------------------------------------------------
  Arduino pin             Connection              Function
  ----------------------- ----------------------- -----------------------
  D2                      SW-18020P output        Vibration/fault input
                          (physical build);       
                          simulation trigger      
                          pushbutton              

  D3                      L293D enable input      Motor-driver enable
                          (1,2EN)                 

  D4                      Buzzer control          Fault alarm

  D5                      Manual reset pushbutton Reset input
  -----------------------------------------------------------------------

Both D2 and D5 are configured with `INPUT_PULLUP`. Their inputs are
therefore active-LOW: the input reads `LOW` when the corresponding
switch connects the pin to GND.

## FSM operation

The program uses two states:

  State      Motor enable (D3)   Buzzer (D4)
  ---------- ------------------- -------------
  `NORMAL`   HIGH --- enabled    LOW --- off
  `FAULT`    LOW --- disabled    HIGH --- on

State transitions:

-   `NORMAL` → `FAULT`: D2 reads `LOW` (vibration event on the physical
    circuit; simulated trigger-button press in Tinkercad).
-   `FAULT` → `NORMAL`: D5 reads `LOW` (manual reset button pressed).
-   Without a transition input, the FSM remains in its current state.

If the vibration input remains active when reset is pressed, the next
pass through `loop()` can detect it again and return the system to
`FAULT`.

## Arduino code

``` cpp
enum State {
  NORMAL,
  FAULT
};

State currentState = NORMAL;

void setup() {
  Serial.begin(9600);

  pinMode(2, INPUT_PULLUP);  // Vibration sensor / simulation trigger
  pinMode(3, OUTPUT);        // Motor enable
  pinMode(4, OUTPUT);        // Buzzer
  pinMode(5, INPUT_PULLUP);  // Reset button

  digitalWrite(3, HIGH);
  digitalWrite(4, LOW);
}

void loop() {
  switch (currentState) {

    case NORMAL:
      digitalWrite(3, HIGH);
      digitalWrite(4, LOW);

      if (digitalRead(2) == LOW) {
        currentState = FAULT;
      }
      break;

    case FAULT:
      digitalWrite(3, LOW);
      digitalWrite(4, HIGH);

      if (digitalRead(5) == LOW) {
        currentState = NORMAL;
      }
      break;
  }
}
```

## What the project demonstrates

-   Digital sensor/switch interfacing with `INPUT_PULLUP`
-   A latched fault response
-   Finite-state-machine programming using `enum` and `switch-case`
-   Motor control through the L293D enable input
-   Audible fault indication and manual reset
-   Separation of normal operation and fault-handling logic

## Scope and limitations

The SW-18020P is a **mechanical vibration switch**, not an
accelerometer. It detects vibration-related contact events; it does not
provide quantitative acceleration, vibration amplitude, displacement or
frequency measurements.

This is an educational motor-protection demonstration. It is not a
safety-certified protection system, predictive-maintenance solution or
quantitative condition-monitoring instrument.

When the L293D enable input is LOW, the driver output stage is disabled;
the motor will generally coast rather than being actively braked. Actual
motor supply and common-ground requirements must be observed in the
physical circuit.

The Tinkercad simulation uses a pushbutton in place of the vibration
switch, so it validates the event-driven FSM logic but does not validate
the physical sensor's response, mounting, sensitivity or reliability.

## Evidence

-   **Simulation:** [Tinkercad
    circuit](https://www.tinkercad.com/things/87VIImLIvkM-vibration-controlled-motor-protection-fsm?sharecode=A6hxTbQtM5ZZFFWRJbFY1jBXnVjt8LBqFI3YfsGJV-8)
-   **Physical prototype:** Add photographs of the assembled hardware
    here, if available.
-   **Documentation:** Refer to the accompanying project report for the
    detailed working principle, pin configuration, testing procedure and
    viva questions.
