#include "interface.h"
#include <sstream>
#include <iostream>

Interface::Interface() : desc("Allowed options")
{
    desc.add_options()
    ("help,h", "Show help")
    ("input,i",  po::value<std::string>(&params.inFileName)->default_value("input.txt"),
        "Input text file")
    ("output,o", po::value<std::string>(&params.outFileName)->default_value("output.bin"),
        "Output binary file")
    ("address,a", po::value<std::string>(&params.address)->default_value("127.0.0.1"),
        "Server IPv4 address")
    ("port,p", po::value<uint16_t>(&params.port)->default_value(33333),
        "Server port")
    ("user,u", po::value<std::string>(&params.userName)->required(), "User name")
    ("password,P", po::value<std::string>(&params.password),
        "Password (asked interactively if omitted)");
}

bool Interface::Parser(int argc, const char** argv)
{
    po::store(po::parse_command_line(argc, argv, desc), vm);
    if (vm.count("help") || argc == 1)
        return false;
    po::notify(vm);
    if (params.password.empty()) {
        std::cout << "Password: ";
        std::getline(std::cin, params.password);
    }
    return true;
}

std::string Interface::getDescription()
{
    std::ostringstream ss;
    ss << desc;
    return ss.str();
}
