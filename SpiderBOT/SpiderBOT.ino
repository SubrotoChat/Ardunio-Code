#include <Servo.h>

// --- Configuration ---
const int NUM_LEGS = 4;
const int PINS_PIVOT[] = {2, 4, 6, 8}; // Front-Left, Back-Left, Back-Right, Front-Right
const int PINS_LIFT[] = {3, 5, 7, 9};
const int OFFSET_PIVOT[] = {90, 90, 90, 90}; // Default neutral angles
const int OFFSET_LIFT[] = {90, 90, 90, 90};

// --- Servo Objects ---
Servo servos_pivot[NUM_LEGS];
Servo servos_lift[NUM_LEGS];

// --- Movement Parameters ---
const int STEP_ANGLE_PIVOT = 30;
const int STEP_ANGLE_LIFT = 30;
const int DURATION_WALK_STEP = 200; // milliseconds
const int DURATION_ACTION = 3500; // milliseconds

// --- Main Program Setup ---
void setup() {
  Serial.begin(9600);
  Serial.println("Robo Spider is starting up!");

  // Attach all servos using loops
  for (int i = 0; i < NUM_LEGS; i++) {
    servos_pivot[i].attach(PINS_PIVOT[i]);
    servos_lift[i].attach(PINS_LIFT[i]);
  }

  // Set the robot to its initial rest position
  restPosition();
  delay(2000); // Give servos time to stabilize
}

// --- Main Loop to Run Actions ---
void loop() {
  // Walk Forward
  Serial.println("Walking forward...");
  walk(3, 1, 1); // steps, direction, type
  restPosition();
  delay(1000);

  // Walk Backward
  Serial.println("Walking backward...");
  walk(3, -1, 1);
  restPosition();
  delay(1000);

  // Sidestep Left
  Serial.println("Sidestepping left...");
  sidestep(3, 1);
  restPosition();
  delay(1000);

  // Sidestep Right
  Serial.println("Sidestepping right...");
  sidestep(3, -1);
  restPosition();
  delay(1000);

  // --- Cute Actions ---
  cuteAction_dance();
  restPosition();
  delay(1000);

  cuteAction_peek();
  restPosition();
  delay(1000);

  cuteAction_wave(3, 5); // legIndex, count
  restPosition();
  delay(1000);

  cuteAction_stretch();
  restPosition();
  delay(1000);

  cuteAction_crouch();
  restPosition();
  delay(1000);

  cuteAction_shake();
  restPosition();
  delay(1000);

  cuteAction_spin();
  restPosition();
  delay(1000);

  cuteAction_climbPrep();
  restPosition();
  delay(1000);

  cuteAction_creepyCrawl(0); // legIndex
  restPosition();
  delay(1000);

  cuteAction_scuttle();
  restPosition();
  delay(1000);
}

// --- General Functions ---

/**
 * @brief Moves all servos to their neutral "rest" position
 */
void restPosition() {
  for (int i = 0; i < NUM_LEGS; i++) {
    servos_pivot[i].write(OFFSET_PIVOT[i]);
    servos_lift[i].write(OFFSET_LIFT[i]);
  }
  delay(500); // Wait for servos to arrive
}

/**
 * @brief Moves the robot forward or backward.
 * @param steps Number of steps to take.
 * @param direction 1 for forward, -1 for backward.
 */
void walk(int steps, int direction, int type) {
  for (int i = 0; i < steps; i++) {
    // Group 1: Front-Left (0), Back-Right (2)
    servos_lift[0].write(OFFSET_LIFT[0] + STEP_ANGLE_LIFT);
    servos_lift[2].write(OFFSET_LIFT[2] + STEP_ANGLE_LIFT);
    delay(DURATION_WALK_STEP);
    
    servos_pivot[0].write(OFFSET_PIVOT[0] + direction * STEP_ANGLE_PIVOT);
    servos_pivot[2].write(OFFSET_PIVOT[2] - direction * STEP_ANGLE_PIVOT);
    delay(DURATION_WALK_STEP);
    
    servos_lift[0].write(OFFSET_LIFT[0]);
    servos_lift[2].write(OFFSET_LIFT[2]);
    delay(DURATION_WALK_STEP);

    // Group 2: Front-Right (3), Back-Left (1)
    servos_lift[3].write(OFFSET_LIFT[3] + STEP_ANGLE_LIFT);
    servos_lift[1].write(OFFSET_LIFT[1] + STEP_ANGLE_LIFT);
    delay(DURATION_WALK_STEP);
    
    servos_pivot[3].write(OFFSET_PIVOT[3] - direction * STEP_ANGLE_PIVOT);
    servos_pivot[1].write(OFFSET_PIVOT[1] + direction * STEP_ANGLE_PIVOT);
    delay(DURATION_WALK_STEP);
    
    servos_lift[3].write(OFFSET_LIFT[3]);
    servos_lift[1].write(OFFSET_LIFT[1]);
    delay(DURATION_WALK_STEP);
  }
}

/**
 * @brief Sidesteps the robot left or right.
 * @param steps Number of steps to take.
 * @param direction 1 for left, -1 for right.
 */
void sidestep(int steps, int direction) {
  for (int i = 0; i < steps; i++) {
    // Pivot all legs in the stepping direction
    for(int j = 0; j < NUM_LEGS; j++) {
      servos_pivot[j].write(OFFSET_PIVOT[j] + direction * STEP_ANGLE_PIVOT);
    }
    delay(DURATION_WALK_STEP);

    // Lift and place one side of legs
    for(int j = 0; j < NUM_LEGS/2; j++) {
      int legIndex = (direction == 1) ? j : j + 2; // Left side for left, right for right
      servos_lift[legIndex].write(OFFSET_LIFT[legIndex] + STEP_ANGLE_LIFT);
      delay(DURATION_WALK_STEP/2);
      servos_pivot[legIndex].write(OFFSET_PIVOT[legIndex]);
      delay(DURATION_WALK_STEP/2);
      servos_lift[legIndex].write(OFFSET_LIFT[legIndex]);
    }

    // Return all pivots to neutral
    for(int j = 0; j < NUM_LEGS; j++) {
      servos_pivot[j].write(OFFSET_PIVOT[j]);
    }
    delay(DURATION_WALK_STEP);
  }
}

// --- Cute Actions ---

/**
 * @brief Performs a "dance" by wiggling legs.
 */
void cuteAction_dance() {
  Serial.println("Dancing...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    // Wiggle all legs up and down
    for (int i = 0; i < NUM_LEGS; i++) {
      servos_lift[i].write(OFFSET_LIFT[i] + 15);
    }
    delay(100);
    for (int i = 0; i < NUM_LEGS; i++) {
      servos_lift[i].write(OFFSET_LIFT[i]);
    }
    delay(100);

    // Pivot front legs
    servos_pivot[0].write(OFFSET_PIVOT[0] + 15);
    servos_pivot[3].write(OFFSET_PIVOT[3] - 15);
    delay(100);
    servos_pivot[0].write(OFFSET_PIVOT[0] - 15);
    servos_pivot[3].write(OFFSET_PIVOT[3] + 15);
    delay(100);
  }
}

/**
 * @brief "Peeks" by raising the front end of the bot.
 */
void cuteAction_peek() {
  Serial.println("Peeking...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    servos_lift[0].write(OFFSET_LIFT[0] + 45); // FL
    servos_lift[3].write(OFFSET_LIFT[3] + 45); // FR
    delay(1000);
    servos_lift[0].write(OFFSET_LIFT[0]);
    servos_lift[3].write(OFFSET_LIFT[3]);
    delay(1000);
  }
}

/**
 * @brief Waves with a specific leg.
 * @param legIndex The index of the leg to wave (0=FL, 1=BL, 2=BR, 3=FR).
 * @param count Number of waves.
 */
void cuteAction_wave(int legIndex, int count) {
  Serial.println("Waving...");
  servos_lift[legIndex].write(OFFSET_LIFT[legIndex] + 45);
  for (int i = 0; i < count; i++) {
    servos_pivot[legIndex].write(OFFSET_PIVOT[legIndex] - 30);
    delay(200);
    servos_pivot[legIndex].write(OFFSET_PIVOT[legIndex] + 30);
    delay(200);
  }
  servos_lift[legIndex].write(OFFSET_LIFT[legIndex]);
}

/**
 * @brief Stretches the legs outward.
 */
void cuteAction_stretch() {
  Serial.println("Stretching...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    // Extend pivot servos outward
    servos_pivot[0].write(OFFSET_PIVOT[0] - 30);
    servos_pivot[1].write(OFFSET_PIVOT[1] - 30);
    servos_pivot[2].write(OFFSET_PIVOT[2] + 30);
    servos_pivot[3].write(OFFSET_PIVOT[3] + 30);
    delay(1000);
    restPosition();
    delay(1000);
  }
}

/**
 * @brief Crouches the bot down.
 */
void cuteAction_crouch() {
  Serial.println("Crouching...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    // Bend all lift servos to lower the body
    for (int i = 0; i < NUM_LEGS; i++) {
      servos_lift[i].write(OFFSET_LIFT[i] - 30);
    }
    delay(1500);
    restPosition();
    delay(1000);
  }
}

/**
 * @brief Shakes the body by rapidly moving pivot servos.
 */
void cuteAction_shake() {
  Serial.println("Shaking...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    // Rapidly pivot pairs of servos
    servos_pivot[0].write(OFFSET_PIVOT[0] + 10);
    servos_pivot[3].write(OFFSET_PIVOT[3] - 10);
    delay(50);
    servos_pivot[0].write(OFFSET_PIVOT[0] - 10);
    servos_pivot[3].write(OFFSET_PIVOT[3] + 10);
    delay(50);
  }
}

/**
 * @brief Spins the bot in place.
 */
void cuteAction_spin() {
  Serial.println("Spinning...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    for (int i = 0; i < NUM_LEGS; i++) {
      servos_pivot[i].write(OFFSET_PIVOT[i] - 30);
    }
    delay(1000);
    for (int i = 0; i < NUM_LEGS; i++) {
      servos_pivot[i].write(OFFSET_PIVOT[i] + 30);
    }
    delay(1000);
  }
}

/**
 * @brief Prepares to "climb" by raising front legs high.
 */
void cuteAction_climbPrep() {
  Serial.println("Climbing prep...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    servos_lift[0].write(OFFSET_LIFT[0] + 60);
    servos_lift[3].write(OFFSET_LIFT[3] + 60);
    delay(1500);
    restPosition();
    delay(1500);
  }
}

/**
 * @brief Performs a slow, "creepy" crawl with one leg.
 * @param legIndex The index of the leg to move.
 */
void cuteAction_creepyCrawl(int legIndex) {
  Serial.println("Creepy Crawl...");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    for (int angle = OFFSET_LIFT[legIndex]; angle < OFFSET_LIFT[legIndex] + 30; angle++) {
      servos_lift[legIndex].write(angle);
      delay(20);
    }
    for (int angle = OFFSET_PIVOT[legIndex]; angle < OFFSET_PIVOT[legIndex] + 30; angle++) {
      servos_pivot[legIndex].write(angle);
      delay(20);
    }
    for (int angle = OFFSET_LIFT[legIndex] + 30; angle >= OFFSET_LIFT[legIndex]; angle--) {
      servos_lift[legIndex].write(angle);
      delay(20);
    }
  }
}

/**
 * @brief Performs a fast, "scuttling" movement.
 */
void cuteAction_scuttle() {
  Serial.println("Scuttling!");
  long startTime = millis();
  while (millis() - startTime < DURATION_ACTION) {
    // Rapidly pivot all legs back and forth
    servos_pivot[0].write(OFFSET_PIVOT[0] + 20); // FL
    servos_pivot[1].write(OFFSET_PIVOT[1] + 20); // BL
    servos_pivot[2].write(OFFSET_PIVOT[2] - 20); // BR
    servos_pivot[3].write(OFFSET_PIVOT[3] - 20); // FR
    delay(100);

    servos_pivot[0].write(OFFSET_PIVOT[0] - 20);
    servos_pivot[1].write(OFFSET_PIVOT[1] - 20);
    servos_pivot[2].write(OFFSET_PIVOT[2] + 20);
    servos_pivot[3].write(OFFSET_PIVOT[3] + 20);
    delay(100);
  }
}