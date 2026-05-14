#ifndef CHANNEL_HPP
#define CHANNEL_HPP


#include "client.hpp"
#include <vector>
#include <string>
#include <sys/socket.h>

class channel
{
    private:
        std::string topic;
        std::string key;
        bool inviteOnly;
        bool topicRestricted;
        bool keyRequired;
        bool hasLimit;

        std::string channelname;
        std::string pass;
        int maxusers;

    public :

        size_t getmaxusers();
        void setmaxusers(int i);
        bool gethaslimit();
        void sethaslimit(bool var);

        std::string getpass();
        void setpass(std::string p);

        std::vector<client*> members;
        std::vector<client*> operators;
        std::vector<client*>invitedcls;

        bool hasclient(client* cl);


        std::string getname();
        channel(std::string name);
        ~channel();


        void setTopic(std::string newTopic);
        std::string getTopic();

        void setHasLimit(bool HL);
        void setTopicRestricted(bool TR);
        bool getTopicRestricted();


        void setKeyRequired(bool KR);
        bool getKeyRequired();


        void setInviteOnly(bool val);
        bool isInviteOnly();

        void setKey(std::string k);
        std::string getKey();

        void addOperator(client* cl);
        void removeoperator(client* cl);
        bool is_operator(int fd);


        void remove_client(client* cl);
};

#endif