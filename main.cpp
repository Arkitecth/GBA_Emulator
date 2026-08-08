#include "iostream"
#include <bitset>
#include <cstddef>
#include <cstdint>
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


void decode() 
{
	uint32_t instruction = fetchInstruction(); 	


	uint8_t family_highend = decodeBit27_24(instruction); 

	uint8_t family_lowend = decodeBit7_4(instruction); 

	switch (family_highend) 
	{
		case 0x1:
			if (family_lowend == 0x01) 
			{
				std::cout << "Branch and Exchange" << '\n';
			}
	
		break;

		case 0xA:
			std::cout << "Branch With No Link " << '\n'; 
			break;

		case 0xB:
			std::cout << "Branch With Link " << '\n';
			break;

		case 0x0:
			if (family_lowend == 0x9) 
			{
				uint8_t mult_family = decodeBit27_23(instruction); 
				if (mult_family == 0x1) 
				{
					std::cout << "Multiply Long and Mutliply-Accumulate Long" << '\n';
				} else {
					std::cout << "Multiply and Multiply Accumulate" << '\n';
				}
			} 
			else 
			{
				std::cout << "Data Processing/PSR Transfer" << '\n';
			}
			break;
		case 0x4:
		case 0x5:
			std::cout << "Single Data Transfer (Immediate Offset)" << '\n';
			break;
		case 0x6:
		case 0x7:
			if ((family_lowend & 0x1) == 1) 
			{
				std::cout << "Undefined" << '\n';
			} 
			else 
			{
				std::cout << "Single Data Transfer (Register Offset)" << '\n';
			}
			break;
		case 0x8:
		case 0x9:
			std::cout << "Block Data Transfer " << '\n';
			break;

		case 0xC: 
		case 0xD:
			std::cout << "Coprocessor Data Transfer" << '\n';

		case 0xE:
			if ((family_lowend & 0x1) == 0) 
			{
				std::cout << "Coprocessor Data Operation " << '\n';
			} 
			else 
			{
				std::cout << "Coprocessor Register Transfer" << '\n';
			}
		case 0xF:
			std::cout << "Software Interrupt" << '\n';

		default:
			std::cout << "Not Impelemented" << '\n';
		break;
	}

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
