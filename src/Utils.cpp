#include "Utils.hpp"

void error_msg(std::string str)
{
    std::cout << "Error:\n >"<< str << std::endl;
    exit(1);
}

void write_msg(std::string str)
{
    std::cout << str << std::endl;
}



// std::string readInput(int fd)
// {
//     std::string input;
//     char buffer[BUFFER_SIZE];

//     while(input.find("\n") == std::string::npos)
//     {
//         int n = recv(fd, buffer, sizeof(buffer), 0);
//         if (n == 0)
//             break;
//         if (n > 0)
//         {
//             input.append(buffer, n);
//             // std::cout << "message is: " << input << std::endl;
//         }
//         if (n < 0 )
//         {
//             if (errno != EAGAIN && errno != EWOULDBLOCK)
//             {
//                 write_msg("Error detected while reading for input!");
//                 input = "(null)";
//             }
//             break;
//         }
//     }
//     if(!input.empty())
//         std::cout << "FINAL MESSAGE is: " << input << std::endl;
//         // std::cout << "FINAL MESSAGE is: " << input << std::endl;
//     return(input);
// }



