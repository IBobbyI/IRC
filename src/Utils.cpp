#include "../inc/Server.hpp"

void error_msg(std::string str)
{
    std::cout << "Error:\n >"<< str << std::endl;
    exit(1);
}

void write_msg(std::string str)
{
    std::cout << str << std::endl;
}

std::string IntToString(int n)
{
    std::string res = "";
    int         temp;
    int         value = n;

    while (value > 0)
    {
        temp = value % 10;
        res.insert(s.begin(), ('0' + temp));
        value = value / 10;
    }
    return (res);
}

bool    isNumbers(std::string s)
{
    size_t  i = 0;
    std::string numbers = "0123456789";
    
    while (i < s.size())
    {
        if (numbers.find(s[i]) == std::string::npos)
            return (false);
        i++;
    }
    return (true);
}

int StringToInt(std::string s)
{
    int i = s.size() - 1;    
    int res = 0;
    int mult = 1;

    if (!isNumbers(s))
        return (-1);
    while (i >= 0)
    {
        res = res + (mult * (s[i] - '0'));
        mult = mult * 10;
        i--;
    }
    return (res);
}

// Make this readUsername only
std::string readInput(int fd)
{
    std::string input;
    char buffer[1024];

    int n = recv(fd, buffer, sizeof(buffer), 0);
    if (n > 0)
    {
        input.append(buffer, n);
        std::cout << "New user is " << input << std::endl;
    }
    return(input);
}
