#include "server.hpp"

std::vector<event_manager*> events;

bool Server::running = true;

void Server::handle_sig(int sig)
{
    (void)sig;
    std::cout<<"signal received\n";
    Server::running = false;
}

Server::Server(): ServerFd(-1)
{
    std::cout << "Server initialized" << std::endl;
}

Server::~Server()
{
    for(size_t i = 0; i < events.size(); i++)
    {
        delete events[i];
    }
    for (size_t i = 0; i < channels.size(); i++)
    {
        delete channels[i];
    }
    for (size_t i = 0; i < Clients.size(); i++)
    {
        if (Clients[i])
        {
            close(Clients[i]->getfd());
            delete Clients[i];
        }
    }
    channels.clear();
    Clients.clear();
    if (ServerFd != -1)
        close(ServerFd);
    
    std::cout<< "Server Terminated" << std::endl;
}

int Server::initialize_server(int port, const std::string& password)
{
    this->Password = password;
    this->ServerFd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);

    if (ServerFd == -1)
    {
        std::cerr << "Error: Could not create socket." << std::endl;
        return -1;
    }
    int en = 1;
    if (setsockopt(ServerFd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
    {
        close(ServerFd);
        perror("setsockopt failed");
        return -1;
    }
    std::cout << "Socket Created successfully (fd: " << ServerFd << ")" << std::endl;
    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(ServerFd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        std::cerr << "Binding failed." << std::endl;
        close(ServerFd);
        return -1;
    }
    if (listen(ServerFd, 10) == -1)
    {
        perror("listen failed");
        close(ServerFd);
        return -1;
    }


    // client *bot = new client(-1);
    // bot->setnickname("bot");
    // bot->setusername("bot");
    // bot->setregestred(true);
    // bot->setauth(true);
    // Clients.push_back(bot);

    
    return (0);
}

int Server::run()
{
    size_t pollout_now;
    size_t fd_index;
    std::vector<struct pollfd> fds;
    struct pollfd server_pfd;
    server_pfd.fd = ServerFd;
    server_pfd.events = POLLIN;
    server_pfd.revents = 0;
    fds.push_back(server_pfd);

    signal(SIGINT, Server::handle_sig);
    while(Server::running)
    {
        size_t full_continue = 0;
        pollout_now = 0;
        
        if(!events.empty())
        {
            for(fd_index = 0; fd_index < fds.size() ;fd_index++)
            {
                if(events[0]->fd == fds[fd_index].fd)
                    break;
            }
            if(fd_index < fds.size())
            {
                pollout_now = 1;
                fds[fd_index].events = POLLOUT;
            }
        }
        else
        {
            pollout_now = 0;
            fds[0].events = POLLIN;
        }
        int poll_count = poll(&fds[0], fds.size(),-1);
        if (poll_count < 0)
        {
            perror("poll");
            return -1;
        }
        if(pollout_now == 1)
        {
            if (!(fds[fd_index].revents & POLLOUT))
                continue;
            else
            {
                send_msg(fds[fd_index].fd, events[0]->data);
                delete events.front();
                events.erase(events.begin());
                fds[fd_index].events = POLLIN;
            }
        }
        else
        {
            for (size_t i = 0; i < fds.size() && !full_continue ; ++i)
            {
                if (!(fds[i].revents & POLLIN))
                    continue;
                if (fds[i].fd == ServerFd)
                {
                    struct sockaddr_in client_addr = {};
                    socklen_t client_len = sizeof(client_addr);
                    int client_fd = accept(ServerFd, (struct sockaddr *)&client_addr, &client_len);
                    if (client_fd < 0)
                    {
                        perror("accept");
                        full_continue = 1;
                        continue;
                    }
                    struct pollfd client_pfd;
                    client_pfd.fd = client_fd;
                    client_pfd.events = POLLIN;
                    client_pfd.revents = 0;
                    fds.push_back(client_pfd);
                    std::cout << "New client connected fd=" << client_fd << std::endl;
                    client *new_client = new client(client_fd);
                    this->Clients.push_back(new_client);

                }
                else
                {
                    std::vector<char> buffer;
                    buffer.resize(1024 + 1);
                    int bytes_received = recv(fds[i].fd, &buffer[0], 1024, MSG_DONTWAIT);
                    if (bytes_received <= 0)
                    {
                        std::cout << "Client disconnected" << std::endl;

                        client *cl = getcleintbyhisfd(fds[i].fd, this->Clients);
                        if (cl)
                            quit(this->channels, cl, this->Clients, "connection closed");
                        close(cl->getfd());
                        delete cl;
                        cl = NULL;
                        fds.erase(fds.begin() + i);
                        --i;
                    }
                    else
                    {
                        buffer[bytes_received] = '\0';
                        std::string str(&buffer[0], bytes_received);
                        client *cl = getcleintbyhisfd(fds[i].fd, this->Clients);
                        if (!cl)
                        {
                            full_continue = 1;
                            continue;
                        }
                        cl->full_buffer.append(str);
                        while (true)
                        {
                            size_t pos = cl->full_buffer.find('\n');
                            if (pos == std::string::npos)
                                break;
                            std::string command = cl->full_buffer.substr(0, pos + 1);
                            cl->full_buffer.erase(0, pos + 1);
                            this->ParseInput_RunCommands(fds[i].fd, command);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void Server::ParseInput_RunCommands(int client_fd, std::string input)
{
    size_t first = input.find_first_not_of(" \r\n");
    if (first == std::string::npos)
        return;
    input = input.substr(first);
    size_t space_pos = input.find_first_of(" \r\n");
    std::string command;
    std::string args;
    if (space_pos == std::string::npos)
    {
        command = input;
        args = "";
    }
    else
    {
        command = input.substr(0, space_pos);
        args = input.substr(space_pos + 1);

        size_t second = args.find_first_not_of(" \r\n");
        if (second == std::string::npos)
            args = "";
        else
            args = args.substr(second);
    }
    for (size_t i = 0; i < command.size(); i++)
        command[i] = std::toupper(command[i]);

    input = args;
    if (command == "PASS") 
    {
        pass_pars(client_fd, this->Clients, input, this->Password);
    }
    else if (command == "NICK")
    {
        nick_pars(input, this->Clients, client_fd);
    }
    else if (command == "JOIN")
    {
        join_pars(input, client_fd, this->Clients, this->channels);
    }
    else if (command == "TOPIC")
    {
        topic_pars(client_fd, input, this->channels, this->Clients);
    }
    else if (command == "USER")
    {
        user_pars(client_fd, this->Clients, input);
    }
    else if (command == "PRIVMSG")
    {
        privmsg_pars(client_fd, this->channels,  this->Clients, input);
    }
    else if (command == "MODE")
    {
         mode_pars(client_fd, this->channels, this->Clients, input);
    }
    else if (command == "INVITE")
    {
        invite_pars(input, client_fd, channels, Clients);
    }
    else if (command == "KICK")
    {
        kick_pars(args, this->channels, this->Clients, client_fd);
    }
    else if (command == "PING" || command == "CAP" || command == "NOTICE")
    {
        return ;
    }
    else
    {
        std::string error = "421 * " + command + " :Unknown command\r\n";
        AddToEventManager(client_fd, error, events);
    }
}
