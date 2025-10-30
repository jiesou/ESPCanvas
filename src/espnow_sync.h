#pragma once
#include <stdint.h>
#include <stddef.h>

void espnow_sync_init();
void espnow_sync_update();

// Returns true if a peer ping has been received recently (within ~3s)
bool espnow_sync_online();

typedef void (*espnow_receive_cb_t)(const uint8_t *data, size_t data_len);
void espnow_sync_onReceive(espnow_receive_cb_t cb);

void espnow_sync_broadcast_pixel(int16_t x, int16_t y, uint16_t color);
void espnow_sync_broadcast_clear();

// Packet types shared between modules
enum PacketType : uint8_t
{
	PACKET_PIXEL_DRAW = 0x01,
	PACKET_CLEAR = 0x02,
	PACKET_PING = 0x03,
};

struct PixelDrawPacket
{
	uint8_t type; // PACKET_PIXEL_DRAW
	int16_t x;
	int16_t y;
	uint16_t color; // RGB565 color
} __attribute__((packed));

struct ClearPacket
{
	uint8_t type; // PACKET_CLEAR
} __attribute__((packed));

struct PingPacket
{
	uint8_t type; // PACKET_PING
} __attribute__((packed));
