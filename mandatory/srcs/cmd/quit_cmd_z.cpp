#include "cmds.hpp"
#include <vector>

static void remove_client_from_server(std::vector<client*> &clients, client* cl)
{
    for (size_t j = 0; j < clients.size(); j++)
    {
        if (cl->getfd() == clients[j]->getfd())
        {
            clients.erase(clients.begin() + j);
            break;
        }
    }  
}
static void remove_client_from_channel(channel* channel, client * cl)
{
    for (size_t i = 0; i < channel->members.size(); i++)
    {
        if (channel->members[i] == cl)
        {
            channel->members.erase(channel->members.begin() + i);
            break;
        }
    }
}
void delete_channel_if_its_empty(channel* chann, std::vector<channel*> &channels, size_t &i)
{
    if (chann->members.empty())
    {
        delete chann;
        channels.erase(channels.begin() + i);
        i--;
    }
}
void quit(std::vector<channel*> &channels, client *cl, std::vector<client*> &clients, std::string reason)
{
    std::string quitreason = "";
    if (reason.empty())
        quitreason = "Quit: ";
    else
        quitreason = "Quit: " + reason;

    std::string msg= ":" + cl->getnickname() + "!" +cl->getusername() + "@hostname QUIT :" + quitreason +"\r\n";
    for (size_t i = 0; i < clients.size(); i++)
        clients[i]->setalreadygetmsg(false);
    std::vector<client*> already_get_msg;
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i]->hasclient(cl))
        {
            for (size_t i1 = 0; i1 < channels[i]->members.size(); i1++)
            {
                if (channels[i]->members[i1] == cl)
                    continue;
                bool already_send = false;
                for (size_t i2 = 0; i2 < already_get_msg.size(); i2++)
                {
                    if (already_get_msg[i2] == channels[i]->members[i1])
                    {
                        already_send = true;
                        break;
                    }
                }
                if (!already_send)
                {
                    AddToEventManager(channels[i]->members[i1]->getfd(), msg, events);
                    already_get_msg.push_back(channels[i]->members[i1]);
                }
            }
        }
    }
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i]->hasclient(cl))
        {
            remove_client_from_channel(channels[i], cl);
            delete_channel_if_its_empty(channels[i], channels, i);
        }
    }
    
    remove_client_from_server(clients , cl);
    AddToEventManager(cl->getfd(), "closing connection\r\n", events);
    close(cl->getfd());
    delete cl;
    cl = NULL;
    return ;
}