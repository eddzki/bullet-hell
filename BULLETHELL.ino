#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

// --- Display Setups ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Pins ---
#define JOY_X A0
#define JOY_Y A1
#define JOY_SW 2
#define LED_ALIVE 4  // Green LED
#define LED_DEAD 5   // Red LED

// --- Game Settings ---
#define MAX_BULLETS 15
struct Bullet { int x, y, speed; bool active; };
Bullet bullets[MAX_BULLETS];

int playerX = 64, playerY = 50, score = 0, highScore = 0;
bool isGameOver = false, isPaused = false, lastButtonState = HIGH;
unsigned long lastFrameTime = 0;

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  pinMode(LED_ALIVE, OUTPUT); // Set LED pins as outputs
  pinMode(LED_DEAD, OUTPUT);
  
  randomSeed(analogRead(A2));
  lcd.init();
  lcd.backlight();
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  EEPROM.get(0, highScore);
  if (highScore < 0 || highScore > 30000) highScore = 0; 

  resetGame();
}

void loop() {
  bool currentButtonState = digitalRead(JOY_SW);
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    if (isGameOver) resetGame();
    else {
      isPaused = !isPaused;
      if (isPaused) displayPause();
      else { updateLCD(); lastFrameTime = millis(); }
    }
    delay(200);
  }
  lastButtonState = currentButtonState;

  if (isGameOver || isPaused) return;

  if (millis() - lastFrameTime >= 33) {
    lastFrameTime = millis();
    handleInput();
    updateBullets();
    checkCollisions();
    drawOLED();
  }
}

// --- New LED Control Logic ---
void updateLEDs() {
  if (isGameOver) {
    digitalWrite(LED_ALIVE, LOW);  // Turn off Green
    digitalWrite(LED_DEAD, HIGH);   // Turn on Red
  } else {
    digitalWrite(LED_ALIVE, HIGH); // Turn on Green
    digitalWrite(LED_DEAD, LOW);    // Turn off Red
  }
}

void triggerGameOver() {
  isGameOver = true;
  updateLEDs(); // Switch to Red light
  
  if (score > highScore) {
    highScore = score;
    EEPROM.put(0, highScore);
  }
  lcd.clear();
  lcd.print("   GAME OVER");
  oled.invertDisplay(true);
  delay(100);
  oled.invertDisplay(false);
}

void resetGame() {
  isGameOver = false;
  isPaused = false;
  score = 0;
  playerX = 64; playerY = 50;
  for (int i = 0; i < MAX_BULLETS; i++) bullets[i].active = false;
  
  updateLEDs(); // Switch back to Green light
  updateLCD();
  lastFrameTime = millis();
}

// (The rest of the helper functions handleInput, updateBullets, etc. remain the same)
void handleInput() {
  int xVal = analogRead(JOY_X); int yVal = analogRead(JOY_Y);
  if (xVal < 400) playerX -= 3; if (xVal > 600) playerX += 3;
  if (yVal < 400) playerY -= 3; if (yVal > 600) playerY += 3;
}
void updateBullets() {
  int spawnChance = 5 + (score / 20);
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) {
      bullets[i].y += bullets[i].speed;
      if (bullets[i].y > 64) { bullets[i].active = false; score++; updateLCD(); }
    } else if (random(0, 100) < spawnChance) {
      bullets[i].x = random(0, 128); bullets[i].y = 0;
      bullets[i].speed = random(2, 6); bullets[i].active = true;
    }
  }
}
void checkCollisions() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active && playerX < bullets[i].x + 2 && playerX + 4 > bullets[i].x && playerY < bullets[i].y + 2 && playerY + 4 > bullets[i].y) triggerGameOver();
  }
}
void drawOLED() { oled.clearDisplay(); oled.fillRect(playerX, playerY, 4, 4, 1); for (int i = 0; i < MAX_BULLETS; i++) if (bullets[i].active) oled.fillRect(bullets[i].x, bullets[i].y, 2, 2, 1); oled.display(); }
void updateLCD() { lcd.clear(); lcd.print("Scr:"); lcd.print(score); lcd.setCursor(0, 1); lcd.print("Best: "); lcd.print(highScore); }
void displayPause() { lcd.clear(); lcd.print("     PAUSED"); }
