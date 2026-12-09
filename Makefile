client: main.cpp interface.cpp reader.cpp writer.cpp auth.cpp communicator.cpp
	g++ -std=c++17 -Wall -o $@ $^ -lboost_program_options -lcryptopp
