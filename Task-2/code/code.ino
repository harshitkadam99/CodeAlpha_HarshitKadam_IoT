// Pins
const int pirPin = 2;

const int redPin = 3;
const int greenPin = 5;
const int bluePin = 6;

const int buzzer = 8;

int motion;

void setup() {

  pinMode(pirPin, INPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  // Startup Sequence
  startupEffect();
}

void loop() {

  // Read PIR Sensor
  motion = digitalRead(pirPin);

  Serial.print("Motion: ");
  Serial.println(motion);

  // NO MOTION
  if(motion == LOW) {

    // Green LED
    setColor(0, 255, 0);

    // Buzzer OFF
    noTone(buzzer);
  }

  // MOTION DETECTED
  else {

    // Blink Red
    setColor(255, 0, 0);

    tone(buzzer, 1000);

    delay(300);

    setColor(0, 0, 0);

    noTone(buzzer);

    delay(300);
  }
}

// RGB LED Function
void setColor(int red, int green, int blue) {

  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

// Startup Effect
void startupEffect() {

  // Blue startup
  setColor(0, 0, 255);

  tone(buzzer, 800);

  delay(1000);

  noTone(buzzer);

  setColor(0, 0, 0);
}