
set(USB_DEBUG false)
if(${USB_DEBUG})
    pico_enable_stdio_usb(${CMAKE_PROJECT_NAME} 1)
    pico_enable_stdio_usb(bootloader 1)
    set_target_properties(bootloader PROPERTIES COMPILE_OPTIONS "-DFRAISE_BLD_DEBUG")
endif()

add_subdirectory(../../../modules modules)
target_link_libraries(${CMAKE_PROJECT_NAME}
    hardware_adc
    hardware_pwm
    settings_partition
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${projDir})

target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE PICO_FLASH_ASSUME_CORE1_SAFE=1)

