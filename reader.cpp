#include "reader.h"
#include <fstream>

Data DataReader::read()
{
    std::ifstream f(fileName);
    if (!f) throw IOError("File " + fileName + ": cannot open");
    uint32_t n;
    if (!(f >> n)) throw IOError("File " + fileName + ": bad vector count");
    Data data;
    for (uint32_t i = 0; i < n; ++i) {
        uint32_t len;
        if (!(f >> len)) throw IOError("File " + fileName + ": bad vector length");
        std::vector<int32_t> v;
        for (uint32_t j = 0; j < len; ++j) {
            int64_t x;
            if (!(f >> x) || x < INT32_MIN || x > INT32_MAX)
                throw IOError("File " + fileName + ": bad int32 value");
            v.push_back(static_cast<int32_t>(x));
        }
        data.push_back(std::move(v));
    }
    return data;
}
