#include "iostream"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <string_view>
#include <sys/types.h>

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
			       memory[programCounter + 2] <<  16 |
			       memory[programCounter + 3] << 24;

	return instruction;
}


uint8_t decodeBit7_4(uint32_t instruction) {
	return (instruction >> 4) & 0xF;
}

uint8_t decodeBit27_24(uint32_t instruction) {
	return (instruction >> 24) & 0xF; 
}

uint8_t decodeBit27_23(uint32_t instruction) {
	return (instruction >> 23) & 0x1F;
}

uint8_t decodeBit27_26(uint32_t instruction) {
	return (instruction >> 26) & 0x03; 
}


void decodeCondition(uint32_t instruction) 
{
	uint32_t conditiion = (instruction >> 28) & 0xF; 
	switch (conditiion) 
	{
		case 0x0:
			std::cout << "EQ" << '\n';
		break;

		case 0x1:
			std::cout << "NE" << '\n';
			break;

		case 0x2:
			std::cout << "CS" << '\n';
			break;

		case 0x3:
			std::cout << "CC" << '\n';
			break;

		case 0x4:
			std::cout << "MI" << '\n';
			break;

		case 0x5:
			std::cout << "PL" << '\n';
			break;

		case 0x6:
			std::cout << "VS" << '\n';
			break;

		case 0x7:
			std::cout << "VC" << '\n';
			break;

		case 0x8:
			std::cout << "HI" << '\n';
			break;

		case 0x9:
			std::cout << "LS" << '\n';
			break;

		case 0xA:
			std::cout << "GE" << '\n';
			break;

		case 0xB:
			std::cout << "LT" << '\n';
			break;

		case 0xC:
			std::cout << "GT" << '\n';
			break;

		case 0xD:
			std::cout << "LE" << '\n';
			break;

		case 0xE:
			std::cout << "AL" << '\n';
			break;
		default:
			std::cout << "Not Executed" << '\n';
			break;

	}
} 

bool isBranchAndExchange(uint32_t instruction) 
{
	uint32_t instruction_format = 0x012FFF10; 
	uint32_t mask = 0x0FFFFFF0;
	return (instruction & mask) == instruction_format;
}

bool isMultiply(uint32_t instruction) 
{
	uint32_t instruction_format = 0x00000090; 
	uint32_t mask = 0x0FC000F0; 
	return (instruction & mask) == instruction_format;
}

bool isMultiplyLong(uint32_t instruction) 
{

}

void decode() 
{
	uint32_t instruction = fetchInstruction(); 	
	if (isBranchAndExchange(instruction)) 
	{
		std::cout << "Is Branch And Exchange" << '\n';
	} else if (isMultiply(instruction)) {
		std::cout << "Is Multiply " << '\n';
	}

	programCounter += 4; 
}

int main() 
{
	loadROM("./test_roms/arm_wrestler/armwrestler.gba"); 
	while (programCounter < memory.size()) 
	{
		decode();
	}

}
