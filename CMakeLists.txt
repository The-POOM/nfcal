set(component_srcs
    "src/pltf/pltf_gpio.c"
    "src/pltf/pltf_timer.c"
    "src/rfal/rfal_analogConfig.c"
    "src/rfal/rfal_cd.c"
    "src/rfal/rfal_crc.c"
    "src/rfal/rfal_dpo.c"
    "src/rfal/rfal_iso15693_2.c"
    "src/rfal/rfal_isoDep.c"
    "src/rfal/rfal_nfca.c"
    "src/rfal/rfal_nfcb.c"
    "src/rfal/rfal_nfc.c"
    "src/rfal/rfal_nfcDep.c"
    "src/rfal/rfal_nfcf.c"
    "src/rfal/rfal_nfcv.c"
    "src/rfal/rfal_rfst25r3916.c"
    "src/rfal/rfal_st25tb.c"
    "src/rfal/rfal_st25xv.c"
    "src/rfal/rfal_t1t.c"
    "src/rfal/rfal_t2t.c"
    "src/rfal/rfal_t4t.c"
    "src/st25/st25r3916_aat.c"
    "src/st25/st25r3916.c"
    "src/st25/st25r3916_com.c"
    "src/st25/st25r3916_irq.c"
    "src/st25/st25r3916_led.c"
)
idf_component_register(SRCS "${component_srcs}"
                       REQUIRES "driver esp_timer i2c esp_driver_gpio" 
                       INCLUDE_DIRS "." "include" "include/pltf" "include/st25" "include/rfal")

target_compile_definitions(${COMPONENT_LIB} PUBLIC RFAL_USE_I2C=1)

target_compile_definitions(${COMPONENT_LIB} PUBLIC ST25R3916=1)
