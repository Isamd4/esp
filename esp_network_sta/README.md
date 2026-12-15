# ESP Network STA

Connects an ESP32 to a Wi-Fi access point as a station (STA) and makes an HTTP
request every five seconds. The code is split into three small modules.

| Module | File | Job |
| --- | --- | --- |
| NVS | [`src/network/nvs_module.c`](main/src/network/nvs_module.c) | Initialise flash storage (erasing it if it is full or from a newer format); Wi-Fi needs it |
| Wi-Fi | [`src/network/wifi_module.c`](main/src/network/wifi_module.c) | Create the default STA interface, connect, log the IP address, reconnect after a disconnect |
| HTTP client | [`src/network/http_client_module.c`](main/src/network/http_client_module.c) | `GET http://httpbin.org/redirect/2`, log every HTTP event, the body, status code and content length |

```mermaid
sequenceDiagram
    participant App as app_main
    participant W as Wi-Fi driver
    participant S as httpbin.org
    App->>W: nvs_driver_init, wifi_driver_init
    W-->>App: STA_START → esp_wifi_connect
    W-->>App: GOT_IP (logged)
    loop every 5 s
        App->>S: GET /redirect/2
        S-->>App: 302 → 302 → 200
    end
```

## Configuration

The SSID and password are committed as `*******`. Put your own in
[`wifi_module.c`](main/src/network/wifi_module.c) before flashing, and don't
commit them:

```c
wifi_config_t wifi_config ={.sta={.ssid="*******",.password="*******"}};
```

## Build & run

```bash
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

## Known issues

- The loop starts sending requests straight away, without waiting for
  `ap_connected`, so the first requests fail until Wi-Fi is up.
- Every disconnect logs "SSID ODER PASSWORD IST FALSCH" (wrong SSID or
  password), whatever the real reason was.
