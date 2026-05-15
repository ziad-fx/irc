#include "../../includes/server.hpp"
void mode_pars(int c_fd, std::vector<channel*> &chs, std::vector<client *>&cls, std::string in)
{
    int i = -1;
    int t = -1;
    int l = -1;
    int o = -1;
    int k = -1;
    
    int value = 1;
    bool is_operator;
    bool is_registered;
    size_t ch_idx;
    size_t cl_idx;
    int channel_exists = 0;

    is_registered = false;
    for(cl_idx = 0; cl_idx < cls.size(); cl_idx++)
    {
        if(c_fd == cls[cl_idx]->getfd())
        {
            if(cls[cl_idx]->isregestred())
                is_registered = true;
            break;
        }
    }
    if(!is_registered)
    {
        std::string error= "451 " + cls[cl_idx]->getnickname() + " :You have not registered\r\n";
        AddToEventManager(cls[cl_idx]->getfd(), error, events);
        return;
    }
    if (in.empty())
    {
        std::string error = "461 * MODE :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    std::string argument;
    size_t pos = in.find_first_of(" \r\n");
    if (pos == std::string::npos)
    {
        std::string error = "461 * MODE :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    std::string first_arg = in.substr(0, pos);
    if (first_arg.empty())
    {
        std::string error = "461 * MODE :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    if (first_arg[0] != '#' && first_arg[0] != '&')
    {
        std::string error = "461 * MODE :Not enough parameters\r\n";
        AddToEventManager(c_fd, error, events);
        return;
    }
    if (first_arg[0] == '#' || first_arg[0] == '&')
    {
        for (ch_idx = 0; ch_idx < chs.size(); ch_idx++)
        {
            if (chs[ch_idx]->getname() == first_arg)
            {
                channel_exists = 1;
                break;
            }
        }
        if (!channel_exists)
        {
            std::string error = "401 * " + first_arg + " :No such channel\r\n";
            AddToEventManager(c_fd, error, events);
            return;
        }
        is_operator = false;
        for (size_t index1 = 0; index1 < chs[ch_idx]->operators.size(); index1++)
        {
            if (c_fd == chs[ch_idx]->operators[index1]->getfd())
            {
                is_operator = true;
                break;
            }
        }
        std::string rest = in.substr(pos + 1);
        pos = rest.find_first_not_of(" \r\n");
        if (pos == std::string::npos)
        {
            std::string modes = "";
            if (chs[ch_idx]->isInviteOnly() == 1)
                modes += "i";
            if (chs[ch_idx]->getTopicRestricted() == 1)
                modes += "t";
            if (chs[ch_idx]->getKeyRequired() == 1)
                modes += "k";
            if (chs[ch_idx]->gethaslimit() == 1)
                modes += "l";
            if (!modes.empty())
                modes = "+" + modes;
            std::string response = "324 " + cls[cl_idx]->getnickname() + " " + first_arg + " " + modes + "\r\n";
            AddToEventManager(c_fd, response, events);
            return;
        }
        rest = rest.substr(pos);
        pos = rest.find_first_of(" \r\n");
        std::string flags = rest.substr(0, pos);
        if (!is_operator)
        {
            std::string error = "482 * " + first_arg + " :You're not channel operator\r\n";
            AddToEventManager(c_fd, error, events);
            return;
        }
        pos = rest.find_first_of(" \r\n");
        if (pos != std::string::npos)
            rest = rest.substr(pos + 1);
        else
            rest = "";
        for (size_t flag_idx = 0; flag_idx < flags.size(); flag_idx++)
        {
            if((flags[flag_idx] == 'l' && value == 1)|| (flags[flag_idx] == 'k' && value == 1)
            || (flags[flag_idx] == 'o'))
            {
                pos = rest.find_first_not_of(" \r\n");
                if(pos != std::string::npos)
                {
                    rest = rest.substr(pos);
                    pos = rest.find_first_of(" \r\n");
                    if(pos == std::string::npos)
                    {
                        argument = rest;
                        rest = "";
                    }
                    else
                    {
                        argument = rest.substr(0, pos);
                        rest = rest.substr(pos);
                    }
                }
                else
                {
                    argument = "";
                    rest = "";
                }
            }
            if (flags[flag_idx] == '+')
                value = 1;
            else if (flags[flag_idx] == '-')
                value = 0;
            else if (flags[flag_idx] == 'k')
            {
                k = value;
                if(k == 0)
                {
                    chs[ch_idx]->setKeyRequired(k);
                }
                else if (k == 1)
                {
                    chs[ch_idx]->setKeyRequired(k);
                    if(argument.empty())
                    {
                        std::string error = "461 *MODE : :Not enough parameters\r\n";
                        AddToEventManager(c_fd, error, events);
                        return;
                    }
                    chs[ch_idx]->setKey(argument);
                }
            }
            else if (flags[flag_idx] == 'o')
            {
                o = value;
                if(argument.empty())
                {
                    std::string error = "461 * MODE :Not enough parameters\r\n";
                    AddToEventManager(c_fd, error, events);
                    return;
                }
                bool target_is_operator = false;
                for (size_t index = 0; index < chs[ch_idx]->operators.size(); index++)
                {
                    if (argument == chs[ch_idx]->operators[index]->getnickname())
                    {
                        target_is_operator = true;
                        break;
                    }
                }
                if (o == 1 && !target_is_operator)
                {
                    for (size_t i = 0; i < chs[ch_idx]->members.size(); i++)
                    {
                        if (chs[ch_idx]->members[i]->getnickname() == argument)
                        {
                            chs[ch_idx]->operators.push_back(chs[ch_idx]->members[i]);
                            break;
                        }
                    }
                }
                else if (o == 0 && target_is_operator)
                {
                    for (size_t index = 0; index < chs[ch_idx]->operators.size(); index++)
                    {
                        if (argument == chs[ch_idx]->operators[index]->getnickname())
                        {
                            chs[ch_idx]->operators.erase(chs[ch_idx]->operators.begin() + index);
                            break;
                        }
                    }
                }
            }
            else if (flags[flag_idx] == 'i')
            {
                i = value;
                chs[ch_idx]->setInviteOnly(i);
            }
            else if (flags[flag_idx] == 'l')
            {
                l = value;
                if(l == 0)
                {
                    chs[ch_idx]->setHasLimit(l);
                }
                else if (l == 1)
                {
                    int invalid = 0;
                    if(argument.empty())
                    {
                        std::string error = "461 *MODE : :Not enough parameters\r\n";
                        AddToEventManager(c_fd, error, events);
                        return;
                    }
                    if(argument[0] != '+' && argument[0] != '+'
                        && (argument[0] < '0' || argument[0] > '9'))
                    {
                        invalid = 1;
                    }
                    for(size_t z = 0; z < argument.size(); z++)
                    {
                        if(argument[z] < '0' || argument[z] > '9')
                        {
                            invalid = 1;
                        }
                    }
                    int maxusers = ft_atoi(argument.c_str());
                    if(maxusers < 0)
                    {
                        invalid = 1;
                    }
                    if (invalid)
                        continue;
                    chs[ch_idx]->setHasLimit(l);
                    chs[ch_idx]->setmaxusers(maxusers);
                }
            }
            else if (flags[flag_idx] == 't')
            {
                t = value;
                chs[ch_idx]->setTopicRestricted(t);
            }
        }
    }
}