idf_component_register(
    SRCS "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES wifi nvs_flash website Bluetooth
)