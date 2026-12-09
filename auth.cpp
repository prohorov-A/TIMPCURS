#define CRYPTOPP_ENABLE_NAMESPACE_WEAK 1
#include "auth.h"
#include <cryptopp/hex.h>
#include <cryptopp/md5.h>
#include <cryptopp/osrng.h>
namespace CPP = CryptoPP;

std::string Auth::makeSalt()
{
    constexpr int salt_size = 8;
    CPP::byte salt[salt_size];
    CPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(salt, salt_size);
    std::string s;
    CPP::ArraySource(salt, salt_size, true,
        new CPP::HexEncoder(new CPP::StringSink(s)));
    return s;
}

std::string Auth::makeHash(const std::string& salt16, const std::string& password)
{
    CPP::Weak::MD5 md5;
    std::string h;
    CPP::StringSource(salt16 + password, true,
        new CPP::HashFilter(md5,
            new CPP::HexEncoder(new CPP::StringSink(h))));
    return h;
}

std::string Auth::makeMessage(const std::string& login, const std::string& password)
{
    std::string salt = makeSalt();
    return login + salt + makeHash(salt, password);
}
