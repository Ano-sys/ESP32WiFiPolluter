#include <stdint.h>
#include "shared_defines.h"

typedef struct {
    uint8_t ssid[MAX_SSID_SIZE];
    uint8_t ssid_length;
    uint8_t bssid[MAC_ADDR_SIZE];
    uint8_t channel;
    uint8_t beacon_interval[2];
    uint8_t capability_info[2];
    bool locked;
} wifi_beacon_t;

void copy_mac(uint8_t *dst, const uint8_t *srt) __attribute__((nonnull(1), nonnull(2)));
uint8_t generate_beacon_frame(uint8_t *raw_frame, const wifi_beacon_t *beacon) __attribute__((nonnull(1), nonnull(2)));
void populate_beacon(wifi_beacon_t *beacon, const uint8_t *ssid, const uint8_t ssid_length, const uint8_t *bssid, const uint8_t channel, const bool locked) __attribute__((nonnull(1), nonnull(2), nonnull(4)));
