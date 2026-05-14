#include "channel.hpp"

channel::channel(std::string name)
{
    channelname = name;
    maxusers = 0;
    inviteOnly = false;
    topicRestricted = false;
}

channel::~channel()
{
}

bool channel::hasclient(client* client)  
{
    for (size_t i = 0; i < members.size(); i++)
    {
        if (members[i] == client)
            return true;
    }
    return false;
}



std::string channel::getname()
{
    return channelname;
}
std::string channel::getpass()
{
    return pass;
}

void channel::setpass(std::string p)
{
    pass = p;
}

void channel::setmaxusers(int n)
{
    maxusers = n;
}
size_t channel::getmaxusers()
{
    return maxusers;
}

void channel::setTopic(std::string newTopic)
{
    topic = newTopic;
}

std::string channel::getTopic()
{
    return topic;
}


void channel::setInviteOnly(bool val)
{
    inviteOnly = val;
}

bool channel::isInviteOnly()
{
    return inviteOnly;
}


void channel::setKey(std::string k)
{
    key = k;
}

std::string channel::getKey()
{
    return key;
}


void channel::addOperator(client* client)
{
    if (!is_operator(client->getfd()))
        operators.push_back(client);
}

void channel::removeoperator(client* cl)
{
    for (size_t i = 0; i < operators.size(); i++)
    {
        if (operators[i] == cl)
        {
            operators.erase(operators.begin() + i);
            break;
        }
    }
}

bool channel::is_operator(int fd)
{
    for (size_t i = 0; i < operators.size(); i++)
    {
        if (fd == operators[i]->getfd())
            return true;
    }
    return false;
}

void channel::remove_client(client* cl)
{
    for (size_t i = 0; i < members.size(); i++)
    {
        if (cl == members[i])
        {
            members.erase(members.begin() + i);
            break;
        }
    }
    removeoperator(cl);
}


void channel::setTopicRestricted(bool TR)
{
    this->topicRestricted = TR;
}
bool channel::getTopicRestricted()
{
    return this->topicRestricted;
}
void channel::setKeyRequired(bool KR)
{
    this->keyRequired = KR;
}
void channel::setHasLimit(bool HL)
{
    this->hasLimit = HL;
}
bool channel::getKeyRequired()
{
    return this->keyRequired;
}


bool channel::gethaslimit()
{
    return hasLimit;
}
void channel::sethaslimit(bool var)
{
    this->hasLimit = var;
}