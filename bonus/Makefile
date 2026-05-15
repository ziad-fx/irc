NAME = irc_bonus
SRCS = srcs/main_bonus.cpp srcs/client_bonus.cpp srcs/channel_bonus.cpp \
	   srcs/cmd/kick_cmd_bonus.cpp \
	   srcs/cmd/mode_cmd_bonus.cpp \
	   srcs/cmd/utils_cmd_bonus.cpp \
	   srcs/cmd/privmsg_cmd_z_bonus.cpp \
	   srcs/cmd/pass_cmd_z_bonus.cpp \
	   srcs/cmd/invite_cmd_bonus.cpp \
	   srcs/cmd/quit_cmd_z_bonus.cpp \
	   srcs/cmd/User_cmd_z_bonus.cpp \
	   srcs/cmd/Nick_cmd_z_bonus.cpp \
	   srcs/cmd/join_cmd_z_bonus.cpp \
	   srcs/cmd/topic_cmd_bonus.cpp \
	   srcs/server/server_bonus.cpp \
	   srcs/cmd/parsing_cmd_bonus.cpp \
	   srcs/server/utils_bonus.cpp

OBJS = $(SRCS:.cpp=.o)

CC = c++

CFLAG = -Wall -Wextra -Werror  -Iincludes -std=c++98 

all: $(NAME)

$(NAME) : $(OBJS)
	$(CC) $(CFLAG) -o $(NAME) $(OBJS)

%.o: %.cpp includes/server.hpp  includes/utils.hpp includes/cmds.hpp includes/client.hpp includes/channel.hpp
	$(CC) $(CFLAG) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all
