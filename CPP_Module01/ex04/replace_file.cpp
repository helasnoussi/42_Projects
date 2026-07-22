#include "replace_file.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

bool replace_file(const std::string& filename, const std::string& s1, const std::string& s2)
{
	std::ifstream input_file(filename.c_str());
	if (!input_file.is_open())
	{
		std::cerr << "Error: could not open input file." << std::endl;
		return false;
	}

	std::string output_name = filename + ".replace";
	std::ofstream output_file(output_name.c_str());
	if (!output_file.is_open())
	{
		std::cerr << "Error: could not create output file." << std::endl;
		return false;
	}

	if (s1.empty())
	{
		output_file << input_file.rdbuf();
		return true;
	}

	std::ostringstream buffer;
	buffer << input_file.rdbuf();
	std::string content = buffer.str();

	std::string::size_type pos = 0;
	while ((pos = content.find(s1, pos)) != std::string::npos)
	{
		content.erase(pos, s1.length());
		content.insert(pos, s2);
		pos += s2.length();
	}

	output_file << content;

	return true;
}



