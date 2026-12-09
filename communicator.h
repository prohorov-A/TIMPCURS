/** @file
 *  @brief Сетевое взаимодействие с сервером (IPv4, TCP)
 */
#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "errors.h"
#include "reader.h"

class Communicator {
    int s = -1;
    std::string addr, login, password;
    uint16_t port;
    void sendAll(const void* p, size_t n);
    void recvAll(void* p, size_t n);
public:
    Communicator(const std::string& a, uint16_t p, const std::string& l, const std::string& pw)
        : addr(a), login(l), password(pw), port(p) {}
    ~Communicator();
    /// Создать сокет, привязать адрес, подключиться
    void connectToServer();
    /// Передать MSGAUTH, принять OK/ERR
    void authenticate();
    /// Передать векторы, принять результат по каждому
    std::vector<int32_t> process(const Data& data);
};
