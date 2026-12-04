#include <assert.h>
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
  packet.motorEnable = 1;
  packet.speedCommand = 80;
  packet.steerCommand = -20;
  packet.checksum = LoRa_CRC8((const uint8_t *)&packet, sizeof(packet) - 1);

  uint8_t buffer[sizeof(packet)];
  uint16_t length = 0;
  LoRaData parsed[2] = {{0}};
  assert(LoRa_ParseBytes(buffer, &length, (const uint8_t *)&packet, 7, parsed, 2) == 0);
  assert(LoRa_ParseBytes(buffer, &length, (const uint8_t *)&packet + 7, sizeof(packet) - 7, parsed, 2) == 1);
  assert(parsed[0].speedCommand == 80);

  uint8_t stream[1 + 3 * sizeof(packet)];
  stream[0] = 0;
  memcpy(stream + 1, &packet, sizeof(packet));
  packet.speedCommand = 81;
  packet.checksum = LoRa_CRC8((const uint8_t *)&packet, sizeof(packet) - 1);
  memcpy(stream + 1 + sizeof(packet), &packet, sizeof(packet));
  memcpy(stream + 1 + 2 * sizeof(packet), &packet, sizeof(packet));
  assert(LoRa_ParseBytes(buffer, &length, stream, sizeof(stream), parsed, 2) == 2);
  assert(parsed[0].speedCommand == 80 && parsed[1].speedCommand == 81);
  assert(length == 0);
  return 0;
}
