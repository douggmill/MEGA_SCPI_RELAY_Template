const int BUFFER_SIZE = 64;
char USB_UART[BUFFER_SIZE];
int inputIndex = 0;  // Global used in handleComms() command line functions.
const char deviceName[] = "SCPI_Arduino_MEGA_R1";

const char helpMenu[] = "--------------------------------------------------------\n\r"
                        "|                       HELP MENU                      |\n\r"
                        "--------------------------------------------------------\n\r"
                        "*idn = get Identification Number.\n\r"
                        "relay,1,1 = csv for relay number and state control.\n\r";




void setupSerial() {

  Serial.begin(115200);
  Serial.setTimeout(1);  // Arduino Serial comunication is a blocking function, set time out low to speed up coms
}

///////////////////////////////////////////////////////////////////
////////////////////////Read serial data in////////////////////////
////////Avoiding using Strings with older Arduino products/////////
///////////////////////////Use char types//////////////////////////
///////////////////////////////////////////////////////////////////

void handleComms() {
  while (Serial.available()) {
    char ch = (char)Serial.read();

    if (ch == '\n' || ch == '\r') {   // End of command
      if (inputIndex > 0) {           // Only process if there's input
        USB_UART[inputIndex] = '\0';  // Null-terminate

        ///////////////////////////////////////////////////////////////////
        ///////////////////////////Command Lines///////////////////////////
        ///////////////////////////////////////////////////////////////////

        if (strcmp(USB_UART, "help") == 0) {
          Serial.println(helpMenu);

        } else if (strcmp(USB_UART, "*idn") == 0) {
          Serial.println(deviceName);

        } else if (strncmp(USB_UART, "relay,", 6) == 0) {  // Parse the relay command: relay,<relay_number>,<relay_state>

          char* token = USB_UART + 6;              // Pointer to the part after "relay,"
          char* relayNumStr = strtok(token, ",");  // Get relay number
          char* relayStateStr = strtok(NULL, ",");

          if (relayNumStr != NULL && relayStateStr != NULL) {
            int relay_number = atoi(relayNumStr);
            bool relay_state = (atoi(relayStateStr) != 0);
            // Serial.println(relay_number);
            // Serial.println(relay_state);
            write_relay_pin(relay_number, relay_state);
          }

        } else if (strncmp(USB_UART, "allOnn", 6) == 0) {  // Turn all relays off
          write_relay_all_on();

        } else if (strncmp(USB_UART, "allOff", 6) == 0) {  // Turn all relays off
          write_relay_all_off();

        } else if (strncmp(USB_UART, "allEvn", 6) == 0) {  // Turn all relays off
          write_relay_all_even(HIGH);

        } else if (strncmp(USB_UART, "allOdd", 6) == 0) {  // Turn all relays off
          write_relay_all_odd(HIGH);

        } else if (strncmp(USB_UART, "cycle1", 6) == 0) {  // Turn all relays off
          cycle_relays_once(500);


          ///////////////////////////////////////////////////////////////////////////
          ////////////////////////Command Line Error Checking////////////////////////
          ///////////////////////////////////////////////////////////////////////////

        } else {
          // Serial.println("1");
          // Serial.print("Unknown command: ");
          // Serial.println(USB_UART);
          // Do nothing if error occurs
        }

        inputIndex = 0;  // Reset for next command
        memset(USB_UART, 0, BUFFER_SIZE);
      }
    } else {

      if (inputIndex < BUFFER_SIZE - 1) {  // Store character into buffer if space allows
        USB_UART[inputIndex++] = ch;
      } else {
        Serial.println("Error: Buffer overflow");

        ///////////////////////////////////////////////////////////////////////////
        ////////////////////////Command Line Reset/////////////////////////////////
        ///////////////////////////////////////////////////////////////////////////

        inputIndex = 0;
        memset(USB_UART, 0, BUFFER_SIZE);
      }
    }
  }
}
