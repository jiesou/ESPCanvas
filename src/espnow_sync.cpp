#include "espnow_sync.h"
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "canvas.h"
#include "matrix.h"

// Broadcast address (all devices receive)
static uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Callback when data is received
static void onDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len)
{
  if (len < 1) return;

  uint8_t packetType = incomingData[0];

  switch (packetType)
  {
    case PACKET_PIXEL_DRAW:
    {
      if (len == sizeof(PixelDrawPacket))
      {
        PixelDrawPacket packet;
        memcpy(&packet, incomingData, sizeof(packet));
        
        // Draw the pixel to our canvas
        if (canvas != nullptr)
        {
          canvas->drawPixel(packet.x, packet.y, packet.color);
        }
      }
      break;
    }
    
    case PACKET_CLEAR:
    {
      if (canvas != nullptr)
      {
        canvas->clear();
        matrix->clearScreen();
      }
      break;
    }
    
    default:
      break;
  }
}

void espnow_sync_init()
{
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Get and print MAC address for reference
  Serial.print("ESP-NOW MAC Address: ");
  Serial.println(WiFi.macAddress());

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK)
  {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register peer (broadcast)
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK)
  {
    Serial.println("Failed to add peer");
    return;
  }

  // Register receive callback
  esp_now_register_recv_cb(onDataRecv);

  Serial.println("ESP-NOW initialized successfully");
}

void espnow_broadcast_pixel(int16_t x, int16_t y, uint16_t color)
{
  PixelDrawPacket packet;
  packet.type = PACKET_PIXEL_DRAW;
  packet.x = x;
  packet.y = y;
  packet.color = color;

  esp_now_send(broadcastAddress, (uint8_t *)&packet, sizeof(packet));
}

void espnow_broadcast_clear()
{
  ClearPacket packet;
  packet.type = PACKET_CLEAR;

  esp_now_send(broadcastAddress, (uint8_t *)&packet, sizeof(packet));
}
