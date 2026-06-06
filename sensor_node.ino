#include <esp_now.h>
#include <WiFi.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

uint8_t broadcastAddress[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

typedef struct struct_message {

  uint8_t node_id;

  uint32_t packet_counter;

  float value1;
  float value2;
  float value3;
  float value4;

  int32_t int1;
  int32_t int2;

  bool flag1;
  bool flag2;

  char text[16];

} struct_message;

struct_message myData;

esp_now_peer_info_t peerInfo;

int sumOfPacketsSent = 0;
int successPacketsSent = 0;

float previousTempValue;
float previousHumidValue;

int calcChecksum() {
  return int(myData.node_id + myData.value1 + myData.value2 + myData.packet_counter);
}

float expMovingAverage(float previousValue, float currentValue) {
  float a = 0.2;
  return a * currentValue + (1 - a) * previousValue;
}

void setup() {

  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);

  //esp initialization
  if (esp_now_init() != ESP_OK) {
    Serial.println("Failed ESP init");
    return;
  }

  //copying first 6 bytes from broacastAddress to peerInfo
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);

  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  myData.node_id = 19;  //team id of the project
  myData.packet_counter = 0;
  strcpy(myData.text, "NODE_19");
}

void loop() {

  bool packetSent = false;
  int maxFailedTries = 4;
  int currentTry = 0;

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("ERROR, MISSING VALUES");
    return;
  }

  if (sumOfPacketsSent > 0) {
    temperature = expMovingAverage(previousTempValue, temperature);
    humidity = expMovingAverage(previousHumidValue, humidity);
  }

  myData.value1 = temperature;
  myData.value2 = humidity;
  myData.value3 = 0;
  myData.value4 = 0;

  myData.int2 = 0;
  myData.flag1 = false;
  myData.flag2 = false;

  myData.packet_counter++;
  myData.int1 = calcChecksum();

  while ((currentTry <= maxFailedTries) && !packetSent) {
    esp_err_t result = esp_now_send(
      broadcastAddress,
      (uint8_t *)&myData,
      sizeof(myData));

    if (result == ESP_OK) {
      Serial.println("Packet sent Successfully!");
      packetSent = true;
      successPacketsSent++;
    } else {
      packetSent = false;
      currentTry++;
      delay(1000);
    }
  }

  if (!packetSent) {
    Serial.println("Couldnt send the packet");
  }

  sumOfPacketsSent++;

  previousTempValue = temperature;
  previousHumidValue = humidity;

  Serial.println(temperature);
  Serial.println(humidity);
  delay(60000);
}
