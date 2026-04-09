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

bool    checkCommands(std::string input, int fd)
{
    &std::map<int, Client>::iterator it = _clientTab.find(fd);
    if (input.substr(0, 5) == "JOIN ")
    {
        std::string channel_name = input.substr(6, input.size());
        if (channel_list.find(channel_name) != channel_list.end())
        {
            if (channel_list[channel_name].inv_only == true)
            {
                if (channel_list[channel_name].invite_list.find(it.second._userName) != channel_list[channel_name].invite_list.end())
                    channel_list[channel_name].members.insert()
                else
                {
                    // Send error msg to client "This channel is on Invite_only mode, and you're not invited"
                }
            }
            else
                channel_list[channel_name].members.insert()
        }
        else
        {
            channel_list[channel_name] = newChannel(channel_name);
            channel_list[channel_name].members.insert()
            channel_list[channel_name].operators.insert()
        }
    }
    else if (input.substr(0, 8) == "PRIVMSG ")
    {
        // search if the next word is a channel or a client
            // if not send an error
            // if yes send the message to the corresponding address
    }
    else if (input.substr(0, 5) = "NICK ")
    {

    }
    else
        return (true);
    return (false);
}

std::string readInput(int fd)
{
    std::string input;
    char buffer[1024];

    int n = recv(fd, buffer, sizeof(buffer), 0);
    if (n > 0) {
        input.append(buffer, n);
        if (checkCommands(input, fd))
        {
            &std::map<int, Client>::iterator it = _clientTab.find(fd);
            std::cout << it->second._userName << " send: " << input << std::endl;
            // Replace with send() later
        }
    }
    return(input);
}
