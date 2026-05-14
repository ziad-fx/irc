#include "cmds.hpp"

static bool validation_nick(client *cl, std::string name)
{
    std::string valid_char = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789[]{}|\\";

    if (!cl->hasreceivedpass())
    {
        AddToEventManager(cl->getfd(), "451 * :You have not registered\r\n", events);
        return false;
    }

    if (name.empty())
    {
        AddToEventManager(cl->getfd(), "431 * :No nickname given\r\n", events);
        return false;
    }
    if (name[0]== '#' || name[0] == ':' || isdigit(name[0]) ||name[0]== '&' ||
        name[0]== '[' || name[0]== ']' || name[0]== '{' || name[0]== '}'|| 
        name[0]== '\\' || name[0]== '|')
    {
        std::string msg = "432 * " + name +" Erroneus nickname\r\n";
        AddToEventManager(cl->getfd(), msg, events);
        return false;
    }
    for (size_t i = 0; i < name.size(); i++)
    {
        if (valid_char.find(name[i]) == std::string::npos)
        {
            if (cl->getnickname().empty())
            {
                std::string msg = "432 * " + name +" Erroneus nickname\r\n";
                AddToEventManager(cl->getfd(), msg, events);
                return false;
            }
            else
            {
                std::string msg = "432 " + cl->getnickname() + ":Erroneus nidckname\r\n";
                AddToEventManager(cl->getfd(), msg, events);
                return false;
            }
        }
    }
    return true;
}
static bool nickname_already_used(client* cl, std::string name, std::vector<client*> &clients)
{
    for (size_t i = 0; i < clients.size(); i++)
    {
        if (clients[i]->getnickname() == name)
        {
            std::string msg = "433 " + name + " :Nickname is already in use\r\n";
            AddToEventManager(cl->getfd(), msg, events);
            return false;
        }
    }
    return true;
}

void nick(std::string name, client *cl, std::vector<client*>& clients)
{
    if(!validation_nick(cl, name))
        return ; 
    
    if(!nickname_already_used(cl, name, clients))
        return ;

    if (cl->getnickname().empty())
    {
        cl->setnickname(name);
        cl->setreceivednick(true);
        if (cl->hasreceiveduser() && cl->hasreceivedpass())
        {
            cl->setregestred(true);
            std::string msg = ":localhost 001 " + cl->getnickname() + " :welcome to the IRC network" +cl->getnickname() + "!"+ cl->getnickname() + "@host\r\n";
            AddToEventManager(cl->getfd(), msg, events);
            return ;
        }
    }
    else 
    {
        std::string oldnick = cl->getnickname();
        cl->setnickname(name);

        std::string messg = ":" + oldnick + " NICK " + name + "\r\n";
        for (size_t i = 0; i < clients.size(); i++)
            AddToEventManager(clients[i]->getfd(), messg, events);
        return;
    }
}
