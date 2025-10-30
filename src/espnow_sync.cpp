#include "espnow_sync.h"
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#define ESPNOW_QUEUE_SIZE 6

static uint8_t broadcastAddress[ESP_NOW_ETH_ALEN] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// esp_now_register_recv_cb will send to queue
// See: https://docs.espressif.com/projects/esp-idf/zh_CN/v5.5.1/esp32/api-reference/network/esp_now.html#id7
// “不要在回调函数中执行冗长的操作。 相反，将必要的数据发布到队列，并交给优先级较低的任务处理。”
static QueueHandle_t espnowQueue = nullptr;

// Registered receive callback. Called from espnow_sync_update when a packet is
// popped from the queue. Can be nullptr.
static espnow_receive_cb_t onReceive_cb = nullptr;

struct Packet
{
    size_t data_len;
    uint8_t *data;
};

void espnow_sync_init()
{
    // Set device as a Wi-Fi Station
    WiFi.mode(WIFI_STA);

    // Get and print MAC address for reference
    Serial.print("[ESP-NOW] MAC Address: ");
    Serial.println(WiFi.macAddress());

    // Init ESP-NOW
    if (esp_now_init() != ESP_OK)
    {
        Serial.println("[ESP-NOW] Error initializing");
        return;
    }

    esp_now_peer_info_t *peerInfo = new esp_now_peer_info_t();
    memcpy(peerInfo->peer_addr, broadcastAddress, ESP_NOW_ETH_ALEN);
    peerInfo->channel = 0;
    peerInfo->encrypt = false;
    if (esp_now_add_peer(peerInfo) != ESP_OK)
    {
        Serial.println("[ESP-NOW] Failed to add peer");
        return;
    }

    // Create queue for incoming packets
    if (espnowQueue == nullptr)
    {
        // queue stores pointers to Packet
        espnowQueue = xQueueCreate(ESPNOW_QUEUE_SIZE, sizeof(Packet *));
        if (espnowQueue == nullptr)
        {
            Serial.println("[ESP-NOW] Failed to create queue");
        }
    }

    esp_now_register_recv_cb([](const esp_now_recv_info_t *esp_now_info, const uint8_t *data, int data_len)
                             {
        if (data_len <= 0 || data == nullptr) {
            return;
        }

        Packet *pkt = (Packet *)malloc(sizeof(Packet));
        pkt->data_len = (size_t)data_len;
        pkt->data = (uint8_t *)malloc(pkt->data_len);

        // The callback receives a pointer `data` (const uint8_t*). We must copy
        // the payload if we need to use it outside this callback.
        memcpy(pkt->data, data, pkt->data_len);

        BaseType_t ok = xQueueSend(espnowQueue, &pkt, 0);
        if (ok != pdTRUE)
        {
            Serial.println("[ESP-NOW] Queue full, dropping packet");
            free(pkt->data);
            free(pkt);
        } });
}

void espnow_sync_update()
{
    Packet *pkt = nullptr;
    while (xQueueReceive(espnowQueue, &pkt, 0) == pdTRUE)
    {
        if (pkt == nullptr)
            continue;
        if (onReceive_cb != nullptr)
        {
            onReceive_cb(pkt->data, pkt->data_len);
        }
        free(pkt->data);
        free(pkt);
        pkt = nullptr;
    }
}

void espnow_sync_onReceive(espnow_receive_cb_t cb)
{
    onReceive_cb = cb;
}

void espnow_sync_broadcast_pixel(int16_t x, int16_t y, uint16_t color)
{
    PixelDrawPacket packet;
    packet.type = PACKET_PIXEL_DRAW;
    packet.x = x;
    packet.y = y;
    packet.color = color;

    esp_now_send(broadcastAddress, (uint8_t *)&packet, sizeof(packet));
}

void espnow_sync_broadcast_clear()
{
    ClearPacket packet;
    packet.type = PACKET_CLEAR;

    esp_now_send(broadcastAddress, (uint8_t *)&packet, sizeof(packet));
}
