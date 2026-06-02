// SCPI_Arduino_MEGA_Template
// Rev1
// Doug Gammill
// 4/14/26


//---------------------function prototypes------------------------//

void setupSerial();  //USB UART
void setup_relay_pins(); // relay pins

//---------------------initialize objects-------------------------//
// none yet


void setup() {

  setupSerial();  // check serial.ino for baud rate
  setup_relay_pins();

}

void loop() {

  handleComms(); // cmd lines

}