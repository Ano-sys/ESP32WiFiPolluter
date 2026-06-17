#include <stdint.h>
#include "shared_defines.h"
#include "beacon_frame.h"
#include <string.h>

#define FRAME_CONTROL_BASE_OFFSET 0
#define FRAME_CONTROL_LENGTH 2

#define DURATION_BASE_OFFSET FRAME_CONTROL_BASE_OFFSET + FRAME_CONTROL_LENGTH
#define DURATION_BASE_LENGTH 2

#define ADDRESS_1_BASE_OFFSET DURATION_BASE_OFFSET + DURATION_BASE_LENGTH
#define ADDRESS_2_BASE_OFFSET ADDRESS_1_BASE_OFFSET + MAC_ADDR_SIZE
#define ADDRESS_3_BASE_OFFSET ADDRESS_2_BASE_OFFSET + MAC_ADDR_SIZE

#define SEQUENCE_CONTROL_BASE_OFFSET ADDRESS_3_BASE_OFFSET + MAC_ADDR_SIZE
#define SEQUENCE_CONTROL_LENGTH 2

#define TIMESTAMP_BASE_OFFSET SEQUENCE_CONTROL_BASE_OFFSET + SEQUENCE_CONTROL_LENGTH
#define TIMESTAMP_LENGTH 8

#define BEACON_INTERVAL_BASE_OFFSET TIMESTAMP_BASE_OFFSET + TIMESTAMP_LENGTH
#define BEACON_INTERVAL_LENGTH 2

#define CAPABILITY_INFO_BASE_OFFSET BEACON_INTERVAL_BASE_OFFSET + BEACON_INTERVAL_LENGTH
#define CAPABILITY_INFO_LENGTH 2

#define SSID_CONTROL_BASE_OFFSET CAPABILITY_INFO_BASE_OFFSET + CAPABILITY_INFO_LENGTH
#define SSID_CONTROL_LENGTH 2

#define SSID_BASE_OFFSET SSID_CONTROL_BASE_OFFSET + SSID_CONTROL_LENGTH

#define SUPPORTED_RATES_BASE_OFFSET(ssid_length) (SSID_BASE_OFFSET + ssid_length)
#define SUPPORTED_RATES_LENGTH 6

#define DS_PARAMETER_SET_BASE_OFFSET(ssid_length) (SUPPORTED_RATES_BASE_OFFSET(ssid_length) + SUPPORTED_RATES_LENGTH)
#define DS_PARAMETER_SET_LENGTH 3

#define RSN_BASE_OFFSET(ssid_length) (DS_PARAMETER_SET_BASE_OFFSET(ssid_length) + DS_PARAMETER_SET_LENGTH)
#define RSN_LENGTH 22

#define BEACON_FRAME_SIZE(ssid_length) (DS_PARAMETER_SET_BASE_OFFSET(ssid_length) + DS_PARAMETER_SET_LENGTH)
#define BEACON_FRAME_LOCKED_SIZE(ssid_length) (RSN_BASE_OFFSET(ssid_length) + RSN_LENGTH)

void copy_mac(uint8_t *dst, const uint8_t *src){
    memcpy((void*)dst, (const void*)src, MAC_ADDR_SIZE);
}

void populate_beacon(wifi_beacon_t *beacon, const uint8_t *ssid, const uint8_t ssid_length, const uint8_t *bssid, const uint8_t channel, const bool locked){
    beacon->ssid_length = ssid_length > MAX_SSID_SIZE ? MAX_SSID_SIZE : ssid_length;
    beacon->channel = channel;
    beacon->locked = locked;

    beacon->beacon_interval[0] = 0x64;
    beacon->beacon_interval[1] = 0;

    uint16_t cap = 0x0001;
    if(locked) cap |= 0x0010;
    cap |= 0x0400;

    beacon->capability_info[0] = cap & 0xff;
    beacon->capability_info[1] = cap >> 8;

    memcpy(beacon->ssid, ssid, beacon->ssid_length);
    copy_mac(beacon->bssid, bssid);
}

static const uint8_t rsn_wpa2_psk_ccmp[] = {
    0x30, 0x14,
    0x01, 0x00,
    0x00, 0x0f, 0xac, 0x04,
    0x01, 0x00,
    0x00, 0x0f, 0xac, 0x04, 
    0x01, 0x00,
    0x00, 0x0f, 0xac, 0x02,
    0x00, 0x00
};

uint8_t generate_beacon_frame(uint8_t *raw_frame, const wifi_beacon_t *beacon){
    raw_frame[FRAME_CONTROL_BASE_OFFSET] = 0x80;
    raw_frame[FRAME_CONTROL_BASE_OFFSET + 1] = 0;
    
    raw_frame[DURATION_BASE_OFFSET] = 0;
    raw_frame[DURATION_BASE_OFFSET + 1] = 0;

    static uint8_t broadcast_mac[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    copy_mac(raw_frame + ADDRESS_1_BASE_OFFSET, broadcast_mac);
    copy_mac(raw_frame + ADDRESS_2_BASE_OFFSET, beacon->bssid);
    copy_mac(raw_frame + ADDRESS_3_BASE_OFFSET, beacon->bssid);
    
    raw_frame[SEQUENCE_CONTROL_BASE_OFFSET] = 0;
    raw_frame[SEQUENCE_CONTROL_BASE_OFFSET + 1] = 0;

    for(int i = 0; i < TIMESTAMP_LENGTH; i++)
        raw_frame[i + TIMESTAMP_BASE_OFFSET] = 0;

    raw_frame[BEACON_INTERVAL_BASE_OFFSET] = beacon->beacon_interval[0];
    raw_frame[BEACON_INTERVAL_BASE_OFFSET + 1] = beacon->beacon_interval[1];

    raw_frame[CAPABILITY_INFO_BASE_OFFSET] = beacon->capability_info[0];
    raw_frame[CAPABILITY_INFO_BASE_OFFSET + 1] = beacon->capability_info[1];

    raw_frame[SSID_CONTROL_BASE_OFFSET] = 0x0;
    raw_frame[SSID_CONTROL_BASE_OFFSET + 1] = beacon->ssid_length;
    memcpy(raw_frame + SSID_BASE_OFFSET, beacon->ssid, beacon->ssid_length);

    raw_frame[SUPPORTED_RATES_BASE_OFFSET(beacon->ssid_length)] = 0x01;
    raw_frame[SUPPORTED_RATES_BASE_OFFSET(beacon->ssid_length) + 1] = 0x04;
    raw_frame[SUPPORTED_RATES_BASE_OFFSET(beacon->ssid_length) + 2] = 0x82;
    raw_frame[SUPPORTED_RATES_BASE_OFFSET(beacon->ssid_length) + 3] = 0x84;
    raw_frame[SUPPORTED_RATES_BASE_OFFSET(beacon->ssid_length) + 4] = 0x8b;
    raw_frame[SUPPORTED_RATES_BASE_OFFSET(beacon->ssid_length) + 5] = 0x96;

    raw_frame[DS_PARAMETER_SET_BASE_OFFSET(beacon->ssid_length)] = 0x03;
    raw_frame[DS_PARAMETER_SET_BASE_OFFSET(beacon->ssid_length) + 1] = 0x01;
    raw_frame[DS_PARAMETER_SET_BASE_OFFSET(beacon->ssid_length) + 2] = beacon->channel;

    if(!beacon->locked){
        return BEACON_FRAME_SIZE(beacon->ssid_length);    
    }

    for(int i = 0; i < RSN_LENGTH; i++) 
        raw_frame[RSN_BASE_OFFSET(beacon->ssid_length) + i] = rsn_wpa2_psk_ccmp[i];
    
    return BEACON_FRAME_LOCKED_SIZE(beacon->ssid_length);
}