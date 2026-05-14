this project has been created as part of the 42 currriculum by zyahansa, rmardi

# description :
ft_irc is an IRC server implementation in c++ 98. the goal os to build a fully functional IRC server that handle multiple clients using non-blocking I/O and a 
single poll call. cleints can authenticate ,set nickname, join communicate in real 
time

# instruction :
## compilation =====>
    make
## execution =======>
    ./irc <port> <password>
    ./irc 1111 irc_4_noobs

## connect with a client 
    nc 127.0.0.1 -p 1111

## one connected 

/pass password
/nick nickname
/user username
/join #1337
/primsg free palestine

## resources
...


## ai usage
understand core networking concept and irc protocol structore and commande flow
