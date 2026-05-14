#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <vector>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <poll.h>
#include <fcntl.h>
#include <cerrno>
#include <cstdlib>
#include <cstdio>
#include "client.hpp"
#include <csignal>
#include "cmds.hpp"
#include "./utils.hpp"
#include "event_manager.hpp"
class Server
{
    private:
        int ServerFd;
        std::string Password;
        std::vector<client*> Clients;
        std::vector<channel*> channels;
        static bool running;
        static void handle_sig(int sig);
    public:
        Server();
        ~Server();

        int initialize_server(int port, const std::string& password);
        int run();
        void ParseInput_RunCommands(int client_fd, std::string input);
        
};

#endif