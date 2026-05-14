#include "cmds.hpp"
#include "server.hpp"

void pass_pars(int c_fd, std::vector<client*> &clients, std::string input, std::string server_password)
{
    std::vector<std::string>args = split(input);


    if (args.empty())
    {
        std::string error = "461 * :Not enough parameters\r\n";
        AddToEventManager(c_fd, error.c_str(), events);
        return;
    }
    std::string passw= args[0];
    for (size_t i = 0; i < clients.size(); i++)
    {
        if (c_fd == clients[i]->getfd())
        {
            pass(passw, server_password,clients[i]);
            return;
        }
    }
}
void nick_pars(std::string input, std::vector<client*>& clients, int c_fd)
{
    std::vector<std::string>args = split(input);
    std::string name;

    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;
    if (args.empty())
    {
        std::string error;

        if (cl->getnickname().empty())
            error = "461 * :Not enough parameters\r\n";
        else
            error = "461 " +cl->getnickname() +" :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    name = args[0];
    nick(name, cl, clients);
    return ;
}


void user_pars(int c_fd, std::vector<client*> &clients, std::string input)
{
    std::vector<std::string>args = split(input);
    std::string username = "";
    std::string realname = "";
    std::string mode = "";
    std::string unused = "";


    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;
    if (args.size() < 4)
    {
        std::string error;
        if (cl->getnickname().empty())
            error = "461 * USER :Not enough parameters\n Parameters:a <username> 0 * <realname>\r\n";
        else
            error = "461 " +cl->getnickname() + "USER :Not enough parameters\n Parameters:a <username> 0 * <realname>\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }

    username = args[0];
    mode = trim(args[1]);
    unused = trim(args[2]);

    if (mode[0] != '0' || unused[0] != '*')
    {
        std::string error = "error : \nParameters:a <username> 0 * <realname>\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }

    size_t colon_pos = input.find(':');
    if (colon_pos != std::string::npos)
        realname = input.substr(colon_pos + 1);
    else
    {
        for (size_t i = 3; i < args.size(); i++)
        {
            realname += args[i];
            if (i < args.size() - 1)
                realname+= " ";
        }
    }
    user(username,  realname, cl);
    return ;
}
void join_pars(std::string input, int c_fd,std::vector<client*> &clients, std::vector<channel*>&channels)
{
    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;
    std::vector<std::string>args = split(input);
    if (args.empty())
    {
        std::string error;
        if (cl->getnickname().empty())
            error = "461 * JOIN :Not enough parameters\r\n";
        else
            error = "461 " + cl->getnickname() +" JOIN :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    std::string channels_str = args[0];
    std::string passwords;
    if (args.size() > 1)
        passwords = args[1];
    std::vector<std::string>channels_list;
    channels_list = split_users(channels_str);
    
    std::vector<std::string>keys_list;
    if (!passwords.empty())
    {
        keys_list = split_users(passwords);
    }

    for (size_t i = 0; i < channels_list.size(); i++)
    {
        std::string channelname = channels_list[i];
        std::string pass;
        if (i < keys_list.size())
            pass = keys_list[i];
        else
            pass = "";
        join(channelname,cl, channels, pass);
    }
}


void privmsg_pars(int c_fd, std::vector<channel*> &channels, std::vector<client*>& clients, std::string input)
{
    std::string msg = "";
    std::string sendto = "";
    std::vector<std::string>args;
    args = split(input);


    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;

    if (args.size() < 2)
    {
        std::string error;
        if (cl->getnickname().empty())
            error = "461 * :Not enough parameters\r\n";
        else
            error = "461 " +cl->getnickname() +" :Notd enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    sendto = args[0];
    size_t npos = input.find(':');
    if (npos == std::string::npos)
    {
        std::string error = "461 * :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    msg = input.substr(npos + 1);
    std::vector<std::string> sendto_list = split_users(sendto);

    for (size_t i1 = 0; i1 < sendto_list.size(); i1++)
    {
        privmsg(msg, channels, sendto_list[i1], clients, cl);
    }
    return ; 
}


void quit_pars(int c_fd, std::vector<channel*>&channels, std::vector<client*>&clients, std::string input)
{
    std::string reason = "";
    size_t npos = input.find(':');
    if (npos == std::string::npos)
        reason = "";
    else
        reason = input.substr(npos + 1);

    for (size_t i = 0; i < clients.size(); i++)
    {
        if (c_fd == clients[i]->getfd())
        {
            quit(channels, clients[i] ,clients, reason);
            return ;
        }
    }
}


void kick_pars(std::string input, std::vector<channel*> &channels, std::vector<client*> &clients, int c_fd)
{
    std::string reason = "";
    std::string channelname;

    std::vector<std::string>args= split(input);


    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;
    if (args.size() < 2)
    {
        std::string error;

        if (cl->getnickname().empty())
            error = "461 *  KICK :Not enough parameters\r\n";
        else
            error = "461 " + cl->getnickname() +" KICK :Not enough parameters\r\n";
        AddToEventManager(c_fd, error.c_str(), events);
        return;
    }
    channelname = args[0];
    if (channelname.size() < 2 || (channelname[0] != '#' && channelname[0] != '&'))
    {
        std::string error = "403 " +channelname+ " :No such channel\r\n";
        AddToEventManager(c_fd, error, events);
        return ;
    }
    std::string user = args[1];
    std::vector<std::string>users = split_users(user);

    size_t col_pos = input.find(":");
    if (col_pos == std::string::npos)
        reason = "No reason specified";
    else
        reason = input.substr(col_pos + 1);
    

    for (size_t j = 0; j < users.size(); j++)
    {
        kick(channels, reason, cl, channelname, trim(users[j]), clients);
    }
    return ;

}

void invite_pars(std::string input, int c_fd, std::vector<channel*> &channels, std::vector<client*> &clients)
{
    std::vector<std::string>args= split(input);
    std::string nickname;
    std::string channelname;
    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;

    if (args.size() < 2)
    {
        std::string error;
        if (cl->getnickname().empty())
            error = "461 * INVITE :Not enough paarameters\r\n";
        else
            error = "461 "+cl->getnickname() +" INVITE :Not enough paarameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }

    nickname = args[0];
    channelname = args[1];
    if (channelname.size() < 2 || (channelname[0] != '#' && channelname[0] != '&'))
    {
        std::string error = "403 " +channelname+ " :No such channel\r\n";
        AddToEventManager(c_fd, error, events);
        return ;
    }
    invite(channels, clients, channelname, nickname, cl);

}



void topic_pars(int c_fd, std::string input, std::vector<channel*> &channels, std::vector<client*> &clients)
{
    std::vector<std::string>args= split(input);
    std::string  topic_msg = "";
    std::string channelname;
    std::string topic_mode;

    client* cl = getcleintbyhisfd(c_fd, clients);
    if (!cl)
        return ;
    if (args.empty())
    {
        std::string error;
        if (cl->getnickname().empty())
            error = "461 * :Not enough parameters\r\n";
        else
            error = "461 " + cl->getnickname() +" :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    channelname = args[0];
    if (channelname.size() < 2 || (channelname[0] != '#' && channelname[0] != '&'))
    {
        std::string error = "403 " +channelname+ " :No such channel\r\n";
        AddToEventManager(c_fd, error, events);
        return ;
    }


    size_t pos = input.find(':');
    if (pos == std::string::npos)
    {
        topic_mode = "view";
        topic(channels, channelname, cl ,topic_mode, "");
    }
    else
    {
         topic_msg = input.substr(pos + 1);
        topic_mode = "set";
        topic(channels, channelname, cl ,topic_mode, topic_msg);
    }


}

client* getcleintbyhisfd(int fd, std::vector<client*>clients)
{
    for (size_t i = 0; i < clients.size(); i++)
    {
        if (fd == clients[i]->getfd())
        {
            return clients[i];
        }
    }
    return NULL;
}