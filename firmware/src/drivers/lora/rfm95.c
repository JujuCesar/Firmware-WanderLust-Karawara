#include "rfm95.h"
#include <SPI.h>
#include <LoRa.h>

#define LORA_SS   5
#define LORA_RST  14
#define LORA_DIO0 2
#define LORA_FREQ 915E6

void lora_init() {
    LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
    if (!LoRa.begin(LORA_FREQ)) {
        Serial.println("[LoRa] FALHA na inicializacao!");
        while (1) delay(1000);
    }
    Serial.println("[LoRa] OK");
}

void lora_send(const char *msg) {
    LoRa.beginPacket();
    LoRa.print(msg);
    LoRa.endPacket();
}