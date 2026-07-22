
#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

class ScalarConverter
{
    public:
        static void convert(const std::string& input);
    private:
        ScalarConverter();
        ~ScalarConverter();
        ScalarConverter(const ScalarConverter& other);
        ScalarConverter& operator=(const ScalarConverter& other);
        
        static void convertToChar(const std::string& input);
        static void convertToInt(const std::string& input);
        static void convertToFloat(const std::string& input);
        static void convertToDouble(const std::string& input);
        static bool isSpecialFloat(const std::string& input);
        static bool isSpecialDouble(const std::string& input);
        static bool isDisplayableChar(char c);
        static bool isValidInt(const std::string& input);
        static bool isValidFloat(const std::string& input);
        static bool isValidDouble(const std::string& input);
};
