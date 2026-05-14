#ifndef CMDS_HPP
#define CMDS_HPP

#include "client.hpp"
#include "channel.hpp"
#include <string>
#include <sys/socket.h>
#include <iostream>
#include <string>
#include <unistd.h>

#include <cstdlib>

#include <vector>
#include "event_manager.hpp"

extern std::vector<event_manager*> events;

void AddToEventManager(int fd, std::string message, std::vector<event_manager*>& events);

void pass(std::string pass, std::string server_pass, client *client);
void user(std::string username, std::string realname, client *client);// mismatch

void nick(std::string name, client *cl, std::vector<client*>& clients);

void join(std::string channelname, client *client, std::vector<channel*> &channels, std::string passw);
void privmsg(std::string msg, std::vector<channel*>&channels, std::string sendto, std::vector<client*>& clients, client* cl);
void quit(std::vector<channel*> &channels, client *cl, std::vector<client*> &clients, std::string reason);
void kick(std::vector<channel*>&channels, std::string reason, client*cl, std::string channnelname, std::string user, std::vector<client*>& clients);
void invite(std::vector<channel*>&channels, std::vector<client*>&clients, std::string channelname, std::string nickname, client *cl);
void topic(std::vector<channel*> &channels, std::string channelname, client* cl ,std::string topic_mode, std::string topic);




void join_pars(std::string input, int c_fd,std::vector<client*> &clients, std::vector<channel*>&channels);
void pass_pars(int c_fd, std::vector<client*> &clients, std::string input, std::string server_password);
void nick_pars(std::string input, std::vector<client*>& clients, int c_fd);
void user_pars(int c_fd, std::vector<client*> &clients, std::string input);
void privmsg_pars(int c_fd, std::vector<channel*> &channels, std::vector<client*>& clients, std::string input);
void mode_pars(int c_fd, std::vector<channel*> &chs, std::vector<client *>&cls, std::string in);
void kick_pars(std::string input, std::vector<channel*> &channels, std::vector<client*> &clients, int c_fd);
void invite_pars(std::string input, int c_fd, std::vector<channel*> &channels, std::vector<client*> &clients);
void topic_pars(int c_fd, std::string input, std::vector<channel*> &channels, std::vector<client*> &clients);
void quit_pars(int c_fd, std::vector<channel*>&channels, std::vector<client*>&clients, std::string input);


client* found_cl_with_thesame_nickname(std::string nick, std::vector<client*> &clients);
client* getcleintbyhisfd(int fd, std::vector<client*>clients);
void send_msg(int fd, std::string message);
void delete_channel_if_its_empty(channel* chann, std::vector<channel*> &channels, size_t &i);
void invite_list(std::vector<channel*>channels, client *cl);

#endif
