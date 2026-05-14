#include "cmds.hpp"



void topic(std::vector<channel*> &channels, std::string channelname, client* cl ,std::string topic_mode, std::string topic)

{
    if (!cl->isregestred())
    {
        std::string msg = "451 " +cl->getnickname() + " :You have not registered\r\n";
        AddToEventManager(cl->getfd(), msg, events);
        return ;
    }
    channel* targetchann = NULL;

    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channelname == channels[i]->getname())
            targetchann = channels[i];
    }
    if (!targetchann)
    {
        std::string error = "403 " + cl->getnickname() + " " +channelname + " :No such channel\r\n";
        AddToEventManager(cl->getfd(), error, events);
        return ;
    }
    if (!targetchann->hasclient(cl))
    {
        std::string error = "442 " + cl->getnickname() + " " +channelname + " :You re not on that channel\r\n";
        AddToEventManager(cl->getfd(), error, events);
        return ;
    }


    if (topic_mode == "view")
    {
        if (targetchann->getTopic().empty())
        {
            std::string topic_msg = "331 " + cl->getnickname() + " "+ channelname + " :No topic is set\r\n";
            AddToEventManager(cl->getfd(), topic_msg, events);
        }
        else
        {
            std::string msg = "332 " + cl->getnickname() + " " +channelname + " :"+ targetchann->getTopic() + " " + "\r\n";
            AddToEventManager(cl->getfd(), msg, events);
        }
        return ;
    }
    else if (topic_mode == "set")
    {
        if (!targetchann->is_operator(cl->getfd()) && targetchann->getTopicRestricted())
        {   
            std::string error= "482 " + cl->getnickname() + " " + channelname + " :You re not channel operator\r\n";
            AddToEventManager(cl->getfd(), error, events); 
            return ;
        }
        targetchann->setTopic(topic);
    }
    std::string message;
    std::string source = ":"+cl->getnickname() + "!" +cl->getusername() + "@host";
    if (topic.empty())
        message = source +" TOPIC " +channelname + " \r\n";
    else
        message = source +" TOPIC " + channelname + " :" +topic+ "\r\n";
    for (size_t i = 0; i < targetchann->members.size(); i++)
    {
        AddToEventManager(targetchann->members[i]->getfd(), message, events);
    }
}