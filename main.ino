const int numButtons = 5;
const int buttonPins[numButtons] = {2, 3, 4, 5, 6};     // D2–D6 for buttons 0–4
const int relayPins[numButtons]  = {7, 8, 9, 10, 11};   // D7–D11 for relays 0–4
// If you only have 4 button positions, simply omit wiring up D6 and D11.
// This will make it 4 instead of 5 buttons.

int lastButtonState[numButtons] = {HIGH, HIGH, HIGH, HIGH, HIGH};

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < numButtons; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], LOW);  // default OFF, always have this set to off or it'll just turn on with fans on.
  }

  // Force startup state to "button 1 pressed" - I found that if I use a relay for my main power to the relay board
  // I can set it to where it's off by default, and then powering on for the speed I want works.  Otherwise, the blower is just on all the time.
  handleButtonPress(1);

  Serial.println("System Ready - Waiting for button press...");
}

void loop() {
  for (int i = 1; i < numButtons; i++) {   // start from 1 → ignore button 0
    int state = digitalRead(buttonPins[i]);

    if (lastButtonState[i] == HIGH && state == LOW) {
      handleButtonPress(i);
      delay(200); 
    }

    lastButtonState[i] = state;
  }
}

void handleButtonPress(int buttonIndex) {
  // Turn all relays off
  for (int i = 0; i < numButtons; i++) {
    digitalWrite(relayPins[i], LOW);
  }

  digitalWrite(relayPins[buttonIndex], HIGH);
  // For troubleshooting purposes, you can use
  // the serial output to see which button is being pressed
  // If you're finding something isn't lining up, you can use this to check your wiring.
  Serial.print("Button ");
  Serial.print(buttonIndex);
  Serial.println(" pressed");

  if (buttonIndex == 1) {
    Serial.println("Startup/Default: Relay 1 ON, all others OFF");
  } else {
    Serial.print("Relay ");
    Serial.print(buttonIndex);
    Serial.println(" ON, all others OFF.");
  }
}
