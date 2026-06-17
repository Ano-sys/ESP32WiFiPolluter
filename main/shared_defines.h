#pragma once

#ifdef MAC_ADDR_SIZE
#undef MAC_ADDR_SIZE
#endif
#define MAC_ADDR_SIZE 6

#ifdef MAX_SSID_SIZE
#undef MAX_SSID_SIZE
#endif
#define MAX_SSID_SIZE 32

#ifdef MAX_WIFI_BEACON_SIZE
#undef MAX_WIFI_BEACON_SIZE
#endif
#define MAX_WIFI_BEACON_SIZE 256