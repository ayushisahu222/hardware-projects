#include <LedControl.h>

// Pins: DIN = 11, CLK = 13, CS = 10, 1 module
LedControl lc = LedControl(11, 13, 10, 1);

// Set this to the current hour (0-23) when you upload (6 PM = 18)
int startHour = 18; 

// Set to true to cycle through all 4 icons every 5 seconds for testing!
bool DEMO_MODE = true; 

// --- 8x8 BITMAPS ---
byte coffee1[8] = {
  B00100100, B00010010, B00100100, B00000000,
  B01111110, B01111101, B01111110, B00111100
};
byte coffee2[8] = {
  B00010010, B00100100, B00010010, B00000000,
  B01111110, B01111101, B01111110, B00111100
};

byte food1[8] = {
  B00101000, B00010100, B00101000, B00000000,
  B11111111, B01111110, B00111100, B00011000
};
byte food2[8] = {
  B00010100, B00101000, B00010100, B00000000,
  B11111111, B01111110, B00111100, B00011000
};

byte dog1[8] = {
  B00000011, B00000111, B10000110, B01111110,
  B01111110, B01000010, B10000001, B00000000
};
byte dog2[8] = {
  B00000011, B00000111, B01000110, B01111110,
  B01111110, B00100100, B00100100, B00000000
};

byte moon1[8] = {
  B00111000, B01100010, B11000000, B11000000,
  B11000000, B11000000, B01100100, B00111000
};
byte moon2[8] = {
  B00111000, B01100000, B11000100, B11000000,
  B11000000, B11000010, B01100000, B00111000
};

int lastMode = -1;
unsigned long lastFrameTime = 0;
bool showFrame1 = true;

void drawBitmap(byte bitmap[8]) {
  for (int row = 0; row < 8; row++) {
    byte newRow = 0;
    for (int col = 0; col < 8; col++) {
      // Check if pixel at (row, col) is ON, then map it 90° clockwise
      if (bitRead(bitmap[7 - col], 7 - row)) {
        bitSet(newRow, 7 - col);
      }
    }
    lc.setRow(0, row, newRow);
  }
}

void setup() {
  lc.shutdown(0, false);   // Wake up the MAX7219
  lc.setIntensity(0, 4);   // Brightness: 0 (dim) to 15 (bright)
  lc.clearDisplay(0);
}

void loop() {
  int mode = 0;

  if (DEMO_MODE) {
    // Cycles every 5 seconds so you can preview all 4 animations
    mode = (millis() / 5000UL) % 4;
  } else {
    int currentHour = (startHour + (millis() / 3600000UL)) % 24;
    if (currentHour >= 7 && currentHour < 11) {
      mode = 0; // Coffee (7 AM - 11 AM)
    } else if (currentHour >= 11 && currentHour < 16) {
      mode = 1; // Food Bowl (11 AM - 4 PM)
    } else if (currentHour >= 16 && currentHour < 20) {
      mode = 2; // Paris Walk (4 PM - 8 PM)
    } else {
      mode = 3; // Moon (8 PM - 7 AM)
    }
  }

  // Adjust brightness automatically when the mode switches
  if (mode != lastMode) {
    lastMode = mode;
    lc.setIntensity(0, mode == 3 ? 1 : 4); // Dimmer at night
  }

  // Alternate animation frames every 450ms
  if (millis() - lastFrameTime >= 450) {
    lastFrameTime = millis();
    showFrame1 = !showFrame1;

    if (mode == 0) drawBitmap(showFrame1 ? coffee1 : coffee2);
    else if (mode == 1) drawBitmap(showFrame1 ? food1 : food2);
    else if (mode == 2) drawBitmap(showFrame1 ? dog1 : dog2);
    else drawBitmap(showFrame1 ? moon1 : moon2);
  }
}






