#include "iostream"
#include <bitset>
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
			       memory[programCounter+2] <<  16 |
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
		default:
			std::cout << "Not Executed" << '\n';
			break;

	}
} 


void decode() 
{
	uint32_t instruction = fetchInstruction(); 	

	decodeCondition(instruction); 

	// switch (opcode) 
	// {
	// 	case 0000:
	// 		std::cout << "AND" << '\n';
	// 		break;
	//
	// 	case 0001:
	// 		std::cout << "EOR" << '\n';
	// 		break;
	//
	// 	case 0100:
	// 		std::cout << "ADD" << '\n';
	// 		break;
	//
	// 	case 0010:
	// 		std::cout << "SUB" << '\n';
	// 		break;
	// 	default:
	// 		std::cout << "Undefined Instruciton" << '\n';
	// 		break;
	// }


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
