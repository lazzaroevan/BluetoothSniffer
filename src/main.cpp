#include <Arduino.h>
#include <NimBLEDevice.h>

static NimBLEUUID serviceUUID("0000fff0-0000-1000-8000-00805f9b34fb");
static NimBLEUUID charUUID("0000fff3-0000-1000-8000-00805f9b34fb");
static std::string targetAddress = "BE:96:71:00:02:AD";

NimBLEClient* pClient = nullptr;

bool ensureConnected() {
    // If already connected, do nothing
    if (pClient != nullptr && pClient->isConnected()) {
        return true;
    }

    // Create client ONLY if it doesn't exist
    if (pClient == nullptr) {
        pClient = NimBLEDevice::createClient();
    }

    Serial.println("Attempting to connect...");
    if (pClient->connect(NimBLEAddress(targetAddress, BLE_ADDR_PUBLIC))){
        Serial.println("Connected!");
        return true;
    }
    
    Serial.println("Connection failed.");
    return false;
}

bool sendDataToLight(uint8_t* data, size_t dataSize) {
    if (!ensureConnected()) return false;

    NimBLERemoteService* pRemoteService = pClient->getService(serviceUUID);
    if (pRemoteService == nullptr) {
        Serial.println("Error: Service UUID not found on this device!");
        return false;
    }

    NimBLERemoteCharacteristic* pRemoteChar = pRemoteService->getCharacteristic(charUUID);
    if (pRemoteChar == nullptr) {
        Serial.println("Error: Characteristic UUID not found in this service!");
        return false;
    }
    Serial.println("Sending data to light with write response...");
    pRemoteChar->writeValue(data, dataSize, true);
    Serial.println("Sending data to light with no response...");
    pRemoteChar->writeValue(data, dataSize, false);
    Serial.println("Data sent successfully!");
    return true;
}

bool setBrightness(uint8_t level) {
    uint8_t pkt[9] = {0x7E, 0x04, 0x01, level, 0x01, 0xFF, 0xFF, 0x00, 0xEF};
    Serial.println("Setting brightness to " + String(level));
    return sendDataToLight(pkt, sizeof(pkt));
}

bool powerOn() {
    uint8_t pkt[9] = {0x7E, 0x04, 0x04, 0xF0, 0x00, 0x01, 0xFF, 0x00, 0xEF};
    Serial.println("Powering on the light");
    return sendDataToLight(pkt, sizeof(pkt));
}

bool powerOff() {
  uint8_t pkt[9] = {0x7E, 0x04, 0x04, 0x00, 0x00, 0x00, 0xFF, 0x00, 0xEF};
  Serial.println("Powering off the light");
  return sendDataToLight(pkt, sizeof(pkt));
}

bool setColor(uint8_t r, uint8_t g, uint8_t b) {
  //uint8_t pkt[9] = {0x7E, 0x07, 0x05, 0x03, r, g, b, 0x10, 0xEF}; OLD
  uint8_t pkt[9] = {0x7E, 0x07, 0x05, 0x03, r, g, b, 0x10, 0xEF};
  Serial.println("Setting color to R:" + String(r) + " G:" + String(g) + " B:" + String(b));
  return sendDataToLight(pkt, sizeof(pkt));
}


void setup() {
    Serial.begin(115200);
    NimBLEDevice::init("ESP32_Controller");
}

void loop() {
        setBrightness(255);
        delay(5000);
        setColor(random(256), random(256), random(256));
        delay(5000);
        setBrightness(150);
        delay(5000);
}
