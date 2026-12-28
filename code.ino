
enum State {
  NORMAL,
  FAULT
};

State currentState = NORMAL;

void setup() {
  Serial.begin(9600);

  pinMode(2, INPUT_PULLUP);  // Vibration sensor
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
