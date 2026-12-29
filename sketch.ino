#include <Wire.h>              // Lets the Arduino talk over I2C (pins A4 & A5) to the screen
#include <Servo.h>             // Gives us simple commands to rotate the servo motor
#include <Adafruit_GFX.h>      // Core graphics library for drawing lines, circles, and text
#include <Adafruit_SSD1306.h>  // Specific driver for the 128x64 OLED display chip


// Create the OLED screen object (128 pixels wide, 64 pixels tall, using I2C Wire, no reset pin)
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Create a servo controller object
Servo radarServo;

// Lock our physical Arduino pin numbers into read-only memory ('const')
const int trigPin = 9;    // Fires the ultrasonic sound pulse
const int echoPin = 10;   // Listens for the returning echo
const int servoPin = 11;  // Sends angle signals to the servo motor


// 3. BOOT SETUP (Runs ONCE at Power-On)

void setup() {
  pinMode(trigPin, OUTPUT);       // Set pin 9 to PUSH OUT 5V signals
  pinMode(echoPin, INPUT);        // Set pin 10 to LISTEN FOR incoming 5V signals
  radarServo.attach(servoPin);    // Connect our servo controller to pin 11

  // Boot up the OLED screen at its default I2C hardware address (0x3C)
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();                   // Wipe any leftover static from screen memory
  display.setTextColor(SSD1306_WHITE);      // Set text & drawing color to bright monochrome
}


// 4. ULTRASONIC DISTANCE SENSOR FUNCTION

int getDistance() {
  // Ensure the trigger pin starts completely quiet (0V)
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send a sharp 10-microsecond 5V pulse to emit an ultrasonic ping
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure how many microseconds the echo pin stays HIGH (round-trip flight time)
  long duration = pulseIn(echoPin, HIGH);

  // Speed of sound is ~0.034 cm/µs. Divide by 2 for one-way distance to the target!
  return duration * 0.034 / 2;
}


// 5. OLED SONAR GRAPHICS RENDERER

void drawSonar(int angle, int dist) {
  display.clearDisplay(); // Erase the previous frame before drawing the new one

  // Draw 3 concentric range rings centered at bottom-middle of the screen (x=64, y=63)
  display.drawCircle(64, 63, 60, SSD1306_WHITE); // Outer ring (40 cm max range)
  display.drawCircle(64, 63, 40, SSD1306_WHITE); // Middle ring (~26 cm)
  display.drawCircle(64, 63, 20, SSD1306_WHITE); // Inner ring (~13 cm)

  // Convert the servo's degree angle (15°–165°) into radians for trigonometry
  float rad = radians(angle);

  // Calculate the (x, y) tip of the sweeping sonar beam using cosine & sine
  int endX = 64 + cos(rad) * 60;
  int endY = 63 - sin(rad) * 60; // Subtract because screen Y-coordinates grow downward
  display.drawLine(64, 63, endX, endY, SSD1306_WHITE);

  // If an object is detected within 40 cm, plot a glowing target dot along the beam!
  if (dist > 0 && dist <= 40) {
    // Scale the real distance (0–40 cm) to screen pixels (0–60 px)
    int targetR = map(dist, 0, 40, 0, 60);
    int tx = 64 + cos(rad) * targetR;
    int ty = 63 - sin(rad) * targetR;
    display.fillCircle(tx, ty, 3, SSD1306_WHITE); // Draw a 3px solid target blip
  }

  // Draw live angle & distance telemetry in the top-left corner
  display.setCursor(0, 0);
  display.print(angle);
  display.print("d ");
  display.print(dist);
  display.print("cm");

  // Push the newly drawn frame from Arduino RAM onto the physical OLED screen
  display.display();
}


// 6. MAIN INFINITE LOOP (Sweeps Continuously)

void loop() {
  // Sweep right-to-left from 15° to 165° in 3-degree steps
  for (int angle = 15; angle <= 165; angle += 3) {
    radarServo.write(angle);       // Move servo motor to current angle
    int dist = getDistance();      // Ping ultrasonic sensor for target distance
    drawSonar(angle, dist);        // Update the OLED sonar screen
    delay(20);                     // Short pause so the motor keeps up smoothly
  }

  // Sweep left-to-right back from 165° to 15°
  for (int angle = 165; angle >= 15; angle -= 3) {
    radarServo.write(angle);
    int dist = getDistance();
    drawSonar(angle, dist);
    delay(20);
  }
}

