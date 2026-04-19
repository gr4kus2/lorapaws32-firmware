#include "nvs.h"
#include <map>
#include <string>
#include <cstring>

namespace mock_nvs {

struct Storage {
    std::map<std::string, uint32_t> u32_values;
    std::map<std::string, uint8_t> u8_values;
    std::map<std::string, std::string> str_values;
    bool flash_erased = false;
    bool initialized = false;
    nvs_handle_t next_handle = 1;
    nvs_open_mode_t open_mode = NVS_READONLY;
};

static Storage storage;

void reset_nvs_mock() {
    storage = Storage{};
}

void set_u32(const char* key, uint32_t value) {
    storage.u32_values[key] = value;
}

void set_u8(const char* key, uint8_t value) {
    storage.u8_values[key] = value;
}

void set_str(const char* key, const char* value) {
    storage.str_values[key] = value;
}

void set_init_erased(bool erased) {
    storage.flash_erased = erased;
}

void set_initialize_should_fail(bool fail) {
    storage.initialized = !fail;
}

bool was_erase_called() {
    return storage.flash_erased;
}

nvs_open_mode_t get_last_open_mode() {
    return storage.open_mode;
}

}

extern "C" {

esp_err_t nvs_flash_init(void) {
    using namespace mock_nvs;
    if (!storage.initialized) {
        return ESP_ERR_NVS_NO_FREE_PAGES;
    }
    return ESP_OK;
}

esp_err_t nvs_flash_erase(void) {
    using namespace mock_nvs;
    storage.flash_erased = true;
    storage.u32_values.clear();
    storage.u8_values.clear();
    storage.str_values.clear();
    storage.initialized = true;
    return ESP_OK;
}

esp_err_t nvs_open(const char* ns_name, nvs_open_mode_t mode, nvs_handle_t* out_handle) {
    (void)ns_name;
    using namespace mock_nvs;
    storage.open_mode = mode;
    if (out_handle == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    *out_handle = storage.next_handle++;
    return ESP_OK;
}

void nvs_close(nvs_handle_t handle) {
    (void)handle;
}

esp_err_t nvs_commit(nvs_handle_t handle) {
    (void)handle;
    return ESP_OK;
}

esp_err_t nvs_get_u32(nvs_handle_t handle, const char* key, uint32_t* out_value) {
    (void)handle;
    using namespace mock_nvs;
    if (out_value == nullptr || key == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    auto it = storage.u32_values.find(key);
    if (it == storage.u32_values.end()) {
        return ESP_ERR_NVS_NOT_FOUND;
    }
    *out_value = it->second;
    return ESP_OK;
}

esp_err_t nvs_set_u32(nvs_handle_t handle, const char* key, uint32_t value) {
    (void)handle;
    using namespace mock_nvs;
    if (key == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    storage.u32_values[key] = value;
    return ESP_OK;
}

esp_err_t nvs_get_u8(nvs_handle_t handle, const char* key, uint8_t* out_value) {
    (void)handle;
    using namespace mock_nvs;
    if (out_value == nullptr || key == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    auto it = storage.u8_values.find(key);
    if (it == storage.u8_values.end()) {
        return ESP_ERR_NVS_NOT_FOUND;
    }
    *out_value = it->second;
    return ESP_OK;
}

esp_err_t nvs_set_u8(nvs_handle_t handle, const char* key, uint8_t value) {
    (void)handle;
    using namespace mock_nvs;
    if (key == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    storage.u8_values[key] = value;
    return ESP_OK;
}

esp_err_t nvs_get_str(nvs_handle_t handle, const char* key, char* out_value, size_t* len) {
    (void)handle;
    using namespace mock_nvs;
    if (out_value == nullptr || key == nullptr || len == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    auto it = storage.str_values.find(key);
    if (it == storage.str_values.end()) {
        return ESP_ERR_NVS_NOT_FOUND;
    }
    size_t copy_len = (*len == 0) ? 0 : std::min(it->second.size(), *len - 1);
    if (copy_len > 0) {
        std::memcpy(out_value, it->second.c_str(), copy_len);
    }
    out_value[copy_len] = '\0';
    *len = it->second.size() + 1;
    return ESP_OK;
}

esp_err_t nvs_set_str(nvs_handle_t handle, const char* key, const char* value) {
    (void)handle;
    using namespace mock_nvs;
    if (key == nullptr || value == nullptr) {
        return ESP_ERR_INVALID_ARG;
    }
    storage.str_values[key] = value;
    return ESP_OK;
}

}
