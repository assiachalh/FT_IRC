#include "A_Channel.hpp"

Channel::Channel()
    : inviteOnly(false),
      topicRestricted(false),
      hasKey(false),
      hasLimit(false),
      limit(0)
{
}
Channel::Channel(const std::string& channelName, Client* creator)
    : name(channelName),
      inviteOnly(false),
      topicRestricted(false),
      hasKey(false),
      hasLimit(false),
      limit(0)
{
    users.push_back(creator);
    operators.push_back(creator);
}
std::string Channel::setName() const
{
    return name;
}
void Channel::addUser(Client* target)
{
    users.push_back(target);
}
void Channel::removeUser(int pos)
{
    users.erase(users.begin() + pos);
}
void Channel::addInvitedUsers(Client* target)
{
    invitedUsers.push_back(target);
}
void Channel::addOperators(Client* target)
{
    operators.push_back(target);
}
size_t Channel::sizeOperators()
{
    return (operators.size());
}
void Channel::sendMsg(Client& user, std::string &message)
{
    for (size_t i = 0; i < users.size(); i++)
    {
        if (users[i]->get_nickname() != user.get_nickname())
            send(users[i]->get_socket_fd(), message.c_str(), message.size(), 0);
    }
}
bool Channel::is_operator(int fd) const
{
    for (size_t i = 0; i < operators.size(); i++)
    {
        if (operators[i]->get_socket_fd() == fd)
            return true;
    }
    return false;
}

void Channel::remove_invitedUser(int fd)//
{
    for (size_t i = 0; i < invitedUsers.size(); i++)
    {
        if (invitedUsers[i]->get_socket_fd() == fd)
        {
            invitedUsers.erase(invitedUsers.begin() + i);
            return ;
        }
    }
    
}
void Channel::remove_operator(int fd)//
{
    for (size_t i = 0; i < operators.size(); i++)
    {
        if (operators[i]->get_socket_fd() == fd)
        {
            operators.erase(operators.begin() + i);
            return;
        }
    }
}
bool Channel::is_invitedUser(int fd) const
{
    for (size_t i = 0; i < invitedUsers.size(); i++)
    {
        if (invitedUsers[i]->get_socket_fd() == fd)
            return true;
    }
    return false;
}
int Channel::plase_user_in_channel(int fd)
{
    for (size_t i = 0; i < users.size(); i++)
    {
        if (users[i]->get_socket_fd() == fd)
            return i;
    }
    return -1;
}

bool Channel::is_inviteOnly() const
{
    return inviteOnly;
}

void Channel::setInviteOnly(bool auth)
{
    inviteOnly = auth;
}
void Channel::setHasLimit(bool h)
{
    hasLimit = h;
}
bool Channel::fullLimit() const
{
    if (hasLimit && users.size() >= limit)
        return true; 
    return false;
}
void Channel::setLimit(size_t l)
{
    limit = l;
}
bool Channel::is_hasKey() const
{
    return hasKey;
}
void Channel::setKey(bool hk, const std::string &k)
{
    hasKey = hk;
    key = k;
}
std::string Channel::getKey()
{
    return key;
}
void Channel::removeKey()
{
    hasKey = false;
    key.clear();
}
bool Channel::isTopicRestricted() const
{
    return topicRestricted;
}
void Channel::setTopicRestricted(bool t)
{
    topicRestricted = t;
}
void Channel::setTopic(const std::string &top)
{
    topic = top;
}
const std::string &Channel::getTopic() const
{
    return topic;
}