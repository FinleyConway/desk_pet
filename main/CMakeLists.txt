idf_component_register(
    SRCS 
        "main.cpp"
        "app/hardware.cpp"
        "state_machine/states/video_player_state.cpp"
        "state_machine/states/video_selector_state.cpp"
    INCLUDE_DIRS "."
    PRIV_REQUIRES fatfs sdmmc driver esp_driver_i2s esp_driver_i2c esp_driver_gpio
)

target_compile_options(${COMPONENT_LIB} PRIVATE -std=gnu++26)