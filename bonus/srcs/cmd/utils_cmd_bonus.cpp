#include "cmds.hpp"



std::string trim(std::string &input)
{
    size_t i1  = input.find_first_not_of(" \t\r\n");
    if (i1 == std::string::npos)
        return "";
    size_t i2 = input.find_last_not_of(" \t\r\n");
    return input.substr(i1, i2 - i1 + 1);
}


void send_msg(int fd, std::string message)
{
    if (fd == -1)
        return ;
    ssize_t i = send(fd, message.c_str(), message.size(), MSG_NOSIGNAL);
    if (i < 0)
    {
        std::cout<<"error : failed to send message\n";
    }
}

void AddToEventManager(int fd, std::string message, std::vector<event_manager*>& events)
{
    if (fd == -1)
        return ;
     event_manager* node = new event_manager();
     node->fd = fd;
     node->data = message;
     events.push_back(node);
}