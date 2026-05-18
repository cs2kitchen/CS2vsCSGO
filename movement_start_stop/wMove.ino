#include <Keyboard.h>

//This program sends key inputs
// map is mirage
//bind o "setpos_exact -514.000000 -1856.000000 -179.968750;setang_exact 0.000000 0.000000 0.000000"
//bind p getpos_exact

const int TRIALS = 50;

const uint32_t W_HOLD_US = 5000;

// Waits
const uint32_t RESET_WAIT_MS = 500;
const uint32_t AFTER_W_WAIT_MS = 500;
const uint32_t AFTER_P_WAIT_MS = 100;

const uint32_t TAP_HOLD_MS = 30;

// CS:GO tick timing
// 64 tick  = 15625 us
// 128 tick = 7813 us roughly
const uint32_t TICK_US = 15625;

// Random jitter range
const uint32_t MIN_JITTER_US = 0;
const uint32_t MAX_JITTER_US = TICK_US - 1;

String serialCommand;
bool running = false;

void tapKey(char key, uint32_t holdMs = TAP_HOLD_MS) {
  Keyboard.press(key);
  delay(holdMs);
  Keyboard.release(key);
  delay(20);
}

void waitExactUs(uint32_t waitUs) {
  elapsedMicros timer = 0;

  while (timer < waitUs) {
  }
}

void holdKeyExactUs(char key, uint32_t holdUs) {
  Keyboard.press(key);
  waitExactUs(holdUs);
  Keyboard.release(key);
}

uint32_t getRandomJitterUs() {
  return random(MIN_JITTER_US, MAX_JITTER_US + 1);
}

void runBenchmark() {
  running = true;

  Serial.println("START");

  for (int i = 0; i < TRIALS; i++) {
    uint32_t jitterUs = getRandomJitterUs();

    Serial.print("TRIAL ");
    Serial.print(i + 1);
    Serial.print(" | jitter_us=");
    Serial.println(jitterUs);

    // Reset position
    tapKey('o');

    // Let reset fully settle before starting the movement test
    delay(RESET_WAIT_MS);

    // Randomly shift W press relative to the game tick
    waitExactUs(jitterUs);

    // Move forward for exactly 80 ms
    holdKeyExactUs('w', W_HOLD_US);

    // Let movement/deceleration settle before taking position data
    delay(AFTER_W_WAIT_MS);

    // Print getpos_exact
    tapKey('p');

    // Wait before next trial
    delay(AFTER_P_WAIT_MS);
  }

  Serial.println("DONE");

  running = false;
}

void setup() {
  Keyboard.begin();
  Serial.begin(115200);

  randomSeed(analogRead(A0) ^ micros());

  delay(1500);

  Serial.println("READY");
  Serial.println("Send RUN to start.");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      serialCommand.trim();

      if (serialCommand.equalsIgnoreCase("RUN") && !running) {
        runBenchmark();
      }

      serialCommand = "";
    } else {
      serialCommand += c;
    }
  }
}