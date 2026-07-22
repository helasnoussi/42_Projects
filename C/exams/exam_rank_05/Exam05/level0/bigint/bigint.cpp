#pragma once

bigint::bigint();
{
    this->str = "0";
}

bigint::bigint(unsigned int num)
{
    std::stringstream ss;
    ss << num;
    this->str = ss.str();
    // this->str = std::to_string(num);
}

bigint::bigint(const bigint& source)
{
    (*this) = source;
}

bigint& bigint::operator=(const bigint& source)
{
    if(this == &source)
        return(*this);
    this->str = source.str;
    return(*this);
}

std::string bigint::getStr() const
{
    return(this->str);
}

std::string reverse(const std::string& str)
{
    std::string revStr;
    for(size)
}

