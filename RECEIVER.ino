
#include <esp_now.h>
#include <WiFi.h>
#include <ESP32Servo.h>

#define RIGHT_AIL_PIN  14
#define LEFT_AIL_PIN   27
#define RIGHT_ELEV_PIN 26
#define LEFT_ELEV_PIN  25
#define ESC_PIN        13

// If a surface moves the wrong way, change to true
const bool REVERSE_RIGHT_AIL  = false;
const bool REVERSE_LEFT_AIL   = false;
const bool REVERSE_RIGHT_ELEV = false;
const bool REVERSE_LEFT_ELEV  = false;

Servo rightAil, leftAil, rightElev, leftElev, esc;

typedef struct { int roll; int pitch; int throttle; } ControlPacket;
ControlPacket packet;

unsigned long lastPacket = 0;
const unsigned long FAILSAFE_MS = 500;

int rev(int a, bool r) { return r ? (180 - a) : a; } //reverser

void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len == sizeof(packet)) { memcpy(&packet, data, sizeof(packet)); lastPacket = millis(); }
} //callback

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) { Serial.println("init failed"); return; }
  esp_now_register_recv_cb(onReceive);

  ESP32PWM::allocateTimer(0); ESP32PWM::allocateTimer(1); //pwm timers
  ESP32PWM::allocateTimer(2); ESP32PWM::allocateTimer(3);

  rightAil.attach(RIGHT_AIL_PIN,   1000, 2000);
  leftAil.attach(LEFT_AIL_PIN,     1000, 2000);
  rightElev.attach(RIGHT_ELEV_PIN, 1000, 2000);
  leftElev.attach(LEFT_ELEV_PIN,   1000, 2000);
  esc.attach(ESC_PIN, 1000, 2000);

  rightAil.write(90); leftAil.write(90);
  rightElev.write(90); leftElev.write(90);
  esc.writeMicroseconds(1000);
  delay(3000);
}

void loop() {
    //failsafe
  if (millis() - lastPacket > FAILSAFE_MS) {
    rightAil.write(90); leftAil.write(90);
    rightElev.write(90); leftElev.write(90);
    esc.writeMicroseconds(1000);
    delay(20);
    return;
  }

  int roll  = packet.roll;
  int pitch = packet.pitch;

  // ailerons
  rightAil.write(rev(roll,        REVERSE_RIGHT_AIL));
  leftAil.write( rev(180 - roll,  REVERSE_LEFT_AIL));

  // elevator
  rightElev.write(rev(pitch, REVERSE_RIGHT_ELEV));
  leftElev.write( rev(pitch, REVERSE_LEFT_ELEV));

    //throttle
  int us = map(packet.throttle, 0, 100, 1000, 2000);
  esc.writeMicroseconds(us);
  delay(20);
}