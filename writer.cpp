#include "writer.h"
#include <fstream>

void DataWriter::write(const std::vector<int32_t>& results)
{
    std::ofstream f(fileName, std::ios::binary);
    if (!f) throw IOError("File " + fileName + ": cannot create");
    uint32_t n = results.size();
    f.write(reinterpret_cast<const char*>(&n), sizeof n);
    f.write(reinterpret_cast<const char*>(results.data()), n * sizeof(int32_t));
    if (!f) throw IOError("File " + fileName + ": write error");
}
