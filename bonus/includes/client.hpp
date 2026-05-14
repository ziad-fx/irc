#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>

class client
{
    private:
        int fd;
        std::string nickname;
        std::string username;
        std::string realname;
        int userlen;
        bool auth;
        bool regestred;



        bool receivedPASS;
        bool receivedUSER;
        bool receivedNICK;

        std::string hostname;

        bool alreadygetmsg;
    public :
        std::string full_buffer;
        client(int fd);
        ~client();

        std::string getnickname()const;
        void setnickname(std::string name);

        int getfd()const;
        void setfd(int fd);

        std::string getusername();
        void setusername(std::string name);

        std::string getrealname();
        void setrealname(std::string name);

        size_t getuserlen()const;

        bool isauth()const;
        bool isregestred()const;

        void setauth(bool flag);
        void setregestred(bool flag);

        bool hasreceivedpass() const;
        void setreceivedpass(bool flag);

        bool hasreceivednick() const;
        void setreceivednick(bool flag);

        bool hasreceiveduser() const;
        void setreceiveduser(bool flag);

        bool getalreadygetmsg()const;
        void setalreadygetmsg(bool flag);

        void sethostname(std::string host);
        std::string gethostname();
};

#endif