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
	uint32_t instruction_format = 0x00800090; 
	uint32_t mask = 0x0FC000F0; 

	return (instruction & mask) == instruction_format;
}

bool isSingleDataSwap(uint32_t instruction) 
{
	uint32_t instruction_format = 0x01000090;
	uint32_t mask = 0x0FB00FF0; 

	return (instruction & mask) == instruction_format;
}


bool isHalfWordDataTransfer(uint32_t instruction) 
{
	uint32_t instruction_format = 0x00000090;

	uint32_t mask = 0x0E000090; 

	if ((instruction & mask) != instruction_format) 
	{
		return false;
	}

	uint8_t sh = (instruction >> 5) & 0x03;

	return sh != 0x00;
}


bool isSingleDataTransfer(uint32_t instruction) 
{
	uint32_t instruction_format = 0x04000000;
	uint32_t mask = 0x0C000000;

	return (instruction & mask) == instruction_format;
}

bool isDataProcessing(uint32_t instruction) 
{
    uint32_t mask = 0x0C000000;
    uint32_t instruction_format = 0x00000000;

    return (instruction & mask) == instruction_format;
}


bool isBranch(uint32_t instruction) 
{
	uint32_t instruction_format = 0x08000000;
	uint32_t mask = 0x0E000000;

	return (instruction & mask) == instruction_format;
}

bool isBlockDataTransfer(uint32_t instruction) 
{
	uint32_t instruction_format = 0x0A000000;
	uint32_t mask = 0x0E000000;

	return (instruction & mask) == instruction_format;
}

bool isSoftwareInterrupt(uint32_t instruction) 
{
	uint32_t mask = 0x0F000000; 
	uint32_t instruction_format = 0x0F000000;

    return (instruction & mask) == instruction_format; 
}

bool isCoprocessorInstruction(uint32_t instruction) 
{
    uint32_t mask = 0x0C000000;
    uint32_t instruction_format = 0x0C000000;
    if (isSoftwareInterrupt(instruction)) 
    {
		return false;
    }
    return (instruction & mask) == instruction_format;
}

void decode() 
{
	uint32_t instruction = fetchInstruction(); 	
	if (isBranchAndExchange(instruction)) 
	{

		std::cout << "Branch And Exchange" << '\n';
	}

	else if (isBranch(instruction)) 
	{
		std::cout << "Branch Instruction" << '\n';
	}
	else if (isBlockDataTransfer(instruction)) 
	{
		std::cout << "Block Data Transfer" << '\n';
	}
	else if (isSingleDataTransfer(instruction)) 
	{
		std::cout << "Single Data Transfer" << '\n';
	}
	else if (isSoftwareInterrupt(instruction)) 
	{

		std::cout << "Software Interrupt" << '\n';
	}
	else if (isCoprocessorInstruction(instruction)) 
	{

		std::cout << "Coprocessor Instruction" << '\n';
	}

	else if (isSingleDataSwap(instruction)) 
	{
		std::cout << "Single Data Swap" << '\n';
	}
	else if (isHalfWordDataTransfer(instruction)) 
	{

		std::cout << "HalfWord Data Instruction" << '\n';
	}
	else if (isMultiply(instruction)) 
	{ 

		std::cout << "Multiply Instruction" << '\n';
	}
	else if (isDataProcessing(instruction)) 
	{ 
		std::cout << "Data Processing" << '\n';
	}
	else 
	{
		std::cout << "Undefined" << '\n';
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
