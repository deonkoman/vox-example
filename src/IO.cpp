#include "IO.h"
#include <fstream>
#include <sstream>

std::string LoadStringFromFile(const std::string& path)
{
	std::ifstream in_file;
	in_file.open(DATA_ROOT_DIR + path);

	std::ostringstream out_string;

	out_string << in_file.rdbuf();

	return out_string.str();
}
