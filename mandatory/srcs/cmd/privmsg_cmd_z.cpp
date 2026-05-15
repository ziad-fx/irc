#include "cmds.hpp"
#include "utils.hpp"


static bool privmsg_validation(std::string sendto, std::string msg, client* cl)
{
    if (!cl->isregestred())
    {
        std::string msg = "451 " +cl->getnickname() + " :You have not registered\r\n";
        AddToEventManager(cl->getfd(), msg, events);
        return false;
    }
    if(sendto.empty())
    {
        std::string error = "411 " + cl->getnickname() + " :No recipient given\r\n";
        AddToEventManager(cl->getfd(), error, events);
        return false;
    }
    if (msg.empty())
    {
        std::string error = "412 " + cl->getnickname() + " :No text it send\r\n";
        AddToEventManager(cl->getfd(), error, events);
        return false;
    }
    return true;
}


static void send_to_user(std::string message, std::vector<client*> &clients, client* cl, std::string sendto)
{
        client* foundclient = found_cl_with_thesame_nickname(sendto, clients);
        if (!foundclient)
        {
            std::string msg = "401 " + cl->getnickname() + " "+ sendto + " :NO sush nickname\r\n";
            AddToEventManager(cl->getfd(), msg, events);
            return;
        }
        if (!foundclient->isregestred())
        {
            std::string msg = "451 " +cl->getnickname() + " :You have not registered\r\n";
            AddToEventManager(cl->getfd(), msg, events);
            return ;
        }
        AddToEventManager(foundclient->getfd(), message, events);
}


static void send_to_channel(std::string message, std::vector<channel*>&channels, client *cl, std::string sendto)
{
    channel* foundchannel = NULL;
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (sendto == channels[i]->getname())
        {
            foundchannel = channels[i];
            break;
        }
    }

    if (!foundchannel)
    {
        std::string nsg = "403 " + cl->getnickname() + " " + sendto + " :No such channel\r\n";
        AddToEventManager(cl->getfd(), nsg, events);
        return ;
    }

    if (!foundchannel->hasclient(cl))
    {
        std::string msg = "404 " +cl->getnickname() + " "+ sendto + " :Canoot send to channel\r\n";
        AddToEventManager(cl->getfd(), msg, events);
        return ;
    }
    for (size_t i = 0; i < foundchannel->members.size(); i++)
    {
        if (cl != foundchannel->members[i])
            AddToEventManager(foundchannel->members[i]->getfd(), message, events);
    }
}


void privmsg(std::string msg, std::vector<channel*>&channels, std::string sendto, std::vector<client*>& clients, client* cl)
{
    if (!privmsg_validation(sendto, msg, cl))
        return ;

    std::string message = ":" + cl->getnickname() + "!"+ cl->getusername() + "@host PRIVMSG " + sendto + " :" + msg+ "\r\n";

    if (sendto[0] == '$')
    {
        for (size_t i1 = 0; i1 < clients.size(); i1++)
        {
            AddToEventManager(clients[i1]->getfd(), message, events);
        }
        return ;
    }
    if (sendto[0] == '#' || sendto[0] == '&')
        send_to_channel(message, channels, cl, sendto);
    else
        send_to_user(message, clients, cl, sendto);

}
