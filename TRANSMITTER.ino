

#include <esp_now.h>
#include <WiFi.h>

//joystick and throttle pins
#define X_PIN        34   // roll  (aileron)
#define Y_PIN        35   // pitch (elevator)
#define THROTTLE_PIN 32   // throttle

//receiver boards mac adress (change to your boards mac adress)
uint8_t receiverMac[] = {0x20, 0x50, 0x0D, 0xE2, 0xA0, 0x40}; //EXAMPLE (take mac adress and convert to hex)

//packet layout
typedef struct {
  int roll;       //90 is center
  int pitch;
  int throttle;   //0-100
} ControlPacket;

ControlPacket packet;
esp_now_peer_info_t peerInfo;

// call back when the espnow sends message
void onSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  Serial.println(
    status == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL"
  );

  // Optional: print destination MAC
  if (tx_info != nullptr) {
    Serial.printf(
      "%02X:%02X:%02X:%02X:%02X:%02X\n",
      tx_info->des_addr[0],
      tx_info->des_addr[1],
      tx_info->des_addr[2],
      tx_info->des_addr[3],
      tx_info->des_addr[4],
      tx_info->des_addr[5]
    );
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(X_PIN, INPUT);
  pinMode(Y_PIN, INPUT);
  pinMode(THROTTLE_PIN, INPUT);

  WiFi.mode(WIFI_STA);              // starts up wifi chip

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_send_cb(onSent);

  // Register the receiver
  memcpy(peerInfo.peer_addr, receiverMac, 6);
  peerInfo.channel = 0;            // 0 = use current WiFi channel
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  // roll
  int xdegree = (int)((((double)analogRead(X_PIN) - 2047.5) / 2047.0) * 20.0) + 90;
  if (xdegree < 95 && xdegree > 85) xdegree = 90;   // deadband around center
  packet.roll = xdegree;

  // pitch
  int ydegree = (int)((((double)analogRead(Y_PIN) * -1 + 2047.5) / 2047.0) * 20.0) + 90;
  if (ydegree < 95 && ydegree > 85) ydegree = 90;
  packet.pitch = ydegree;

  // throttle
  packet.throttle = (int)((double)analogRead(THROTTLE_PIN) / 4095.0 * 100.0);

  // send the struct
  esp_now_send(receiverMac, (uint8_t *)&packet, sizeof(packet));

  // optional debug
  Serial.printf("roll=%d pitch=%d throttle=%d\n",
                packet.roll, packet.pitch, packet.throttle);

  delay(20);   // ~50 Hz update rate
}