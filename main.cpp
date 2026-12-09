/** @file
 *  @brief Программа-клиент, вариант 14: текстовый вход, двоичный выход,
 *         int32_t, MD5, соль формирует клиент.
 */
#include <iostream>
#include "interface.h"
#include "reader.h"
#include "writer.h"
#include "communicator.h"

int main(int argc, const char** argv)
{
    try {
        Interface iface;
        if (!iface.Parser(argc, argv)) {
            std::cout << iface.getDescription();
            return 0;
        }
        Params p = iface.getParams();
        DataReader reader(p.inFileName);
        Data data = reader.read();
        Communicator comm(p.address, p.port, p.userName, p.password);
        comm.connectToServer();
        comm.authenticate();
        auto results = comm.process(data);
        DataWriter writer(p.outFileName);
        writer.write(results);
        return 0;
    } catch (po::error& e) {
        std::cerr << "error: " << e.what() << "\nUse -h for help\n";
        return 1;
    } catch (ProgramError& e) {
        std::cerr << e.what() << "\n";
        return 2;
    } catch (std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 3;
    }
}
