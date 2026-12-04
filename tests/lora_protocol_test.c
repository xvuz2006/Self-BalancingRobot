#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "LoRaProtocol.h"

static uint16_t LoRa_ParseBytes(uint8_t *buffer, uint16_t *length, const uint8_t *input, uint16_t size, LoRaData *output, uint16_t capacity)
{
  uint16_t count = 0;
  for(uint16_t i = 0; i < size; ++i)
  {
    LoRaData packet;
    if(LoRa_ParserPush(buffer, length, input[i], &packet) && count < capacity)
      output[count++] = packet;
  }
  return count;
}

int main(void)
{
  LoRaData packet = {0};
  packet.header1 = LORA_HEADER1;
  packet.header2 = LORA_COMMAND_HEADER2;
  packet.length = sizeof(packet) - 4;
  packet.speedCommand = -1000;
  packet.steerCommand = 1000;
  packet.motorEnable = 1;
  packet.checksum = LoRa_CRC8((const uint8_t *)&packet, sizeof(packet) - 1);
  assert(LoRa_FrameValid((const uint8_t *)&packet));

  packet.header2 = LORA_TELEMETRY_HEADER2;
  packet.checksum = LoRa_CRC8((const uint8_t *)&packet, sizeof(packet) - 1);
  assert(LoRa_FrameValid((const uint8_t *)&packet));

  packet.checksum ^= 1;
  assert(!LoRa_FrameValid((const uint8_t *)&packet));
  packet.checksum ^= 1;
  packet.speedCommand = 1001;
  packet.checksum = LoRa_CRC8((const uint8_t *)&packet, sizeof(packet) - 1);
  assert(!LoRa_FrameValid((const uint8_t *)&packet));

  uint8_t buffer[sizeof(LoRaData)];
  uint16_t length = 0;
  LoRaData parsed[2] = {{0}};
  packet.speedCommand = 42;
  packet.header2 = LORA_COMMAND_HEADER2;
  packet.checksum = LoRa_CRC8((const uint8_t *)&packet, sizeof(packet) - 1);
  assert(LoRa_ParseBytes(buffer, &length, (const uint8_t *)&packet, 10, parsed, 2) == 0);
  assert(LoRa_ParseBytes(buffer, &length, (const uint8_t *)&packet + 10, sizeof(packet) - 10, parsed, 2) == 1);
  assert(parsed[0].speedCommand == 42);

  uint8_t joined[1 + 2 * sizeof(LoRaData)];
  joined[0] = 0x00;
  memcpy(joined + 1, &packet, sizeof(packet));
  memcpy(joined + 1 + sizeof(packet), &packet, sizeof(packet));
  assert(LoRa_ParseBytes(buffer, &length, joined, sizeof(joined), parsed, 2) == 2);
  assert(parsed[0].speedCommand == 42 && parsed[1].speedCommand == 42);
  uint8_t overflow[3 * sizeof(LoRaData)];
  memcpy(overflow, &packet, sizeof(packet));
  memcpy(overflow + sizeof(packet), &packet, sizeof(packet));
  memcpy(overflow + 2 * sizeof(packet), &packet, sizeof(packet));
  assert(LoRa_ParseBytes(buffer, &length, overflow, sizeof(overflow), parsed, 2) == 2);
  return 0;
}
