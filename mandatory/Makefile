NAME = irc
SRCS = srcs/main.cpp srcs/client.cpp srcs/channel.cpp \
	   srcs/cmd/kick_cmd.cpp \
	   srcs/cmd/mode_cmd.cpp \
	   srcs/cmd/utils_cmd.cpp \
	   srcs/cmd/privmsg_cmd_z.cpp \
	   srcs/cmd/pass_cmd_z.cpp \
	   srcs/cmd/invite_cmd.cpp \
	   srcs/cmd/quit_cmd_z.cpp \
	   srcs/cmd/User_cmd_z.cpp \
	   srcs/cmd/Nick_cmd_z.cpp \
	   srcs/cmd/join_cmd_z.cpp \
	   srcs/cmd/topic_cmd.cpp \
	   srcs/server/server.cpp \
	   srcs/cmd/parsing_cmd.cpp \
	   srcs/server/utils.cpp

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

