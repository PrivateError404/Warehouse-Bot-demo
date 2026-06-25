// --- Pin setup ---
const int RED_PIN   = 3;
const int GREEN_PIN = 4;
const int BLUE_PIN  = 5;

// --- Colors stored in a 2D array ---
// Each row = {R, G, B}
// You can add more colors easily
const int colors[][3] = {
  {255,   0,   0},   // Red
  {0,   255,   0},   // Green
  {0,     0, 255},   // Blue
  {255, 255, 255}    // White
};

// Calculate how many colors we have automatically
const int numColors = sizeof(colors) / sizeof(colors[0]);

// --- Timing variables ---
unsigned long previousMillis = 0;
const unsigned long interval = 500; // 0.5 seconds

// --- Which color index are we showing now? ---
int mode = 0;

void setup() {
  pinMode(RED_PIN,   OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN,  OUTPUT);
}

void loop() {
  unsigned long currentMillis = millis();

  // Check if it's time to change color
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Write the color at index 'mode'
    analogWrite(RED_PIN,   colors[mode][0]);
    analogWrite(GREEN_PIN, colors[mode][1]);
    analogWrite(BLUE_PIN,  colors[mode][2]);

    // Go to the next color, wrap around using modulo
    mode = (mode + 1) % numColors;
  }

  // Any other code can go here without being blocked!
}
