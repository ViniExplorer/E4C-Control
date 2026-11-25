/*
#include <Arduino.h>
#include <ModbusMaster.h>

// Anemometer (WS3/WS6-RS485, Modbus RTU) on ESP32 UART2 via XY-017 converter
#define RS485_RX_PIN 16  // P16 -> TXD on XY-017
#define RS485_TX_PIN 17  // P17 -> RXD on XY-017

// Anemometer datasheet: slave address 01, FC 03, register 0x0000,
// 1 register, value = wind speed in m/s x 10. 9600 baud, 8 data bits,
// no parity, 1 stop bit (not selectable).
#define ANEMOMETER_ADDRESS 0x01
#define WIND_SPEED_REG     0x0000

ModbusMaster anemometer;

void setup() {
  Serial.begin(9600);
  delay(1500);
  Serial.println("\n--- Anemometer (RS485 Modbus) Reader ---");

  // NOTE: anemometer uses 8N1 (the PZEM-017 used 8N2)
  Serial2.begin(9600, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);
  anemometer.begin(ANEMOMETER_ADDRESS, Serial2);
}

// Read wind speed in m/s with buffer flush and one retry.
// Returns Modbus status code (0 = success).
uint8_t readWindSpeed(float &windSpeed) {
  uint8_t result = anemometer.ku8MBResponseTimedOut;

  for (uint8_t attempt = 0; attempt < 2; attempt++) {
    // Flush stale bytes left over from a previous timeout
    while (Serial2.available()) {
      Serial2.read();
    }
    delay(50);  // inter-frame quiet time for XY-017 auto direction switching

    result = anemometer.readHoldingRegisters(WIND_SPEED_REG, 1);

    if (result == anemometer.ku8MBSuccess) {
      windSpeed = anemometer.getResponseBuffer(0) / 10.0f;
      return result;
    }

    delay(100);
  }
  return result;
}

void loop() {
  float windSpeed = 0.0f;
  uint8_t status = readWindSpeed(windSpeed);

  if (status == anemometer.ku8MBSuccess) {
    Serial.printf("Wind speed: %5.1f m/s (%5.1f km/h)\n", windSpeed, windSpeed * 3.6f);
  } else {
    Serial.printf("Read failed: 0x%02X ", status);
    switch (status) {
      case 0xE0: Serial.println("(invalid slave ID)"); break;
      case 0xE1: Serial.println("(invalid function)"); break;
      case 0xE2: Serial.println("(timeout - check wiring, 12V supply, A/B polarity)"); break;
      case 0xE3: Serial.println("(CRC error)"); break;
      default:   Serial.println(); break;
    }
  }

  delay(1000);  // sensor averages over a 3 s window, 1 s polling is fine
}

*/