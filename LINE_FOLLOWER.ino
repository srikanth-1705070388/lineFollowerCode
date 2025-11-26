// Line Follower Robot - 2 IR Sensors with DO (Digital Output)
// Works with almost all L293D motor shields

// Connect your sensors like this:
// Left IR DO  → Arduino pin 2
// Right IR DO → Arduino pin 4

#define LEFT_SENSOR  2
#define RIGHT_SENSOR 4

// Motor pins - works with 95% of L293D shields
#define ENA 3    // Left motor speed
#define IN1 12   // Left motor direction
#define IN2 4    // Left motor direction (common: 4 or 2)
#define ENB 11   // Right motor speed
#define IN3 13   // Right motor direction
#define IN4 8    // Right motor direction (common: 8 or 10)

int baseSpeed = 130;   // Adjust 80–180 for your robot weight
int turnSpeed = 160;   // Slightly higher than baseSpeed

void setup() {
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
  delay(2000);
  Serial.println("Line Follower Ready - DO Sensors");
}

void loop() {
  bool left  = digitalRead(LEFT_SENSOR);   // LOW = on black line, HIGH = on white
  bool right = digitalRead(RIGHT_SENSOR);

  // Serial.print(left); Serial.print(" "); Serial.println(right);  // Uncomment to debug

  if (left == LOW && right == LOW) {
    // Both sensors on black line → go straight
    forward();
  }
  else if (left == LOW && right == HIGH) {
    // Left on line, right off → turn left
    leftTurn();
  }
  else if (left == HIGH && right == LOW) {
    // Right on line, left off → turn right
    rightTurn();
  }
  else {
    // Both off line (lost) → slow forward or stop
    forwardSlow();   // or use stopMotors();
  }

  delay(10);
}

// Motor functions
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, baseSpeed);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, baseSpeed);
}

void leftTurn() {
  digitalWrite(IN1, LOW);   // Left motor backward or slow
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, turnSpeed);

  digitalWrite(IN3, HIGH);  // Right motor forward fast
  digitalWrite(IN4, LOW);
  analogWrite(ENB, turnSpeed + 40);
}

void rightTurn() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, turnSpeed + 40);

  digitalWrite(IN3, LOW);   // Right motor backward or slow
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, turnSpeed);
}

void forwardSlow() {
  analogWrite(ENA, 90);
  analogWrite(ENB, 90);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}