#include "ScalarConverter.hpp"
#include <cerrno>
#include <cstdlib>
#include <cctype>

ScalarConverter::ScalarConverter() {}
ScalarConverter::~ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter& other) { (void)other; }
ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other)
{
    (void)other;
    return *this;
}

bool ScalarConverter::isSpecialFloat(const std::string& input)
{
    return (input == "nanf" || input == "nan" || 
            input == "inff" || input == "inf" || input == "+inff" || input == "+inf" ||
            input == "-inff" || input == "-inf");
}

bool ScalarConverter::isSpecialDouble(const std::string& input)
{
    return (input == "nan" || input == "inf" || input == "+inf" || input == "-inf");
}

bool ScalarConverter::isDisplayableChar(char c)
{
    return std::isprint(c);
}

bool ScalarConverter::isValidInt(const std::string& input)
{
    if (input.empty())
        return false;

    size_t start = 0;
    if (input[0] == '-' || input[0] == '+')
        start = 1;

    if (start >= input.length())
        return false;

    for (size_t i = start; i < input.length(); ++i)
    {
        if (!std::isdigit(input[i]))
            return false;
    }

    return true;
}

bool ScalarConverter::isValidFloat(const std::string& input)
{
    if (input.empty() || isSpecialFloat(input))
        return false;

    size_t start = 0;
    if (input[0] == '-' || input[0] == '+')
        start = 1;

    bool hasDecimal = false;
    bool hasDigit = false;
    bool hasFSuffix = false;

    for (size_t i = start; i < input.length(); ++i)
    {
        if (input[i] == '.')
        {
            if (hasDecimal || hasFSuffix)
                return false;
            hasDecimal = true;
        }
        else if (input[i] == 'f' || input[i] == 'F')
        {
            if (i != input.length() - 1 || !hasDigit || !hasDecimal)
                return false;
            hasFSuffix = true;
        }
        else if (std::isdigit(input[i]))
        {
            hasDigit = true;
        }
        else
        {
            return false;
        }
    }

    return hasDecimal && hasDigit && hasFSuffix;
}

bool ScalarConverter::isValidDouble(const std::string& input)
{
    if (input.empty() || isSpecialDouble(input))
        return false;

    size_t start = 0;
    if (input[0] == '-' || input[0] == '+')
        start = 1;

    bool hasDecimal = false;
    bool hasDigit = false;

    for (size_t i = start; i < input.length(); ++i)
    {
        if (input[i] == '.')
        {
            if (hasDecimal)
                return false;
            hasDecimal = true;
        }
        else if (input[i] == 'f' || input[i] == 'F')
        {
            return false;
        }
        else if (std::isdigit(input[i]))
        {
            hasDigit = true;
        }
        else
        {
            return false;
        }
    }

    return hasDecimal && hasDigit;
}

void ScalarConverter::convertToChar(const std::string& input)
{
    if (isSpecialFloat(input) || isSpecialDouble(input))
    {
        std::cout << "char: impossible";
        return;
    }

    if (input.length() == 1 && !std::isdigit(input[0]))
    {
        char c = input[0];
        if (isDisplayableChar(c))
            std::cout << "char: '" << c << "'";
        else
            std::cout << "char: Non displayable";
        return;
    }

    // Try single char already handled above; now try numeric parsing (int, float with f-suffix)
    std::string core = input; // Remove 'f' suffix if present for float literals
    if (!core.empty() && (core[core.length() - 1] == 'f' || core[core.length() - 1] == 'F'))
        core = core.substr(0, core.length() - 1);

    if (core.empty())
    {
        std::cout << "char: impossible";
        return;
    }

    char* endptr = NULL;
    errno = 0;
    double val = strtod(core.c_str(), &endptr); // 
    if (endptr == core.c_str() || *endptr != '\0' || errno == ERANGE) // No valid conversion or out of range
    {
        std::cout << "char: impossible";
        return;
    }

    if (val < 0 || val > 127)
    {
        std::cout << "char: impossible";
        return;
    }

    char c = static_cast<char>(static_cast<int>(val));
    if (isDisplayableChar(c))
        std::cout << "char: '" << c << "'";
    else
        std::cout << "char: Non displayable";
}

void ScalarConverter::convertToInt(const std::string& input)
{
    if (isSpecialFloat(input) || isSpecialDouble(input))
    {
        std::cout << "int: impossible";
        return;
    }
    // Accept integer strings or numeric strings (including floats with 'f')
    if (input.length() == 1 && !std::isdigit(input[0]))
    {
        int intValue = static_cast<int>(input[0]);
        std::cout << "int: " << intValue;
        return;
    }

    std::string core = input;
    if (!core.empty() && (core[core.length() - 1] == 'f' || core[core.length() - 1] == 'F'))
        core = core.substr(0, core.length() - 1);

    if (core.empty())
    {
        std::cout << "int: impossible";
        return;
    }

    char* endptr = NULL;
    errno = 0;
    double val = strtod(core.c_str(), &endptr);
    if (endptr == core.c_str() || *endptr != '\0' || errno == ERANGE)
    {
        std::cout << "int: impossible";
        return;
    }

    if (val < static_cast<double>(std::numeric_limits<int>::min()) || val > static_cast<double>(std::numeric_limits<int>::max()))
    {
        std::cout << "int: impossible";
        return;
    }

    int intValue = static_cast<int>(val);
    std::cout << "int: " << intValue;
}

void ScalarConverter::convertToFloat(const std::string& input)
{
    if (isSpecialFloat(input))
    {
        if (input == "nanf" || input == "nan")
            std::cout << "float: nanf";
        else if (input == "inff" || input == "inf" || input == "+inff" || input == "+inf")
            std::cout << "float: inff";
        else if (input == "-inff" || input == "-inf")
            std::cout << "float: -inff";
        return;
    }
    if (input.length() == 1 && !std::isdigit(input[0]))
    {
        float floatValue = static_cast<float>(input[0]);
        std::cout << "float: " << std::fixed << std::setprecision(1) << floatValue << "f";
        return;
    }

    std::string core = input;
    if (!core.empty() && (core[core.length() - 1] == 'f' || core[core.length() - 1] == 'F'))
        core = core.substr(0, core.length() - 1);

    if (core.empty())
    {
        std::cout << "float: impossible";
        return;
    }

    char* endptr = NULL;
    errno = 0;
    float floatValue = strtof(core.c_str(), &endptr);
    if (endptr == core.c_str() || *endptr != '\0' || errno == ERANGE)
    {
        std::cout << "float: impossible";
        return;
    }
    std::cout << "float: " << std::fixed << std::setprecision(1) << floatValue << "f";
}

void ScalarConverter::convertToDouble(const std::string& input)
{
    if (isSpecialDouble(input))
    {
        if (input == "nan")
            std::cout << "double: nan";
        else if (input == "inf" || input == "+inf")
            std::cout << "double: inf";
        else if (input == "-inf")
            std::cout << "double: -inf";
        return;
    }

    if (input.length() == 1 && !std::isdigit(input[0]))
    {
        double doubleValue = static_cast<double>(input[0]);
        std::cout << "double: " << std::fixed << std::setprecision(1) << doubleValue;
        return;
    }

    std::string core = input;
    if (!core.empty() && (core[core.length() - 1] == 'f' || core[core.length() - 1] == 'F'))
        core = core.substr(0, core.length() - 1);

    if (core.empty())
    {
        std::cout << "double: impossible";
        return;
    }

    char* endptr2 = NULL;
    errno = 0;
    double doubleValue = strtod(core.c_str(), &endptr2);
    if (endptr2 == core.c_str() || *endptr2 != '\0' || errno == ERANGE)
    {
        std::cout << "double: impossible";
        return;
    }
    std::cout << "double: " << std::fixed << std::setprecision(1) << doubleValue;
}

void ScalarConverter::convert(const std::string& input)
{
    convertToChar(input);
    std::cout << std::endl;
    convertToInt(input);
    std::cout << std::endl;
    convertToFloat(input);
    std::cout << std::endl;
    convertToDouble(input);
    std::cout << std::endl;
}


