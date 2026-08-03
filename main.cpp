#include "iostream"
#include <cstdint>
#include <fstream>
#include <ios>
#include <string_view>

std::vector<uint8_t> memory{100};

void loadROM(std::string_view path) {
	std::ifstream file{path.data(), std::ios::ate | std::ios::binary}; 
	std::streamsize size = file.tellg(); 
	memory.resize(size); 
	file.seekg(std::ios::beg); 
	if(file.read(reinterpret_cast<char*>(memory.data()), size)) {
		for(int i = 0; i < memory.size(); i++) {
			std::cout << std::hex << static_cast<int>(memory[i]);
		}
	} 
}


int main() 
{
	loadROM("./test_roms/tonc_gba_demos/first.gba"); 
}
