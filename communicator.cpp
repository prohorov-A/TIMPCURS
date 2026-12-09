#include "communicator.h"
#include "auth.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <memory>
#include <system_error>

static void check(long rc, const char* what)
{
    if (rc == -1)
        throw NetworkError(std::string(what) + ": " + std::error_code(errno, std::generic_category()).message());
}

Communicator::~Communicator() { if (s != -1) close(s); }

void Communicator::connectToServer()
{
    s = socket(AF_INET, SOCK_STREAM, 0);
    check(s, "socket");
    timeval timeout{180, 0};
    check(setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout), "setsockopt");

    std::unique_ptr<sockaddr_in> self(new sockaddr_in);
    self->sin_family = AF_INET;
    self->sin_port = 0;
    self->sin_addr.s_addr = 0;
    check(bind(s, reinterpret_cast<const sockaddr*>(self.get()), sizeof(sockaddr_in)), "bind");

    std::unique_ptr<sockaddr_in> serv(new sockaddr_in);
    serv->sin_family = AF_INET;
    serv->sin_port = htons(port);
    in_addr_t ip = inet_addr(addr.c_str());
    if (ip == INADDR_NONE) throw NetworkError("Bad server address: " + addr);
    serv->sin_addr.s_addr = ip;
    check(connect(s, reinterpret_cast<const sockaddr*>(serv.get()), sizeof(sockaddr_in)), "connect");
}

void Communicator::sendAll(const void* p, size_t n)
{
    ssize_t rc = send(s, p, n, 0);
    check(rc, "send");
    if (static_cast<size_t>(rc) != n) throw NetworkError("send: incomplete");
}

void Communicator::recvAll(void* p, size_t n)
{
    ssize_t rc = recv(s, p, n, MSG_WAITALL);
    check(rc, "recv");
    if (static_cast<size_t>(rc) != n) throw NetworkError("recv: incomplete data");
}

void Communicator::authenticate()
{
    std::string msg = Auth::makeMessage(login, password);
    sendAll(msg.data(), msg.size());
    char ans[3];
    ssize_t rc = recv(s, ans, sizeof ans, 0);
    check(rc, "recv");
    if (!(rc == 2 && ans[0] == 'O' && ans[1] == 'K'))
        throw AuthError("Authentication failed");
}

std::vector<int32_t> Communicator::process(const Data& data)
{
    uint32_t n = data.size();
    sendAll(&n, sizeof n);
    std::vector<int32_t> results;
    for (const auto& v : data) {
        uint32_t len = v.size();
        sendAll(&len, sizeof len);
        if (len) sendAll(v.data(), len * sizeof v[0]);
        int32_t res;
        recvAll(&res, sizeof res);
        results.push_back(res);
    }
    return results;
}
