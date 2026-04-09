#include "../inc/Server.hpp"

void    newChannel(std::string name, int fd)
{
    channel ch;

    ch.name = name;
    ch.topic = "";
    ch.key = "";
    ch.inv_only = false;
    ch.topic_command = false;
    ch.has_key = false;
    ch.has_limit = false;
    ch.user_limit = 0;
    ch.members.insert(fd);
    ch.operators.insert(fd);

    channel_list[name] = ch;
}

// Create channel Or get if it already exist
        // Add the creator as operator and member
    // If the channel exist check mode to see if you can join (user_limit / invite only / key recquiered)
        // Add client to the member list
        // Send a message that someone join the channel
        // Send all of the channel info to the client

// Operator only channel commands
    // Kick
    // Invite
    // Topic
    // Mode (channel settings)

