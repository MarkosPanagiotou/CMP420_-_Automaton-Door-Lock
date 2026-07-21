/*
  AUTOMATON DOOR LOCK - FINAL PROJECT
  DFA accepts sequences that end with "ABA"

  Pins kept from the example project:
  Button A   -> D2
  Button B   -> D4
  Green LED  -> D8
  Red LED    -> D12

  You can test in TWO ways:
  1) With the physical buttons
  2) By typing A and B in the Serial Monitor

  After 2 seconds without new input:
  - If the sequence ends in ABA -> GREEN LED ON (ACCEPT)
  - Otherwise                  -> RED LED ON (REJECT)

  Send R in Serial Monitor to reset.
*/

const int BUTTON_A = 2;
const int BUTTON_B = 4;

const int GREEN_LED = 8;
const int RED_LED = 12;

enum State {
  Q0,
  Q1,
  Q2,
  Q3
};

State currentState = Q0;

unsigned long lastInputTime = 0;
const unsigned long CHECK_DELAY = 2000;

bool hasInput = false;
bool resultShown = false;

// For detecting a single button press
bool lastButtonA = LOW;
bool lastButtonB = LOW;

void setup() {
  // IMPORTANT:
  // This matches the external-resistor wiring style from the example project.
  pinMode(BUTTON_A, INPUT);
  pinMode(BUTTON_B, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  Serial.begin(9600);

  resetSystem();

  Serial.println("=== AUTOMATON DOOR LOCK ===");
  Serial.println("DFA accepts sequences ending in ABA");
  Serial.println();
  Serial.println("Test options:");
  Serial.println("1) Press physical A/B buttons");
  Serial.println("2) Type A or B in Serial Monitor");
  Serial.println();
  Serial.println("Wait 2 seconds after the last input.");
  Serial.println("Type R to reset.");
  Serial.println();
}

void loop() {
  readPhysicalButtons();
  readSerialInput();

  // Auto-check after 2 seconds of no new input
  if (hasInput && !resultShown && millis() - lastInputTime >= CHECK_DELAY) {
    showResult();
    resultShown = true;
  }
}

void readPhysicalButtons() {
  bool currentA = digitalRead(BUTTON_A);
  bool currentB = digitalRead(BUTTON_B);

  // Detect rising edge: LOW -> HIGH
  if (!resultShown && currentA == HIGH && lastButtonA == LOW) {
    processInput('A');
    delay(30);
  }

  if (!resultShown && currentB == HIGH && lastButtonB == LOW) {
    processInput('B');
    delay(30);
  }

  lastButtonA = currentA;
  lastButtonB = currentB;
}

void readSerialInput() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    // Ignore line endings and spaces
    if (c == '\n' || c == '\r' || c == ' ') {
      continue;
    }

    c = toupper(c);

    if (c == 'R') {
      resetSystem();
      Serial.println();
      Serial.println("RESET -> New sequence");
      Serial.println();
      continue;
    }

    if (!resultShown && (c == 'A' || c == 'B')) {
      processInput(c);
    }
  }
}

void processInput(char symbol) {
  switch (currentState) {
    case Q0:
      currentState = (symbol == 'A') ? Q1 : Q0;
      break;

    case Q1:
      currentState = (symbol == 'A') ? Q1 : Q2;
      break;

    case Q2:
      currentState = (symbol == 'A') ? Q3 : Q0;
      break;

    case Q3:
      currentState = (symbol == 'A') ? Q1 : Q2;
      break;
  }

  hasInput = true;
  resultShown = false;
  lastInputTime = millis();

  Serial.print("Input: ");
  Serial.print(symbol);
  Serial.print(" -> State: ");
  printState();
}

void showResult() {
  Serial.println();
  Serial.println("----------------");

  if (currentState == Q3) {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    Serial.println("ACCEPT");
    Serial.println("Sequence ends in ABA");
    Serial.println("GREEN LED ON");
  } else {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    Serial.println("REJECT");
    Serial.println("Sequence does NOT end in ABA");
    Serial.println("RED LED ON");
  }

  Serial.println("Type R to reset and try again.");
  Serial.println("----------------");
}

void resetSystem() {
  currentState = Q0;
  hasInput = false;
  resultShown = false;
  lastInputTime = 0;

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
}

void printState() {
  switch (currentState) {
    case Q0:
      Serial.println("Q0");
      break;
    case Q1:
      Serial.println("Q1");
      break;
    case Q2:
      Serial.println("Q2");
      break;
    case Q3:
      Serial.println("Q3 (ACCEPT state)");
      break;
  }
}