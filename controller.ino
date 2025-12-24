// Teensy USB Type: Serial + Keyboard + Mouse + Joystick
// Buttons: X=20, Y=19, B=18, A=17
// Pots: x1=16, y1=15

// Button pin assignments
const int BUTTON_X = 20;
const int BUTTON_Y = 19;
const int BUTTON_B = 18;
const int BUTTON_A = 17;

// Potentiometer pins
const int POT_X1 = 16;
const int POT_Y1 = 15;

void setup() {
    // Configure button inputs with internal pullups
    pinMode(BUTTON_X, INPUT_PULLUP);
    pinMode(BUTTON_Y, INPUT_PULLUP);
    pinMode(BUTTON_B, INPUT_PULLUP);
    pinMode(BUTTON_A, INPUT_PULLUP);

    // Nothing required for analog pins
}

void loop() {
    // ----------------------
    // Read buttons
    // ----------------------
    int bx = !digitalRead(BUTTON_X);  // invert because pullup
    int by = !digitalRead(BUTTON_Y);
    int bb = !digitalRead(BUTTON_B);
    int ba = !digitalRead(BUTTON_A);

    Joystick.button(1, bx);
    Joystick.button(2, by);
    Joystick.button(3, bb);
    Joystick.button(4, ba);

    // ----------------------
    // Read analog axes
    // ----------------------
    int rawX1 = analogRead(POT_X1);   // 0–1023
    int rawY1 = analogRead(POT_Y1);

    // Map directly to HID axis range (0–1023)
    Joystick.X(rawX1);
    Joystick.Y(rawY1);

    delay(5); // keeps USB traffic sane (~200 Hz updates)
}
