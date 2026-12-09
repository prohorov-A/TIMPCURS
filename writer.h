/** @file
 *  @brief Запись результатов в двоичный файл
 */
#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "errors.h"

/// Пишет результаты (int32_t по одному на вектор) в двоичный файл
class DataWriter {
    std::string fileName;
public:
    explicit DataWriter(const std::string& name) : fileName(name) {}
    /// @throw IOError при ошибке записи
    void write(const std::vector<int32_t>& results);
};
