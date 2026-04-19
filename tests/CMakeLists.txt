cmake_minimum_required(VERSION 3.16)
project(tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_COVERAGE "Enable code coverage reporting" OFF)

if(ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        set(COVERAGE_FLAGS --coverage -fprofile-arcs -ftest-coverage)
    endif()
endif()

include(FetchContent)
FetchContent_Declare(
    catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.4.0
    FIND_PACKAGE_ARGS
)

set(CATCH_CONFIG_FALLBACK_STRINGIFIER ON)
FetchContent_MakeAvailable(catch2)

if(ENABLE_COVERAGE)
    find_program(GCOV gcov)
    if(GCOV)
        enable_testing()

        set(COVERAGE_TEST_TARGETS "")
        foreach(target test_nmea_parser test_button_handler test_led_driver test_lora_driver test_ble test_geofence test_gps_geofence test_config)
            if(TARGET ${target})
                list(APPEND COVERAGE_TEST_TARGETS $<TARGET_FILE:${target}>)
            endif()
        endforeach()

        add_custom_target(coverage
            COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
            COMMAND lcov --directory ${CMAKE_BINARY_DIR} --capture --output-file coverage.info
            COMMAND lcov --remove coverage.info '*/_deps/*' '*/tests/*' --output-file coverage.filtered.info
            COMMAND lcov --list coverage.filtered.info
            DEPENDS ${COVERAGE_TEST_TARGETS}
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Generate code coverage report"
        )
    endif()
endif()

add_executable(test_nmea_parser test_nmea_parser.cpp)
target_include_directories(test_nmea_parser PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_nmea_parser PRIVATE Catch2::Catch2WithMain)
if(COVERAGE_FLAGS)
    target_compile_options(test_nmea_parser PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_nmea_parser PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_button_handler test_button_handler.cpp
    src/esp_timer_mock.cpp
    src/gpio_mock.cpp
    ${CMAKE_SOURCE_DIR}/../main/button_handler.cpp
)
target_include_directories(test_button_handler PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_button_handler PRIVATE Catch2::Catch2WithMain)
if(COVERAGE_FLAGS)
    target_compile_options(test_button_handler PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_button_handler PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_led_driver test_led_driver.cpp
    src/gpio_mock.cpp
    ${CMAKE_SOURCE_DIR}/../main/gpio_driver.cpp
    ${CMAKE_SOURCE_DIR}/../main/led_driver.cpp
)
target_include_directories(test_led_driver PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_led_driver PRIVATE Catch2::Catch2WithMain)
if(COVERAGE_FLAGS)
    target_compile_options(test_led_driver PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_led_driver PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_lora_driver test_lora_driver.cpp
    src/esp_timer_mock.cpp
    src/gpio_mock.cpp
    src/spi_mock.cpp
    src/event_groups_mock.cpp
    ${CMAKE_SOURCE_DIR}/../main/lora/sx1262.cpp
)
target_include_directories(test_lora_driver PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_lora_driver PRIVATE Catch2::Catch2WithMain)
if(COVERAGE_FLAGS)
    target_compile_options(test_lora_driver PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_lora_driver PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_ble test_ble.cpp)
target_include_directories(test_ble PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)
target_link_libraries(test_ble PRIVATE Catch2::Catch2WithMain)
if(COVERAGE_FLAGS)
    target_compile_options(test_ble PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_ble PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_geofence test_geofence.cpp
    ${CMAKE_SOURCE_DIR}/../main/geofence.cpp
)
target_include_directories(test_geofence PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_geofence PRIVATE Catch2::Catch2WithMain m)
if(COVERAGE_FLAGS)
    target_compile_options(test_geofence PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_geofence PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_gps_geofence test_gps_geofence.cpp
    ${CMAKE_SOURCE_DIR}/../main/geofence.cpp
)
target_include_directories(test_gps_geofence PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_gps_geofence PRIVATE Catch2::Catch2WithMain m)
if(COVERAGE_FLAGS)
    target_compile_options(test_gps_geofence PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_gps_geofence PRIVATE ${COVERAGE_FLAGS})
endif()

add_executable(test_config test_config.cpp
    src/nvs_mock.cpp
    ${CMAKE_SOURCE_DIR}/../main/config.cpp
    ${CMAKE_SOURCE_DIR}/../main/geofence.cpp
)
target_include_directories(test_config PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/../main
)
target_link_libraries(test_config PRIVATE Catch2::Catch2WithMain)
if(COVERAGE_FLAGS)
    target_compile_options(test_config PRIVATE ${COVERAGE_FLAGS})
    target_link_options(test_config PRIVATE ${COVERAGE_FLAGS})
endif()

# add_executable(test_accelerometer test_accelerometer.cpp
#     src/i2c_mock.cpp
#     src/gpio_mock.cpp
#     src/esp_sleep_mock.cpp
#     ${CMAKE_SOURCE_DIR}/../main/accelerometer.cpp
# )
# target_include_directories(test_accelerometer PRIVATE
#     ${CMAKE_SOURCE_DIR}/include
#     ${CMAKE_SOURCE_DIR}/../main
# )
# target_link_libraries(test_accelerometer PRIVATE Catch2::Catch2WithMain)
# if(COVERAGE_FLAGS)
#     target_compile_options(test_accelerometer PRIVATE ${COVERAGE_FLAGS})
#     target_link_options(test_accelerometer PRIVATE ${COVERAGE_FLAGS})
# endif()

# add_executable(test_battery test_battery.cpp
#     src/adc_mock.cpp
#     ${CMAKE_SOURCE_DIR}/../main/battery.cpp
# )
# target_include_directories(test_battery PRIVATE
#     ${CMAKE_SOURCE_DIR}/include
#     ${CMAKE_SOURCE_DIR}/../main
# )
# target_link_libraries(test_battery PRIVATE Catch2::Catch2WithMain)
# if(COVERAGE_FLAGS)
#     target_compile_options(test_battery PRIVATE ${COVERAGE_FLAGS})
#     target_link_options(test_battery PRIVATE ${COVERAGE_FLAGS})
# endif()
