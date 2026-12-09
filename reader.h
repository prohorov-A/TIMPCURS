/** @file
 *  @brief Чтение исходных данных из текстового файла
 */
#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "errors.h"

/// Набор векторов int32_t
typedef std::vector<std::vector<int32_t>> Data;

/** @brief Читает текстовый файл.
 *  @details Формат: число векторов N; далее N раз: длина вектора L и L целых чисел.
 */
class DataReader {
    std::string fileName;
public:
    explicit DataReader(const std::string& name) : fileName(name) {}
    /// @throw IOError при ошибке открытия/чтения/неверном формате
    Data read();
};
