#include "cmds.hpp"

void user(std::string username, std::string realname, client *client)
{
    if (!client->hasreceivedpass())
    {
        if (client->getnickname().empty())
            AddToEventManager(client->getfd(), "464 * : you must send PASS before USER\r\n", events);
        else
        {
            std::string msg = "464 " + client->getnickname() +  " : you must send PASS before USER\r\n";
            AddToEventManager(client->getfd(), msg, events);
        }
        return ;
    }


    if (client->isregestred())
    {
        std::string msg = "462 " +client->getnickname() + " :You may not reregister\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return ;
    }
    if (username.empty())
    {
        AddToEventManager(client->getfd(), "461 USER :Not enough parameters\r\n", events);
        return;
    }
    if (realname.empty())
    {
        if (client->getnickname().empty())
            realname = "*";
        else
            realname = client->getnickname();
    }

    username = "~" + username;
    if (username.length() > client->getuserlen())
        username = username.substr(0, client->getuserlen());

    client->setusername(username);
    client->setrealname(realname);
    client->setreceiveduser(true);

    if (client->hasreceivedpass() && client->hasreceivednick())
    {
        client->setregestred(true);
        std::string msg = ":localhost 001 " + client->getnickname() + " :welcome to the IRC network" +client->getnickname() + "!"+ client->getnickname() + "@host\r\n";
        AddToEventManager(client->getfd(), msg, events);
        return ;
    }
}
