#include "cmds.hpp"

 
static bool validation_invite(std::vector<channel*>&channels, std::vector<client*>&clients, std::string channelname, std::string nickname, client *cl, channel* &foundchannel, client* &target_cl)
{
    if (!cl->isregestred())
    {
        std::string msg = "451 " +cl->getnickname() + " :You have not registered\r\n";
        AddToEventManager(cl->getfd(), msg, events);
        return false;
    }
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channelname == channels[i]->getname())
            foundchannel = channels[i];
    }
    if (!foundchannel || foundchannel->members.empty())
    {
        std::string error= "403 " + cl->getnickname() + " " + channelname + " :No such channel\r\n";
        AddToEventManager(cl->getfd(), error, events); 
        return false;
    }

    target_cl = found_cl_with_thesame_nickname(nickname, clients);
    if (!target_cl)
    {
        std::string error= "401 " + cl->getnickname() + " " + nickname + " :No such nickname\r\n";
        AddToEventManager(cl->getfd(), error, events); 
        return false;
    }
    if (foundchannel->hasclient(target_cl))
    {
        std::string error= "443 " + cl->getnickname() + " " + nickname + " "+channelname + " :is already on channel\r\n";
        AddToEventManager(cl->getfd(), error, events); 
        return false;
    }
    if (!foundchannel->hasclient(cl))
    {
        std::string error= "442 " + cl->getnickname() +" "+ channelname + " :You're not on that channel\r\n";
        AddToEventManager(cl->getfd(), error, events); 
        return false;
    }
    if (foundchannel->isInviteOnly() && !foundchannel->is_operator(cl->getfd()))
    {
        std::string error= "482 " + cl->getnickname() + " " + channelname + " :You re not channel operator\r\n";
        AddToEventManager(cl->getfd(), error, events); 
        return false;
    }
    return true;
}


void invite(std::vector<channel*>&channels, std::vector<client*>&clients, std::string channelname, std::string nickname, client *cl)
{
    channel* foundchannel = NULL;
    client* target_cl;

    if (!validation_invite(channels, clients, channelname, nickname, cl, foundchannel, target_cl))
        return ;

    std::string msg = "341 " +cl->getnickname() + " " +nickname +" "+ channelname + "\r\n";
    AddToEventManager(cl->getfd(), msg, events); 

    std::string user_msg = ":" + cl->getnickname() + "!" + cl->getusername() + "@host INVITE "+nickname + " "+ channelname+ "\r\n";
    AddToEventManager(target_cl->getfd(), user_msg, events);

    foundchannel->invitedcls.push_back(target_cl);
}

