#include "../includes/client.hpp"

client::client(int fd)
{
    this->fd = fd;
    username = "";
    nickname = "";
    realname = "";
    auth = false;
    regestred = false;
    userlen = 8;

    receivedNICK = false;
    receivedPASS = false;
    receivedUSER = false;
    alreadygetmsg = false;
}

client::~client()
{
}

int client::getfd()const
{
    return fd;
}
void client::setfd(int fd)
{
    this->fd = fd;
}

void client::setnickname(std::string name)
{
    this->nickname= name;
}
std::string client::getnickname()const
{
    return nickname;
}

std::string client::getrealname()
{
    return realname;
}
void client::setrealname(std::string name)
{
    this->realname = name;
}

size_t client::getuserlen()const
{
    return userlen;
}

bool client::isauth()const
{
    return auth;
}

bool client::isregestred()const
{
    return regestred;
}

void client::setauth(bool flag)
{
    auth = flag;
}

void client::setregestred(bool flag)
{
    regestred = flag;
}

bool client::hasreceivedpass() const
{
    return receivedPASS;
}

void client::setreceivedpass(bool flag)
{
    receivedPASS = flag;    
}

bool client::hasreceivednick() const
{
    return receivedNICK;
}

void client::setreceivednick(bool flag)
{
    receivedNICK = flag;
}
bool client::hasreceiveduser() const
{
    return receivedUSER;
}

void client::setreceiveduser(bool flag)
{
    receivedUSER = flag;
}


bool client::getalreadygetmsg()const
{
    return alreadygetmsg;
}
void client::setalreadygetmsg(bool flag)
{
    alreadygetmsg = flag;
}
std::string client::getusername()
{
    return(username);
}
void client::setusername(std::string name)
{
    username = name;
}

void client::sethostname(std::string host)
{
    this->hostname = host;
}
std::string client::gethostname()
{
    return hostname;
}