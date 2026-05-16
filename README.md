this project has been created as part of the 42 currriculum by zyahansa, rmardi

# description :
ft_irc is an IRC server implementation in c++ 98. the goal os to build a fully functional IRC server that handle multiple clients using non-blocking I/O and a 
single poll call. cleints can authenticate ,set nickname, join communicate in real time

# instruction :
## compilation =====>
    make
## execution =======>
    ./irc <port> <password>
    ./irc 1111 irc_4_noobs

## connect with a client 
    nc -C 27.0.0.1  1111

## one connected 

/pass password
/nick nickname
/user username
/join #1337
/primsg free palestine
/topic #1337
/kick #1337 nickname
/invite nickname #1337
/mode #1337 +k

## resources
https://modern.ircdocs.horse
https://medium.com/@afatir.ahmedfatir/small-irc-server-ft-irc-42-network-7cee848de6f9


## ai usage
understand core networking concept and irc protocol structore and commande flow
