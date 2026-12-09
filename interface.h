/** @file
 *  @brief Модуль интерфейса командной строки (вариант 14)
 */
#pragma once
#include <boost/program_options.hpp>
#include <string>
namespace po = boost::program_options;

/// Параметры, полученные из командной строки
struct Params {
    std::string inFileName;   ///< текстовый файл с исходными данными
    std::string outFileName;  ///< двоичный файл с результатами
    std::string address;      ///< адрес сервера
    uint16_t    port = 0;     ///< порт сервера
    std::string userName;     ///< логин
    std::string password;     ///< пароль
};

/// Разбор параметров командной строки
class Interface {
    po::options_description desc;
    po::variables_map vm;
    Params params;
public:
    Interface();
    /// @return false, если запрошена справка
    bool Parser(int argc, const char** argv);
    std::string getDescription();
    Params getParams() { return params; }
};
