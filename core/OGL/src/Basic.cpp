#include <Basic.hpp>
#include <fstream>
float to_rad(float degrees) {
	return degrees * BASIC_PI / 180.0f;
}
std::string read_file(const std::string& filename) {
	// std::cout << " reading file: " << filename << " into string\n";
    std::ifstream file(filename, std::ios::binary);
	if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: \"" + filename + "\"");
    }
    if (file.fail()) {
        throw std::runtime_error("Logical Error opening file: \"" + filename + "\"");
    }
    if (file.bad()) {
        throw std::runtime_error("Read/Write error on file: \"" + filename + "\"");
    }
    if (file.eof()) {
        throw std::runtime_error("End of file reached early: \"" + filename + "\"");
    }
    // std::cout << " file opened successfully\n";
    file.seekg(0, std::ios::end);
    std::streamsize size = file.tellg();
    std::string buffer(size, '\0');
    file.seekg(0);
    file.read(&buffer[0], size);
    file.close();
    // std::cout << buffer << std::endl;
    return buffer;
}
