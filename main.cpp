#include "iostream"
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <ios>
#include <string_view>

std::vector<uint8_t> memory{};
uint32_t programCounter{};

void loadROM(std::string_view path) 
{
	std::ifstream file{path.data(), std::ios::ate | std::ios::binary}; 
	std::streamsize size = file.tellg(); 
	memory.resize(size); 
	file.seekg(std::ios::beg); 
	file.read(reinterpret_cast<char*>(memory.data()), size); 
	programCounter = memory[0];
}


uint32_t fetchInstruction() 
{
	uint32_t instruction = memory[programCounter] | 
			       memory[programCounter + 1] << 8 | 
			       memory[programCounter+2] <<   16 |
			       memory[programCounter + 3] << 24;

	return instruction;
}


void decode() 
{

	programCounter += 4; 
}

int main() 
{
	loadROM("./test_roms/cpu_test/CPUTest.gba"); 

	while (programCounter < memory.size()) 
	{
		decode();
	}

}
