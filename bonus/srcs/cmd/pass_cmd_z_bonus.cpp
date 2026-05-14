#include "cmds.hpp" 

static bool pass_validation(std::string pass, client *client)
{
    if (client->isregestred())
    {
        std::string msg = "462 * :You may not reregister\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return false;
    }
    if (client->hasreceivednick() || client->hasreceiveduser())
    {
        AddToEventManager(client->getfd(), "462 : PASS must be first\r\n", events);
        return false;
    }
    if (pass.empty())
    {
        AddToEventManager(client->getfd(), "461 *  PASS :Not enough parameters\r\n", events);
        return false;
    }
    return true;
}


void pass(std::string pass, std::string server_pass, client *client)
{

    if (!pass_validation(pass, client))
        return ;
    if (pass == server_pass)
    {
        client->setauth(true);
        client->setreceivedpass(true);
        return ;
    }
    else
    {
        client->setauth(false);
        client->setreceivedpass(false);
        std::string msg = "464 * :Password incorrect\r\n";
        AddToEventManager(client->getfd(), msg, events);
    }
}

