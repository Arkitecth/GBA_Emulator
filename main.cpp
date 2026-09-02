#include "iostream"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <string_view>
#include <sys/types.h>
std::vector<uint8_t> memory{};
enum CPU_MODE 
{
	ARM_MODE,
	THUMB_MODE, 
};
CPU_MODE cpuMode{ARM_MODE};

uint32_t startingAddress = 0x080002f0;

uint32_t rn[17]{};

void loadROM(std::string_view path) 
{
	std::ifstream file{path.data(), std::ios::ate | std::ios::binary}; 
	std::streamsize size = file.tellg(); 
	file.seekg(0, std::ios::beg); 
	memory.resize(size + startingAddress); 
	file.read(reinterpret_cast<char*>(memory.data()), size); 
	rn[15] = startingAddress;
}


uint32_t fetchArmInstruction() 
{
	uint32_t instruction = memory[rn[15]] | 
			       memory[rn[15] + 1] << 8 | 
			       memory[rn[15]+ 2] <<  16 |
			       memory[rn[15]+ 3] << 24;

	//std::cout << std::hex << "MEMORY LOCATION: " << rn[15] << '\n';
	
	std::cout << std::hex << instruction << '\n';
	rn[15] += 4; 
	return instruction;
}


uint16_t fetchThumbInstruction() 
{
	uint16_t instruction = memory[rn[15]] | 
			       memory[rn[15] + 1] << 8 | 
			       memory[rn[15] + 2] <<  16;

	rn[15] += 4; 

	return instruction;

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

    uint32_t instruction_format = 0x00000000;
    uint32_t mask = 0x0C000000;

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

	uint32_t instruction_format = 0x0F000000;
	uint32_t mask = 0x0F000000; 

    return (instruction & mask) == instruction_format; 
}

bool isCoprocessorInstruction(uint32_t instruction) 
{

    uint32_t instruction_format = 0x0C000000;
    uint32_t mask = 0x0C000000;
    if (isSoftwareInterrupt(instruction)) 
    {
		return false;
    }
    return (instruction & mask) == instruction_format;
}


bool thumbMoveShiftedRegister(uint16_t instruction) 
{
    uint16_t instruction_format = 0x0;

    uint16_t mask = 0xE000;

    return (instruction & mask) == instruction_format;
}


bool thumbAddSubtract(uint16_t instruction) 
{
    uint16_t instruction_format = 0x1800;

    uint16_t mask = 0xF800;

    return (instruction & mask) == instruction_format;
}

bool thumbCompareImmediate(uint16_t instruction)
{
	uint16_t instruction_format = 0x2000; 
	uint16_t mask = 0xF000;

	return (instruction & mask) == instruction_format;
}

bool thumbALUOperations(uint16_t instruction)
{
	uint16_t instruction_format = 0x4000; 
	uint16_t mask = 0xFC00;
	return (instruction & mask) == instruction_format;
}

bool thumbBranchExchange(uint16_t instruction)
{
	uint16_t instruction_format = 0x4400; 
	uint16_t mask = 0xFC00;
	return (instruction & mask) == instruction_format;
}

bool thumbPCRelativeLoad(uint16_t instruction)
{
	uint16_t instruction_format = 0x4800; 
	uint16_t mask = 0xF800;
	return (instruction & mask) == instruction_format;
}

bool thumbLoadWithRegisterOffsetOrByte(uint16_t instruction)
{
	uint16_t instruction_format = 0x5000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}
bool thumbLoadWithImmediateOffset(uint16_t instruction)
{
	uint16_t instruction_format = 0x6000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}

bool thumbLoadHalfWord(uint16_t instruction)
{
	uint16_t instruction_format = 0x8000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}

bool thumbLoadSPRelative(uint16_t instruction)
{
	uint16_t instruction_format = 0x9000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}

bool thumbLoadAddress(uint16_t instruction) 
{
	uint16_t instruction_format = 0xA000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}

bool thumbAddOffsetToStackPointer(uint16_t instruction)
{
	uint16_t instruction_format = 0xB000; 
	uint16_t mask = 0xFF00;
	return (instruction & mask) == instruction_format;
}

bool thumbPushPopRegister(uint16_t instruction) 
{
	uint16_t instruction_format = 0xB400; 
	uint16_t mask = 0xF600;
	return (instruction & mask) == instruction_format;
}


bool thumbMultipleLoadStore(uint16_t instruction)
{
	uint16_t instruction_format = 0xC000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;

}

bool thumbConditionalBranch(uint16_t instruction)
{

	uint16_t instruction_format = 0xD000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}

bool thumbSoftwareInterrupt(uint16_t instruction)
{
	uint16_t instruction_format = 0xDF00; 
	uint16_t mask = 0xFF00;
	return (instruction & mask) == instruction_format;

}

bool thumbUnconditionalBranch(uint16_t instruction)
{
	uint16_t instruction_format = 0xE000; 
	uint16_t mask = 0xF800;
	return (instruction & mask) == instruction_format;

}

bool thumbLongBranchWithLink(uint16_t instruction)
{
	uint16_t instruction_format = 0xF000; 
	uint16_t mask = 0xF000;
	return (instruction & mask) == instruction_format;
}


void decodeTHUMB()
{
	uint16_t instruction = fetchThumbInstruction(); 	
	if (thumbAddSubtract(instruction)) 
	{
	
	}
	else if (thumbMoveShiftedRegister(instruction)) 
	{

	}

	else if (thumbALUOperations(instruction)) 
	{

	}

	else if (thumbBranchExchange(instruction)) 
	{
	
	}

	else if (thumbPCRelativeLoad(instruction)) 
	{
	
	}

	else if (thumbLoadWithRegisterOffsetOrByte(instruction)) 
	{
	
	}

	else if (thumbLoadWithImmediateOffset(instruction)) 
	{
	
	}

	else if (thumbLoadHalfWord(instruction)) 
	{
	
	}

	else if (thumbLoadSPRelative(instruction)) 
	{
	
	}

	else if (thumbLoadAddress(instruction)) 
	{
	
	}

	else if (thumbAddOffsetToStackPointer(instruction)) 
	{
	
	}

	else if (thumbPushPopRegister(instruction)) 
	{
	
	}

	else if (thumbMultipleLoadStore(instruction)) 
	{
	
	}

	else if (thumbConditionalBranch(instruction)) 
	{
	
	}
	else if (thumbSoftwareInterrupt(instruction)) 
	{
	
	}

	else if (thumbUnconditionalBranch(instruction)) 
	{
	
	}

	else if (thumbLongBranchWithLink(instruction)) 
	{
	
	}
}

bool evaluate(uint32_t conditionCode)
{
	uint32_t cpsrFlags= (rn[16] >> 28) & 0x0F; 
	bool N = (cpsrFlags & 0x8) != 0;
	bool Z = (cpsrFlags & 0x4) != 0;
	bool C = (cpsrFlags & 0x2) != 0;
	bool V = (cpsrFlags & 0x1) != 0;
	switch (conditionCode) 
	{
		case 0x0: return Z;                     // EQ: Equal (Z == 1)
		case 0x1: return !Z;                    // NE: Not Equal (Z == 0)
		case 0x2: return C;                     // CS/HS: Carry Set (C == 1)
		case 0x3: return !C;                    // CC/LO: Carry Clear (C == 0)
		case 0x4: return N;                     // MI: Minus/Negative (N == 1)
		case 0x5: return !N;                    // PL: Plus/Positive (N == 0)
		case 0x6: return V;                     // VS: Overflow Set (V == 1)
		case 0x7: return !V;                    // VC: Overflow Clear (V == 0)
		case 0x8: return C && !Z;               // HI: Unsigned Higher (C == 1 and Z == 0)
		case 0x9: return !C || Z;               // LS: Unsigned Lower or Same (C == 0 or Z == 1)
		case 0xA: return N == V;                // GE: Signed Greater or Equal
		case 0xB: return N != V;                // LT: Signed Less Than
		case 0xC: return !Z && (N == V);        // GT: Signed Greater Than
		case 0xD: return Z || (N != V);         // LE: Signed Less Than or Equal
		case 0xE: return true;                  // AL: Always
		case 0xF: return false;                 // NV / Unconditional (ARMv4: Never)
		default:  return false;
    }
}

void armExecuteBranchExchange(uint32_t instruction)
{
	uint32_t conditionCode = (instruction >> 28) & 0x0F; 
	if (evaluate(conditionCode)) 
	{
		uint8_t registerIndex = instruction & 0x0F;
		uint32_t targetAddress = rn[registerIndex];
		uint8_t bitFlag = targetAddress & 0x01; 
		if (bitFlag == 1) 
		{
			cpuMode = THUMB_MODE; 
		} 
		else 
		{
			cpuMode = ARM_MODE; 
		}

		rn[15] = targetAddress & ~1u;
	}
}

void armExecuteBranch(uint32_t instruction) 
{
	uint32_t conditionCode = (instruction >> 28) & 0x0F; 
	uint32_t link = (instruction >> 24) & 0x01;
	uint32_t offset = (instruction & 0x00FFFFFF); 

	if (evaluate(conditionCode)) 
	{
		if (link) 
		{
			rn[14] = rn[15];
		}
		if (offset & 0x00800000) 
		{
			offset |= 0xFF000000;
		}

		offset <<= 2;

		rn[15] = (rn[15] + 4) + offset; 
	}
}


void armExecuteDataProcessing(uint32_t instruction)
{
	uint32_t opcode = (instruction >> 21) & 0x0F; 
	uint32_t operandRegisterIndex = (instruction >> 16) & 0x0F; 
	uint32_t destinationRegisterIndex = (instruction >> 12) & 0x0F; 

	switch (opcode) 
	{
	}
}


void decodeARM() 
{
	uint32_t instruction = fetchArmInstruction(); 	
	if (isBranchAndExchange(instruction)) 
	{

		std::cout << "Branch & Exchange" << '\n';
		//armExecuteBranchExchange(instruction); 
	}

	else if (isBranch(instruction)) 
	{

		std::cout << "Branch" << '\n';
		//armExecuteBranch(instruction); 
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
}

int main() 
{
	loadROM("./test_roms/arm_wrestler/armwrestler.gba"); 
	while (rn[15] < memory.size()) 
	{
		decodeARM();
	}

}
