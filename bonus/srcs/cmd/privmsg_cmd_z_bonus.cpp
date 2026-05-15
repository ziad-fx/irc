#include "cmds.hpp"
#include "utils.hpp"
#include "string.h"

static std::string bot_rely(client *sender, std::string msg)
{
    msg  = trim(msg);
    if (msg.find("!help") != std::string::npos)
    {
        std::string listofcmd = "commande available :!hello ,!info, !quote , !flip\r\n";
        return listofcmd;
    }
    else if (msg.find("!hello") != std::string::npos)
        return "Hello ,"+ sender->getnickname()+ "!\r\n";
    else if (msg.find("!flip") != std::string::npos)
    {
        int nb = rand() % 2;
        if (nb == 0)
            return "HEADS!\r\n";
        return "TAILS!\r\n";
    }
    else if (msg.find("!info") != std::string::npos)
    {
        std::string info_msg = "you nick name : " + sender->getnickname()+ " | your user name : " + sender->getusername() + "\r\n";
        return info_msg;
    }
    else if (msg.find("!ping") != std::string::npos)
        return "PONG!\r\n";
    else if (msg.find("!quote") != std::string::npos)
    {
        
        std::string quote[] = {
        "The only way to do great work is to love what you do. - Steve Jobs",
        "Innovation distinguishes between a leader and a follower. - Steve Jobs",
        "Your time is limited, so don't waste it living someone else's life. - Steve Jobs", 
        "Stay hungry, stay foolish. - Steve Jobs",
        "Believe you can and you're halfway there. - Theodore Roosevelt"};
        int nb = rand() % 5;
        return std::string(quote[nb]) + "\r\n";
    };

    return "\r\n";
}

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
        AddToEventManager(cl->getfd(), msg, events);
        return false;
    }
    if (msg.empty())
    {
        std::string error = "412 " + cl->getnickname() + " :No text it send\r\n";
        AddToEventManager(cl->getfd(), msg, events);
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
            send_msg(cl->getfd(), msg);
            return;
        }
        AddToEventManager(foundclient->getfd(), message, events);
}


static void send_to_channel(std::string message, std::string msg, std::vector<channel*>&channels, client *cl, std::string sendto)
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
        AddToEventManager(cl->getfd(), msg, events);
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
    std::string bot_reply = bot_rely(cl, msg);
    if (bot_reply != "\r\n")
    {
        std::string reply = ":bot!bothost PRIVMSG "+ sendto + " :" +bot_reply;
        for (size_t i = 0; i < foundchannel->members.size(); i++)
        {
            AddToEventManager(foundchannel->members[i]->getfd(), reply, events);
        }   
    }
}


void privmsg(std::string msg, std::vector<channel*>&channels, std::string sendto, std::vector<client*>& clients, client* cl)
{
    if (!privmsg_validation(sendto, msg, cl))
        return ;

    std::string message = ":" + cl->getnickname() + "!"+ cl->getusername() + "@host PRIVMSG " + sendto + " :" + msg+ "\r\n";

    if (sendto == "bot")
    {
        std::string reply = bot_rely(cl , msg);
        std::string reply_msg = ":bot!bothostname  PRIVMSG " + cl->getnickname() +" :" + reply;
        AddToEventManager(cl->getfd(), reply_msg, events);
        return ;
    }
    if (sendto[0] == '$')
    {
        for (size_t i1 = 0; i1 < clients.size(); i1++)
        {
            if (clients[i1] != cl)
                AddToEventManager(clients[i1]->getfd(), message, events);
        }
        return ;
    }
    if (sendto[0] == '#' || sendto[0] == '&')
        send_to_channel(message, msg, channels, cl, sendto);
    else
        send_to_user(message, clients, cl, sendto);
}