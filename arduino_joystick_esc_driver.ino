#include <DIYables_LCD_I2C.h>

DIYables_LCD_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 column and 2 rows

// The throttle value is min 0, max 246; (246 is 96.5% PWM Duty Cycle, anything higher, and the ESC just stops, which is weird, but whatever.)
int min_throttle_value = 0;
int max_throttle_value = 246; // For some reason, at 247 it stops.
int throttle_value = 0;

// Defining the pins;
int throttle_PWM_pin = 11;
int throttle_input_pin = A6;

void setup() {


  // Set the pinmodes
  pinMode(throttle_PWM_pin, OUTPUT);
  pinMode(throttle_input_pin, INPUT);

  // Initialize the LCD I2C display
  lcd.init();
  lcd.backlight();
}


void loop() {
  
  int raw_analog_throttle_input = analogRead(throttle_input_pin);
  // // Constrain input to the working range to prevent negative/extrapolated outputs
  // raw_analog_throttle_input = constrain(raw_analog_throttle_input, 350, 1024);
  // // Map the constrained 550-1024 range cleanly to 0-246
  throttle_value = map(raw_analog_throttle_input, 0, 1024, 0, 246);
  // Note - for my specific motor/ESC combo, the arming output range is 80-90.
  // The sequence I observed and now use effectively: Drop to zero, hold at zero till slow beeps start.
  // Bring to slightly below half throttle, wait for beeps. Once beeps come and go, the ESC is armed.
  // Once armed, the motor starts spinning at around halfway throttle (110+ or so);


  // Print current throttle value
  lcd.setCursor(0, 0);
  char line_print_buffer[16];
  sprintf(line_print_buffer, "Throttle %d", throttle_value);
  lcd.print(line_print_buffer);


  // Output the throttle
  analogWrite(throttle_PWM_pin, throttle_value);
}


