#pragma once

/**
 * @defgroup Defines_Module Macro và cấu hình hệ thống
 * @brief Chứa các định nghĩa model, version, đường dẫn file và cổng UART BLE
 * @{
 */

/**
 * @brief Model thiết bị theo nền tảng.
 *
 * - Trên OpenWRT: `"RD_HC_FULL"`
 * - Trên ESP32/ESP_PLATFORM: `"RD_HC_MINI"`
 * - Trên các nền tảng khác: `"RD_HC_V2"`
 */
#ifndef MODEL
#ifdef __OPENWRT__
#define MODEL "RD_HC_FULL"
#elif defined(ESP_PLATFORM)
#define MODEL "RD_HC_MINI"
#else
#define MODEL "RD_HC"
#endif
#endif

/**
 * @brief Chuyển macro thành chuỗi.
 */
#define STR_(x) #x
#define STR(x) STR_(x)

/**
 * @brief Phiên bản firmware theo nền tảng.
 *
 * - ESP_PLATFORM: trên esp
 * - Các nền tảng khác
 */
#ifndef VERSION
#ifdef ESP_PLATFORM
#define VERSION "2.2.0"
#else
#define VERSION "2.2.0"
#endif
#endif

/**
 * @brief Loại thiết bị
 */
#ifndef TYPE_DEVICE
#define TYPE_DEVICE "GATEWAY_HC02"
#endif

/**
 * @brief Đường dẫn các file cấu hình, chứng chỉ, log theo nền tảng.
 */
#if defined(__OPENWRT__)
#define CONFIG_FILE_NAME "/root/smh/config.json" /**< File cấu hình JSON */
#define TMP_FOLDER "/tmp/"                       /**< Thư mục tạm thời */
#define CERT_FILE_NAME "/root/smh/server.pem"    /**< File chứng chỉ SSL */
#define LOG_FILE_PATH "/root/smh/"               /**< Thư mục log */
#define LOG_FILE_NAME "smh-"                     /**< Prefix file log */
#else
#define CONFIG_FILE_NAME "config.json"
#define TMP_FOLDER ""
#define CERT_FILE_NAME "./server.pem"
#define LOG_FILE_PATH ""
#define LOG_FILE_NAME "smh-"
#endif

/**
 * @brief Tên file cơ sở dữ liệu SQLite theo nền tảng.
 */
#ifndef DB_NAME
#ifdef __OPENWRT__
#define DB_NAME "/root/smh/smh.sqlite"
#elif defined(ESP_PLATFORM)
#define DB_NAME "/spiffs/smh.sqlite"
#else
#define DB_NAME "./smh.sqlite"
#endif
#endif

/**
 * @brief Cổng UART cho BLE theo nền tảng.
 *
 * - OpenWRT: `/dev/ttyS1`
 * - ESP_PLATFORM: không định nghĩa (ESP32 dùng UART khác)
 * - Nền tảng khác: `/dev/ttyUSB0`
 */
#ifndef BLE_UART_PORT
#ifdef __OPENWRT__
#define BLE_UART_PORT "/dev/ttyS1"
#elif defined(ESP_PLATFORM)
#else
#define BLE_UART_PORT "/dev/ttyUSB0"
#endif
#endif

/** @} */ // Kết thúc nhóm Defines_Module
