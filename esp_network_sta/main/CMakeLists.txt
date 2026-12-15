idf_component_register(SRCS "esp_network_sta.c"
                            "src/network/wifi_module.c"
                            "src/network/nvs_module.c"
                            "src/network/http_client_module.c"
                    INCLUDE_DIRS "."
                                 "include"
                                 "include/network"

                    )
