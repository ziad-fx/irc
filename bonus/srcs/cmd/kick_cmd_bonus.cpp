#include "cmds.hpp"


client* found_cl_with_thesame_nickname(std::string nick, std::vector<client*> &clients)
{
    for (size_t i = 0; i < clients.size(); i++)
    {
        if (nick == clients[i]->getnickname() && clients[i]->isregestred())
            return clients[i]; 
    }
    return NULL;
    
}
static bool kick_validation(std::vector<channel*>&channels, client* kicker, std::string channnelname,  std::string user, std::vector<client*>& clients, channel* &targetchann, client* &removedclient)
{
    if (!kicker->isregestred())
    {
        std::string msg = "451 " +kicker->getnickname() + " :You have not registered\r\n";
        AddToEventManager(kicker->getfd(), msg, events);
        return false;
    }

    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channnelname == channels[i]->getname())
            targetchann = channels[i];
    }
    if (!targetchann)
    {
        std::string error = "403 " + kicker->getnickname() + " " +channnelname + " :No such channel\r\n";
        AddToEventManager(kicker->getfd(), error, events);
        return false;
    }

    removedclient = found_cl_with_thesame_nickname(user, clients);
    if (!removedclient)
    {
        std::string error = "401 " +kicker->getnickname() + " "+ user +" :No such nick\r\n";
        AddToEventManager(kicker->getfd(), error, events);
        return false;
    }

    if (!targetchann->hasclient(removedclient))
    {
        std::string error = "441 " +kicker->getnickname() + " " + removedclient->getnickname() + " " + channnelname + " :They aren't on that channel\r\n";
        AddToEventManager(kicker->getfd(), error, events);
        return false;
    }
    if (!targetchann->hasclient(kicker))
    {
        std::string error = "442 " + kicker->getnickname() +" "+ channnelname+" :You're not on that channel\r\n";
        AddToEventManager(kicker->getfd(), error, events);
        return false;
    }
    if (!targetchann->is_operator(kicker->getfd()))
    {
        std::string error = "482 " + kicker->getnickname() + " "+ channnelname+ " :You're not channel operator\r\n";
        AddToEventManager(kicker->getfd(), error, events);
        return false;
    }
    return true;
}

void kick(std::vector<channel*>&channels, std::string reason, client* kicker, std::string channnelname, std::string user, std::vector<client*>& clients)
{
    channel* targetchann = NULL;
    client* removedclient;


    if (!kick_validation(channels, kicker, channnelname, user, clients, targetchann, removedclient))
        return ;
    if (reason.empty())
        reason = "No reason specified";
    std::string msg = ":"+ kicker->getnickname() + "!" + kicker->getusername() + "@"+ kicker->gethostname() +" KICK " + channnelname + " " +removedclient->getnickname() + " :"+ reason+"\r\n";
    for (size_t i = 0; i < targetchann->members.size(); i++)
    {
        AddToEventManager(targetchann->members[i]->getfd(), msg, events);
    }

    targetchann->remove_client(removedclient);
    if (targetchann->members.empty())
    {
        for (size_t i = 0; i < channels.size(); i++)
        {
            if (channels[i] == targetchann)
            {
                delete channels[i];
                channels.erase(channels.begin() + i);
                break;
            }
        }
    }
} 
