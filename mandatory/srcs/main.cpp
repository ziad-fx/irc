#include "server.hpp"

int main(int ac, char** av)
{
    if (ac != 3)
    {
        std::cerr << "Usage: ./irc <port> <password>" << std::endl;
        return 1;
    }
    for(int i = 0; av[1][i] ; i++)
    {
        if(av[1][i] < '0' || av[1][i] > '9')
        {
            std::cerr << "invalid port." << std::endl;
            return 1;
        }
    }
    int port = ft_atoi(av[1]);
    std::string password = av[2];
    if (port < 1024 || port > 65535)
    {
        std::cerr << "Error: Invalid port. Please use a port between 1024 and 65535." << std::endl;
        return 1;
    }
    if (password.empty())
    {
        std::cerr << "Error: Password cannot be empty." << std::endl;
        return 1;
    }
    Server ircServer;

    if (ircServer.initialize_server(port, password) != 0)
    {
         std::cerr << "Failed to start server." << std::endl;
         return 1;
    }
    std::cout << "--- IRC Server Started ---" << std::endl;
    std::cout << "Port:     " << port << std::endl;
    std::cout << "Password: " << password << std::endl;
    std::cout << "Listening for connections..." << std::endl;
    if (ircServer.run() != 0)
    {
        std::cerr << "Server Runtime Error occurred." << std::endl;
        return 1;
    }

    return 0;
}