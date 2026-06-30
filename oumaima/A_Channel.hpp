#ifndef A_CHANNEL_HPP
#define A_CHANNEL_HPP
// #include "A_channel.hpp"
#include <iostream>
#include <string>
// #include "A_user.hpp"

class Channel {
public:
    std::string name;
    std::vector<User*> users;
    std::string topic;
    std::vector<User*> invitedUsers;//
    bool inviteOnly ;
    bool topicRestricted;
    std::vector<User*> operators;
    bool hasKey;
    std::string key;
    bool hasLimit;
    size_t limit;
    Channel():inviteOnly(false),topicRestricted(false),hasKey(false),hasLimit(false){}

};

#endif