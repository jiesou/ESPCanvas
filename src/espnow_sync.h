#pragma once
#include <stdint.h>

// Packet types for ESP-NOW communication
enum PacketType : uint8_t {
  PACKET_PIXEL_DRAW = 0x01,
  PACKET_CLEAR = 0x02,
};

// Pixel draw packet structure
struct PixelDrawPacket {
  uint8_t type;       // PACKET_PIXEL_DRAW
  int16_t x;
  int16_t y;
  uint16_t color;     // RGB565 color
} __attribute__((packed));

// Clear screen packet
struct ClearPacket {
  uint8_t type;       // PACKET_CLEAR
} __attribute__((packed));

void espnow_sync_init();

// Broadcast a pixel draw to all peers
void espnow_broadcast_pixel(int16_t x, int16_t y, uint16_t color);

// Broadcast a clear screen command
void espnow_broadcast_clear();
