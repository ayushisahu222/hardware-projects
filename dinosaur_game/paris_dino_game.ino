#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change 0x27 to 0x3F if the screen stays blank
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int BUTTON_PIN = 2;

// --- CUSTOM 5x8 SPRITES ---
byte parisRun1[8] = {
  B00110, // ..##. (ears/head)
  B01111, // .#### (snout)
  B00110, // ..##. (neck)
  B10110, // #.##. (tail + body)
  B11110, // ####. (body)
  B01110, // .###. (body)
  B01010, // .#.#. (legs)
  B10001  // #...# (stride)
};

byte parisRun2[8] = {
  B00110,
  B01111,
  B00110,
  B01110,
  B11110,
  B01110,
  B01010,
  B01010  // legs together
};

byte stickSprite[8] = {
  B00000,
  B00000,
  B00001,
  B00010,
  B00100,
  B01000,
  B10000,
  B11000
};

byte wiperSprite[8] = {
  B11111, // flat wiper head
  B10101,
  B00100, // handle
  B00100,
  B00100,
  B00100,
  B00100,
  B00100
};

// Game state variables
int obstacleX = 15;
int obstacleType = 2; // 2 = stick, 3 = wiper
int score = 0;
int highScore = 0;
bool isJumping = false;
int jumpTicks = 0;
bool gameOver = false;
bool animFrame = false;

unsigned long lastTick = 0;
int gameSpeed = 200; // lower = faster (ms per step)

void startGame() {
  obstacleX = 15;
  obstacleType = random(2, 4);
  score = 0;
  isJumping = false;
  jumpTicks = 0;
  gameOver = false;
  gameSpeed = 200;
  lcd.clear();
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  lcd.init();
  lcd.backlight();

  // Load custom characters into LCD slots 0-3
  lcd.createChar(0, parisRun1);
  lcd.createChar(1, parisRun2);
  lcd.createChar(2, stickSprite);
  lcd.createChar(3, wiperSprite);

  // Welcome screen
  lcd.setCursor(2, 0);
  lcd.print("PARIS RUNNER");
  lcd.setCursor(1, 1);
  lcd.print("Press to Jump!");

  while (digitalRead(BUTTON_PIN) == HIGH) {
    delay(20);
  }
  delay(250);
  startGame();
}

void loop() {
  // Handle Game Over state
  if (gameOver) {
    if (digitalRead(BUTTON_PIN) == LOW) {
      delay(250); // debounce
      startGame();
    }
    return;
  }

  // Trigger jump on button press (only when on the ground)
  if (digitalRead(BUTTON_PIN) == LOW && !isJumping) {
    isJumping = true;
    jumpTicks = 3; // stays in the air for 3 game ticks
  }

  // Update game frame on timer
  if (millis() - lastTick >= gameSpeed) {
    lastTick = millis();
    animFrame = !animFrame;

    // Move obstacle left
    obstacleX--;
    if (obstacleX < 0) {
      obstacleX = 15;
      obstacleType = random(2, 4);
      score++;
      if (score > highScore) highScore = score;
      // Gradually speed up as score increases
      if (gameSpeed > 90 && score % 5 == 0) {
        gameSpeed -= 15;
      }
    }

    // Handle jump countdown
    if (isJumping) {
      jumpTicks--;
      if (jumpTicks <= 0) {
        isJumping = false;
      }
    }

    // Check collision: Paris sits at column 2
    if (obstacleX == 2 && !isJumping) {
      gameOver = true;
      lcd.clear();
      lcd.setCursor(3, 0);
      lcd.print("BONK! OUCH");
      lcd.setCursor(0, 1);
      lcd.print("SC:");
      lcd.print(score);
      lcd.print("  HI:");
      lcd.print(highScore);
      return;
    }

    // --- DRAW FRAME ---
    lcd.clear();

    // Score in top-right corner
    lcd.setCursor(10, 0);
    lcd.print("SC:");
    lcd.print(score);

    // Draw Paris (row 0 if jumping, row 1 if running)
    lcd.setCursor(2, isJumping ? 0 : 1);
    lcd.write(byte(animFrame ? 0 : 1));

    // Draw incoming obstacle on bottom row
    lcd.setCursor(obstacleX, 1);
    lcd.write(byte(obstacleType));
  }
}