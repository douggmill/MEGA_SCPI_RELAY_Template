const int Relay1 = 30;  // pin numbers
const int Relay2 = 29;
const int Relay3 = 28;
const int Relay4 = 27;
const int Relay5 = 26;
const int Relay6 = 25;
const int Relay7 = 24;
const int Relay8 = 23;
const int Relay9 = 2;
const int Relay10 = 3;
const int Relay11 = 4;
const int Relay12 = 5;
const int Relay13 = 6;
const int Relay14 = 7;
const int Relay15 = 8;
const int Relay16 = 9;
const int Relay17 = 54;
const int Relay18 = 55;
const int Relay19 = 56;
const int Relay20 = 57;
const int Relay21 = 58;
const int Relay22 = 59;
const int Relay23 = 60;
const int Relay24 = 61;
const int Relay25 = 51;
const int Relay26 = 50;
const int Relay27 = 49;
const int Relay28 = 48;
const int Relay29 = 47;
const int Relay30 = 46;
const int Relay31 = 45;
const int Relay32 = 44;

// Array of relay pin numbers
const int relayPins[32] = {
  Relay1, Relay2, Relay3, Relay4, Relay5, Relay6, Relay7, Relay8,
  Relay9, Relay10, Relay11, Relay12, Relay13, Relay14, Relay15, Relay16,
  Relay17, Relay18, Relay19, Relay20, Relay21, Relay22, Relay23, Relay24,
  Relay25, Relay26, Relay27, Relay28, Relay29, Relay30, Relay31, Relay32
};

void setup_relay_pins() {
  for (int i = 0; i < 32; i++) {
    pinMode(relayPins[i], OUTPUT);
  }
}

void write_relay_all_even(bool state) {
  for (int i = 1; i < 32; i += 2) {  // start at index 1 (Relay2)
    digitalWrite(relayPins[i], state);
  }
}

void write_relay_all_odd(bool state) {
  for (int i = 0; i < 32; i += 2) {  // start at index 0 (Relay1)
    digitalWrite(relayPins[i], state);
  }
}
void write_relay_pin(int relay_number, bool relay_state) {
  if (relay_number >= 1 && relay_number <= 32) {
    digitalWrite(relayPins[relay_number - 1], relay_state);
  }
}


void write_relay_all_off() {
  for (int i = 0; i < 32; i++) {
    digitalWrite(relayPins[i], LOW);  // or 0
  }
}

void write_relay_all_on() {
  for (int i = 0; i < 32; i++) {
    digitalWrite(relayPins[i], HIGH);  // or 0
  }
}

void cycle_relays_once(int delay_ms) {
  for (int i = 0; i < 32; i++) {
    digitalWrite(relayPins[i], HIGH);  // turn ON current relay
    delay(delay_ms);

    digitalWrite(relayPins[i], LOW);   // turn it OFF
    delay(delay_ms);
  }
}
