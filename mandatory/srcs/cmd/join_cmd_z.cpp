#include "../../includes/cmds.hpp"


static void brodcast_join(client *cl, std::string channelname,channel* chan, int flag)
{
    std::string msg;
    if (flag == 1)
        msg = ":"+ cl->getnickname() +"!" +cl->getusername() +"@host JOIN "+channelname+ "\r\n";
    else if (flag == 2)
        msg = ":"+ cl->getnickname() +"!" + cl->getusername() +"@host PART "+ chan->getname()+"\r\n";

    for (size_t i2 = 0; i2 < chan->members.size(); i2++)
    {
        AddToEventManager(chan->members[i2]->getfd(), msg, events);
    }   
}

static void send_topic(client *cl, std::string channelname, channel* chan)
{
    if (!chan->getTopic().empty())
    {
        std::string msg = "332 " + cl->getnickname()+ " " +channelname +" :" + chan->getTopic()+ "\r\n";
        AddToEventManager(cl->getfd(), msg, events);
    }
    else
    {
        std::string msg = "332 " + cl->getnickname()+ " " +channelname + " :No topic is set\r\n";
        AddToEventManager(cl->getfd(), msg, events);
    } 
}

static void sendnames(channel* chan, std::string channelname, client* cl)
{
    std::string listname;
    for (size_t i = 0; i < chan->members.size(); i++)
    {
        if (i > 0)
            listname += " ";
        if (chan->is_operator(chan->members[i]->getfd()))
            listname += "@";
        listname += chan->members[i]->getnickname();
    }
    std::string msg = "353 " + cl->getnickname() + " = "+ channelname + " :" +listname + "\r\n";
    AddToEventManager(cl->getfd(), msg, events);

    msg= "366 " + cl->getnickname()+ " "+ channelname + " :End of names /NAMES list\r\n";
    AddToEventManager(cl->getfd(), msg, events);
}

static void joinmsg(std::string channelname, channel* chan, client*cl)
{
    brodcast_join(cl, channelname, chan, 1);
    send_topic(cl, channelname, chan);
    sendnames(chan , channelname, cl);
}

static bool validation(client* client, std::string channelname)
{
    if (!client->isregestred())
    {
        std::string msg= "451 " +client->getnickname() + " :You have not registered\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return false;
    }
    if (channelname.empty())
    {
        std::string msg= "461 " +client->getnickname() + " JOIN :Not enough parameters\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return false;
    }
    if (channelname.size() < 2 || (channelname[0] != '#' && channelname[0] != '&'))
    {
        std::string msg= "403 " + client->getnickname() + " " + channelname + " :No such channel\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return false;
    }
    for (size_t i = 1; i < channelname.size(); i++)
    {
        if (channelname[i] == ' ' || channelname[i] == ',' || channelname[i] == '\"' || channelname[i] == '\'' || channelname[i] == '#' || channelname[i] == '&')
        {
            std::string msg= "403 " + client->getnickname() + " " + channelname + " :No such channel\r\n";
            AddToEventManager(client->getfd(), msg, events);
            return false;
        }
    }
    return true;
}

static void leave_all_channels(client* client, std::vector<channel*>&channels)
{
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i]->hasclient(client))
        {
            brodcast_join(client, "", channels[i], 2);
            channels[i]->remove_client(client);
            if (channels[i]->members.empty())
            {
                delete channels[i];
                channels.erase(channels.begin() + i);
                i--;
            }
        }
    }
}

static bool check_user_limit(channel* chann, client * client, std::string channelname)
{
    if (!chann->gethaslimit())
        return true;
    if (chann->members.size() >= chann->getmaxusers() && chann->getmaxusers() > 0)
    {
        std::string msg= "471 " +client->getnickname()+ " " + channelname + " :Cannot join channel (+l)\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return false;
    }
    return true;
}

static bool already_member(channel* chan, client *client)
{
    for (size_t i2 = 0; i2 < chan->members.size(); i2++)
    {
        if(chan->members[i2] == client)
            return true;
    }
    return false;
}
static bool is_invited(channel* chann, client * client, std::string channelname)
{
    if (chann->isInviteOnly())
    {
        bool invitedflag = false;
        for (size_t j = 0; j < chann->invitedcls.size(); j++)
        {
            if (client == chann->invitedcls[j])
            {
                invitedflag = true;
                break;
            }
        }
        if (!invitedflag)
        {
            std::string msg = "473 " + client->getnickname() + " "+ channelname + " :Cannot join channel (+i)\r\n";
            AddToEventManager(client->getfd(), msg, events);
            return false;
        }
        
    }
    return true;
}
static bool channel_key(channel* chann, std::string channelname, client *client, std::string passw)
{
    if (!chann->getKeyRequired())
        return true;
    if (chann->getKey().empty() )
        return true;

    if (passw.empty() || chann->getKey() != passw)
    {
        std::string msg= "475 " +client->getnickname() +" " +channelname+ " :Cannot join channel (+k)\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return false;
    }
    return true;
}
static void create_channel(std::string channelname, client* client, std::vector<channel*>&channels, std::string passw)
{
    channel *newchannel = new channel(channelname);
    if (!passw.empty())
    {
        newchannel->setKey(passw);
        newchannel->setKeyRequired(true);
    }
    newchannel->members.push_back(client);
    newchannel->operators.push_back(client);
    channels.push_back(newchannel);
    joinmsg(channelname, newchannel, client);
}
static void remove_invited_from_list(channel *chann, client* client)
{
    for (size_t j = 0; j < chann->invitedcls.size(); j++)
    {
        if (client == chann->invitedcls[j])
        {
            chann->invitedcls.erase(chann->invitedcls.begin() + j);
            break;
        }
    } 
}
static bool join_existing_channel(bool &chann_exists, std::vector<channel*>&channels, std::string channelname, client *client, std::string passw)
{
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i]->getname() == channelname)
        {
            chann_exists = true;
            if (!check_user_limit(channels[i], client, channelname))
                return false;
            if(already_member(channels[i], client))
                return false;
            if (!is_invited(channels[i], client, channelname))
                return false;
            if(!channel_key(channels[i], channelname, client, passw))
                return false;

            remove_invited_from_list(channels[i], client);
            channels[i]->members.push_back(client);
            joinmsg(channelname, channels[i], client);
            return  true;
        }
    }
    return false;
}

void join(std::string channelname, client *client, std::vector<channel*> &channels, std::string passw)
{
    if (channelname == "0")
    {
        leave_all_channels(client, channels);
        return;
    }
    if (!validation(client, channelname ))
        return ;
    bool chann_exists = false;
    if (join_existing_channel(chann_exists, channels, channelname, client, passw))
        return ;
    if (!chann_exists)
        create_channel(channelname, client, channels, passw);
}
