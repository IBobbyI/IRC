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

void    SendToClient(int fd, std::string &message)
{
    send(fd, message.c_str(), message.size(), 0);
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
                if (channel_list[channel_name].invite_list.find(fd) != channel_list[channel_name].invite_list.end())
                    channel_list[channel_name].members.insert(fd)
                else
                {
                    std::string message = channel_name + " :Cannot join channel.\r\n";
                    SendToClient(fd, message);
                    // Send error msg to client "This channel is on Invite_only mode, and you're not invited"
                }
            }
            else
                channel_list[channel_name].members.insert()
        }
        else
        {
            newChannel(channel_name, fd);
        }
    }
    else if (input.substr(0, 8) == "PRIVMSG ")
    {
        // search if the next word is a channel or a client
            // If not send an error
            // If yes send the message to all of the members fd (or clientfd)
                // If there is more than on with the same nickname:
                    // print the list of the username of the client with the same nick
                    // ask the sender to choose between [1, n] to pick the correct usename he wants to send the msg
    }
    else if (input.substr(0, 5) = "NICK ")
    {
        // Change Nickname of the corresponding fd
    }
    else if (input.substr(0, 5) = "KICK ")  // OPERATOR COMMANDS -> "[COMMAND] channel_name [command_arguiment]"
    {
        // Check if the channel exists
        // Check if fd is Operator
            // Check if the specified user is in the channel
                // Use erase(user->fd) on the channel
    }
    else if (input.substr(0, 7) = "INVITE ")
    {
        // Check if fd is Operator
        // Check if invite list mode
            // If yes: add the corresponding use to the invite list
        // send a msg to the user that he has been invited to a channel
    }
    else if (input.substr(0, 6) = "TOPIC ")
    {
        // Check if fd is Operator
        // Check if command argument
            // If yes:
                // Check Topic mode
                    // If no restriction: change the Topic string
            // If no: send the topic to the client
    }
    else if (input.substr(0, 5) = "MODE ")
    {
        // Check if fd is Operator
        // Check if command argument if [i, t, k, o, l]
            // Change the corresponding boolean
            // If changing to true ->
                // If k: check if key is "" if yes, ask to create a key
                // If l: check if user_limit is 0 if yes, ask a int to create a user_limit (can't be lower than the n of members)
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
