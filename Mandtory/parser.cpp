#include "server.hpp"

//USER user 0 * :Real Name
//USER <username> <hostname> <servername> :<realname>
std::string Server::cmd_USER(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 4)
        return "ERROR: need more params\r\n";
    
    if (args[3][0] != ':')
        return "ERROR: invalid USER format\r\n";
    std::string real = args[3].substr(1);
    if (real.empty())
        return "ERROR: empty USER\r\n";
    if (!user.get_username().empty())
            return "ERROR: already username set\n";
    user.set_username(args[0]);
    user.set_realname(real);
    checkRegistration(user);
    return "";
}
// PASS hello123
std::string Server::cmd_PASS(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need password\r\n";
    if (args.size() > 1)
        return "ERROR: too many parameters\r\n";
    if (user.getAuthenticated())
            return "ERROR: already authenticated\r\n";
    if (args[0] == password)
    {
        user.setAuthenticated(true);
        checkRegistration(user);

        return "";
    }
    return "ERROR: invalid password\r\n";
}
//NICK IMA
std::string Server::cmd_NICK(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need nick\r\n";
    if (args.size() > 1)
        return "ERROR: too many parameters\r\n";
    if (!isValidNickname(args[0]))
        return "ERROR: invalid nickname\r\n";
    if (user.get_nickname() == args[0])
        return "";
    if (!checkNickname(args[0]))
        return "ERROR: this nick is already in use, choose another nick\n";
    user.set_nickname(args[0]);
    checkRegistration(user);

    return "";
}

std::string Server::cmd_JOIN(Client& user, const std::vector<std::string>& args)
{
    if (!user.getRegistered())
        return "ERROR: you have not registered\r\n";
    if (args.size() < 1)
        return "ERROR: need channel name\r\n";
    if (args.size() > 2)
            return "ERROR: too many parameters\r\n";
    if (args[0][0] != '#')
        return "ERROR: channel must start with #\r\n";
    if (args[0].size() == 1)
        return "ERROR: invalid channel\r\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
    {
        if (args.size() > 1)
            return "ERROR: too many parameters\r\n";
        Channel *obj = new Channel(args[0], &user);
        channels.push_back(obj);
        std::string msg = ":" + user.get_nickname()
                + " JOIN "
                + obj->getName()
                + "\r\n";
        obj->broadcast(msg);
        std::string names =
        ":ircserv 353 " + user.get_nickname()
        + " = "
        + obj->getName()
        + " :"
        + obj->getNamesList()
        + "\r\n";
        send(user.get_fd(), names.c_str(), names.size(), 0);
        std::string end =
        ":ircserv 366 "
        + user.get_nickname()
        + " "
        + obj->getName()
        + " :End of /NAMES list\r\n";

    send(user.get_fd(), end.c_str(), end.size(), 0);
        return "";
    }
    if (!channel->is_hasKey() && args.size() == 2)
        return "ERROR: unexpected key\r\n";
    if (channel->plase_user_in_channel(user.get_fd()) != -1)
        return "ERROR: already in channel\r\n";
    if (channel->is_hasKey())
    {
        if (args.size() < 2)
            return "ERROR: need key\r\n";
        
        if (args[1] != channel->getKey())
            return "ERROR: bad key\r\n";
    }
    if (channel->fullLimit())
        return "ERROR: channel is full\r\n";
    
    if (channel->is_inviteOnly())
    {
        if (!channel->is_invitedUser(user.get_fd()))//
            return "ERROR: invite only channel\r\n";
        channel->remove_invitedUser(user.get_fd());//
    }
    channel->addUser(&user);
    std::string msg = ":" + user.get_nickname()
            + " JOIN "
            + channel->getName()
            + "\r\n";

    channel->broadcast(msg);
    std::string names =
        ":ircserv 353 " + user.get_nickname()
        + " = "
        + channel->getName()
        + " :"
        + channel->getNamesList()
        + "\r\n";
        send(user.get_fd(), names.c_str(), names.size(), 0);
        std::string end =
        ":ircserv 366 "
        + user.get_nickname()
        + " "
        + channel->getName()
        + " :End of /NAMES list\r\n";

    send(user.get_fd(), end.c_str(), end.size(), 0);
    return "";
}
std::string Server::cmd_PRIVMSG(Client& user, const std::vector<std::string>& args)
{
if (!user.getRegistered())
        return "ERROR: you have not registered\r\n";
    if (args.size() < 2)
        return "ERROR: need target and message\r\n";

    if (args[1][0] != ':')
        return "ERROR:  invalid message format\r\n";
    std::string text = args[1].substr(1);
    if (text.empty())
        return "ERROR: No text to send\n";
         
    std::string message = ":" + user.get_nickname() + " PRIVMSG " + args[0] + " :" + text + "\r\n";
    if (args[0][0] != '#')
    {
        Client *target = findUser(args[0]);
        if (!target)
            return "ERROR: User not found\r\n";
        send(target->get_fd(), message.c_str(), message.size(), 0);
        return "";
    }
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    channel->sendMsg(user, message);
    return "";
}
//TOPIC #chat
//TOPIC #chat :new topic
std::string Server::cmd_TOPIC(Client& user, const std::vector<std::string>& args)
{
if (!user.getRegistered())
        return "ERROR: you have not registered\r\n";
    if (args.size() < 1)
        return "ERROR: need channel\r\n";
    if (args.size() > 2)
        return "ERROR: too many parameters\r\n";

    if (args[0][0] != '#')
        return "ERROR: invalid channel\r\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (args.size() == 1)
    {
        if (channel->getTopic().empty())
            return "No topic is set\r\n";
        std::string msg = "topic: " + channel->getTopic() + "\r\n";
        return msg;
    }
    
    if (channel->isTopicRestricted() && !channel->is_operator(user.get_fd()))
        return "ERROR: topic restricted\r\n";
    
    if (args[1][0] != ':')
        return "ERROR:  invalid topic format\r\n";
    std::string topic = args[1].substr(1);
    channel->setTopic(topic);
    std::string msg = ":" + user.get_nickname() + " TOPIC " + channel->getName() + " :" + topic + "\r\n";
    channel->broadcast(msg);
    return "";
}
//INVITE sara #chat
std::string Server::cmd_INVITE(Client& user, const std::vector<std::string>& args)
{
    if (!user.getRegistered())
        return "ERROR: you have not registered\r\n";
    if (args.size() < 2)
        return "ERROR: need nickname and channel\r\n";
    if (args.size() > 2)
        return "ERROR: too many parameters\r\n";
    if (args[0][0] == '#' || args[0][0] == ':')
        return "ERROR: invalid nickname\r\n";
    if (args[1][0] != '#')
        return "ERROR: invalid channel\r\n";
    Channel *channel = findChannel(args[1]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (!channel->is_operator(user.get_fd()))
        return "ERROR: you're not operator\r\n";
    Client *target = findUser(args[0]);
    if (!target)
        return "ERROR: User not found\r\n";
    if (channel->plase_user_in_channel(target->get_fd()) != -1)
        return "ERROR: user already in channel\r\n";
    if (channel->is_invitedUser(target->get_fd()))
        return "ERROR: user already invited\r\n";
    channel->addInvitedUsers(target);
    std::string msg = ":" + user.get_nickname() + " INVITE " + target->get_nickname() + " " + channel->getName() + "\r\n";
    send(target->get_fd(), msg.c_str(), msg.size(), 0);
    // send(user.get_fd(), msg.c_str(), msg.size(), 0);
    return "";
}
//KICK #chat sara :reason
std::string Server::cmd_KICK(Client& user, const std::vector<std::string>& args)
{
    if (!user.getRegistered())
        return "ERROR: you have not registered\r\n";
    if (args.size() < 2)
        return "ERROR: need channel and nickname\r\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\r\n";
    if (args[1][0] == '#' || args[1][0] == ':')
        return "ERROR: invalid nickname\r\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (!channel->is_operator(user.get_fd()))
        return "ERROR: you're not operator\r\n";
    Client *target = findUser(args[1]);
    if (!target)
        return "ERROR: User not found\r\n";
    if (channel->plase_user_in_channel(target->get_fd()) == -1)
        return "ERROR: user not in channel\r\n";
    std::string msg = ":" + user.get_nickname() + " KICK " + channel->getName() + " " + target->get_nickname();
    // optional reason
    if (args.size() >= 3)
    {
        if (args[2][0] != ':')
            return "ERROR: invalid reason format\r\n";
        msg += " " + args[2];
    }
    msg += "\r\n";
    channel->broadcast(msg);
    if (channel->is_operator(target->get_fd()))
        channel->remove_operator(target->get_fd());//hna 5asni nzid ila mab9a 7ta operator f channel
    int pos = channel->plase_user_in_channel(target->get_fd());
    channel->removeUser(pos);

    if (channel->is_operator(target->get_fd()) && channel->sizeOperators() == 0)
    {
        Client *newOp = channel->getFirstUser();
        if (newOp)
            channel->addOperators(newOp);
    }
    
    return "";
}

std::string Server::modeInvite(Client& user, Channel *channel, const std::vector<std::string>& args)
{
    if (args[1] == "+i")
    {
        if (args.size() != 2)
            return "ERROR: too many parameters\r\n";
        channel->setInviteOnly(true);
        std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " +i\r\n";
        channel->broadcast(msg);
        return "";
    }
    if (args.size() != 2)
        return "ERROR: too many parameters\r\n";
    channel->setInviteOnly(false);
    std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " -i\r\n";
    channel->broadcast(msg);
    return "";
}

std::string Server::modeTopic(Client& user, Channel *channel, const std::vector<std::string>& args)
{
    if (args[1] == "+t")
    {
        if (args.size() != 2)
            return "ERROR: too many parameters\r\n";
        channel->setTopicRestricted(true);
        std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " +t\r\n";
        channel->broadcast(msg);
        return "";
    }
    if (args.size() != 2)
        return "ERROR: too many parameters\r\n";
    channel->setTopicRestricted(false);
    std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " -t\r\n";
    channel->broadcast(msg);
    return "";
}
std::string Server::modeKey(Client& user, Channel *channel, const std::vector<std::string>& args)
{
    if (args[1] == "+k")
    {
        if (args.size() < 3)
            return "ERROR: need key\r\n";
        if (args.size() > 3)
            return "ERROR: too many parameters\r\n";
        if (channel->is_hasKey())
            return "ERROR: key already set\r\n";
        channel->setKey(true, args[2]);
        std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " +k\r\n";
        channel->broadcast(msg);
        return "";
    }
    if (args.size() != 2)
        return "ERROR: too many parameters\r\n";
    if (!channel->is_hasKey())
        return "ERROR: no key set\r\n";
    channel->removeKey();
    std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " -k\r\n";
    channel->broadcast(msg);
    return "";
}
std::string Server::modeOperator(Client& user, Channel *channel, const std::vector<std::string>& args)
{
    if (args.size() < 3)
        return "ERROR: need nickname\r\n";
    if (args.size() > 3)
        return "ERROR: too many parameters\r\n";
    if (args[2][0] == '#' || args[2][0] == ':')
        return "ERROR: invalid nickname\r\n";
    Client *target = findUser(args[2]);
    if (!target)
        return "ERROR: User not found\r\n";
    if (channel->plase_user_in_channel(target->get_fd()) == -1)
        return "ERROR: user not in channel\r\n";
    if (args[1] == "+o")
    {
        if (channel->is_operator(target->get_fd()))
            return "ERROR: already operator\r\n";
        channel->addOperators(target);
        std::string msg = ":" + user.get_nickname() + " MODE "
               + channel->getName() + " +o "
               + target->get_nickname() + "\r\n";
        channel->broadcast(msg);
        return "";
    }
    if (!channel->is_operator(target->get_fd()))//
        return "ERROR: user is not operator\r\n";
    channel->remove_operator(target->get_fd());
    if (channel->sizeOperators() == 0)
    {
        Client *tmp = channel->getFirstUser();
        if (tmp)
            channel->addOperators(tmp);
    }
    std::string msg =":" + user.get_nickname() + " MODE "
       + channel->getName() + " -o "
       + target->get_nickname() + "\r\n";
    channel->broadcast(msg);
    return "";
}

std::string Server::modeLimit(Client& user, Channel *channel, const std::vector<std::string>& args)
{
    if (args[1] == "+l")
    {
        if (args.size() < 3)
            return "ERROR: need limit\r\n";
        if (args.size() > 3)
            return "ERROR: too many parameters\r\n";
        if (!isNumber(args[2]))
            return "ERROR: not number\r\n";
        size_t l = atoi(args[2].c_str());//size_t l = static_cast<size_t>(std::atoi(args[2].c_str()));
        if (l <= 0)
            return "ERROR: limit is low\r\n";
        channel->setLimit(l);
        channel->setHasLimit(true);
        std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " +l\r\n";
        channel->broadcast(msg);
        return "";
    }
    if (args.size() != 2)
        return "ERROR: too many parameters\r\n";
    if (!channel->getHasLimit())
        return "ERROR: no limit set\r\n";
    channel->setHasLimit(false);
    std::string msg = ":" + user.get_nickname() + " MODE " + channel->getName() + " -l\r\n";
    channel->broadcast(msg);
    return "";
}
std::string Server::cmd_MODE(Client& user, const std::vector<std::string>& args)
{
    if (!user.getRegistered())
        return "ERROR: you have not registered\r\n";
    if (args.size() < 2)
        return "ERROR: need channel and mode\r\n";

    if (args[0][0] != '#')
        return "ERROR: invalid channel\r\n";

    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";

    if (channel->plase_user_in_channel(user.get_fd()) == -1)
        return "ERROR: you're not in channel\r\n";

    if (!channel->is_operator(user.get_fd()))
        return "ERROR: you're not operator\r\n";

    if (args[1] == "+i" || args[1] == "-i")
        return modeInvite(user, channel, args);

    if (args[1] == "+t" || args[1] == "-t")
        return modeTopic(user, channel, args);

    if (args[1] == "+k" || args[1] == "-k")
        return modeKey(user, channel, args);
//
    if (args[1] == "+l" || args[1] == "-l")
        return modeLimit(user, channel, args);

    if (args[1] == "+o" || args[1] == "-o")
        return modeOperator(user, channel, args);

    return "ERROR: unknown mode\r\n";
}

std::string Server::handleCommand(Client& user, const std::string& msg)
{
    std::cout << "msg["<< msg << "]\n";
    Command cmd = parse(msg);

    std::cout << "cmd["<< cmd.name << "]\n";
    if (cmd.name.empty())
        return "";
    if (cmd.name == "NICK")
        return cmd_NICK(user, cmd.args);
    if (cmd.name == "USER")
        return cmd_USER(user, cmd.args);
    if (cmd.name == "PASS")
        return cmd_PASS(user, cmd.args);
    if (cmd.name == "JOIN")
        return cmd_JOIN(user, cmd.args);
    if (cmd.name == "PRIVMSG")
        return cmd_PRIVMSG(user, cmd.args);
    if (cmd.name == "TOPIC")
        return cmd_TOPIC(user, cmd.args);
    if (cmd.name == "INVITE")
        return cmd_INVITE(user, cmd.args);
    if (cmd.name == "KICK")
        return cmd_KICK(user, cmd.args);
    if (cmd.name == "MODE")
        return cmd_MODE(user, cmd.args);
    if (cmd.name == "CAP")
        return "";
    if (cmd.name == "WHO")
        return "";
    return "ERROR: unknown command\r\n";
}