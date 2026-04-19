#ifndef TEST_MOCKS_NVS_H
#define TEST_MOCKS_NVS_H

#include "esp_err.h"
#include <stddef.h>

typedef int nvs_handle_t;
typedef int nvs_open_mode_t;

#define NVS_READONLY 1
#define NVS_READWRITE 2

#define ESP_ERR_NVS_NOT_FOUND 0x1101
#define ESP_ERR_NVS_NO_FREE_PAGES 0x1102
#define ESP_ERR_NVS_NEW_VERSION_FOUND 0x1103

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t nvs_flash_init(void);
esp_err_t nvs_flash_erase(void);
esp_err_t nvs_open(const char* ns_name, nvs_open_mode_t mode, nvs_handle_t* out_handle);
void nvs_close(nvs_handle_t handle);
esp_err_t nvs_commit(nvs_handle_t handle);
esp_err_t nvs_get_u32(nvs_handle_t handle, const char* key, uint32_t* out_value);
esp_err_t nvs_set_u32(nvs_handle_t handle, const char* key, uint32_t value);
esp_err_t nvs_get_u8(nvs_handle_t handle, const char* key, uint8_t* out_value);
esp_err_t nvs_set_u8(nvs_handle_t handle, const char* key, uint8_t value);
esp_err_t nvs_get_str(nvs_handle_t handle, const char* key, char* out_value, size_t* len);
esp_err_t nvs_set_str(nvs_handle_t handle, const char* key, const char* value);

#ifdef __cplusplus
}
#endif

#endif
