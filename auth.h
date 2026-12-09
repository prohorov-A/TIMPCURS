/** @file
 *  @brief Функции аутентификации (хеш MD5, соль формирует клиент)
 */
#pragma once
#include <string>
namespace Auth {
/// Соль: 8 случайных байт в виде 16 hex-символов (SALT16)
std::string makeSalt();
/// HASH16 = MD5(SALT16 || PASSWORD) в виде 32 hex-символов (верхний регистр)
std::string makeHash(const std::string& salt16, const std::string& password);
/// MSGAUTH = LOGIN || SALT16 || HASH16
std::string makeMessage(const std::string& login, const std::string& password);
}
