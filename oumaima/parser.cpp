#include "server.hpp"

std::string Server::cmd_TOPIC(Client& user, const std::vector<std::string>& args)
{
    if (!user.getAuthenticated())
        return "ERROR: not authenticated\n";
    if (args.size() < 1)
        return "ERROR: need channel\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\n";
    if (channel->isTopicRestricted() && !channel->is_operator(user.get_socket_fd()) && args.size() > 1)
        return "Error: topic restricted\n";
    if (args.size() == 1)
    {
        if (channel->getTopic().empty())
            return "No topic is set\n";
        std::string msg = "topic: " + channel->getTopic() + "\n";
        return msg;
    }
    
    channel->setTopic(args[1]);
    std::string msg = ":" + user.get_nickname() + " TOPIC " + args[0] + " :" + args[1] + "\r\n";
    return msg;
}
//USER user 0 * :Real Name
std::string Server::cmd_USER(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 4)
        return "ERROR: need more params\n";
    user.set_username(args[0]);
    user.set_realname(args[3]);
    return "OK USER set\n";
}
std::string Server::cmd_PASS(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need password\n";
    if (args[0] == password)
    {
        user.setAuthenticated(true);
        return "Password accepted\n";
    }
    return "ERROR: invalid password\n";
}

std::string Server::cmd_NICK(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need nick\n";

    user.get_nickname() = args[0];
    return "OK NICK set\n";
}

std::string Server::cmd_JOIN(Client& user, const std::vector<std::string>& args)
{
    if (!user.getAuthenticated())
        return "ERROR: not authenticated\n";

    if (args.size() < 1)
        return "ERROR: need channel name\n";
    if (args[0][0] != '#')
        return "ERROR: channel must start with #\n";

    Channel *channel = findChannel(args[0]);
    if (!channel)
    {
        Channel *obj = new Channel(args[0], &user);
        channels.push_back(obj);
        return "CHANNEL CREATED & USER JOINED\n";
    }
    else
    {
        if (channel->is_hasKey())
        {
            if (args.size() < 2)
                return "Error: need key\n";
            if (args[1] != channel->getKey())
                return "ERROR: bad key\n";
        }
        if (channel->fullLimit())
            return "ERROR: channel is full\n";

        if (channel->plase_user_in_channel(user.get_socket_fd()) != -1)
            return "ERROR: already in channel\n";
        if (channel->is_inviteOnly())
        {
            if (!channel->is_invitedUser(user.get_socket_fd()))//
                return "ERROR: invite only channel\n";
            channel->remove_invitedUser(user.get_socket_fd());//
            channel->addUser(&user);
            return "USER JOINED CHANNEL\n";

        }
        channel->addUser(&user);
        return "USER JOINED CHANNEL\n";
    }
}

std::string Server::cmd_PRIVMSG(Client& user, const std::vector<std::string>& args)
{
    if (!user.getAuthenticated())
        return "ERROR: not authenticated\n";
    if (args.size() < 2)
        return "ERROR: need target and message\n";

    std::string message = ":" + user.get_nickname() + " PRIVMSG " + args[0] + " :" + args[1] + "\r\n";
    if (args[0][0] != '#')
    {
        Client *target = findUser(args[0]);
        if (!target)
            return "ERROR: User not found\n";
        send(target->get_socket_fd(), message.c_str(), message.size(), 0);
        std::cout << message;
        return "Message sent to user\n";
    }
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
    return "ERROR: you're not in channel\n";
    channel->sendMsg(user, message);
    return "Message sent to channel\n";
}

std::string Server::cmd_INVITE(Client& user, const std::vector<std::string>& args)
{
    if (!user.getAuthenticated())
        return "ERROR: not authenticated\n";
    if (args.size() < 2)
        return "ERROR: need target and message\n";
    if (args[0][0] == '#')
        return "ERROR: invalid nickname\n";
    if (args[1][0] != '#')
        return "ERROR: invalid channel\n";
    Channel *channel = findChannel(args[1]);
    if (!channel)
        return "ERROR: channel not found\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\n";
    if (!channel->is_operator(user.get_socket_fd()))
        return "ERROR: you're not operator\n";
    Client *target = findUser(args[0]);
    if (!target)
        return "ERROR: User not found\n";
    if (channel->plase_user_in_channel(target->get_socket_fd()) != -1)
        return "ERROR: user already in channel\n";
    if (channel->is_invitedUser(target->get_socket_fd()))
        return "ERROR: user already invited\n";
    channel->addInvitedUsers(target);
    return ":" + user.get_nickname() + " INVITE " + target->get_nickname() + " " + args[1] + "\r\n";
}

std::string Server::cmd_KICK(Client& user, const std::vector<std::string>& args)
{
    if (!user.getAuthenticated())
        return "ERROR: not authenticated\n";
    if (args.size() < 2)
        return "ERROR: need channel and nickname\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\n";
    if (args[1][0] == '#')
    return "ERROR: invalid nickname\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\n";
    if (!channel->is_operator(user.get_socket_fd()))
        return "ERROR: you're not operator\n";
    Client *target = findUser(args[1]);
    if (!target)
        return "ERROR: User not found\n";
    if (channel->plase_user_in_channel(target->get_socket_fd()) == -1)
        return "ERROR: user not in channel\n";
    if (user.get_socket_fd() == target->get_socket_fd())
        return "ERROR: cannot kick yourself\n";
    if (channel->is_operator(target->get_socket_fd()))
        channel->remove_operator(target->get_socket_fd());
    int pos = channel->plase_user_in_channel(target->get_socket_fd());
    channel->removeUser(pos);
    return ":" + user.get_nickname() + " KICK " + args[0] + " " + target->get_nickname() + "\r\n";// :user.get_nickname()
}

std::string Server::cmd_MODE(Client& user, const std::vector<std::string>& args)
{
    if (!user.getAuthenticated())
        return "ERROR: not authenticated\n";
    if (args.size() < 2)
        return "ERROR: need channel and mode\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\n";
    if (!channel->is_operator(user.get_socket_fd()))
        return "ERROR\n";
    if (args[1] == "+i")
    {
        channel->setInviteOnly(true);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +i\r\n";
    }
    else if (args[1] == "-i")
    {
        channel->setInviteOnly(false);
        return ":" + user.get_nickname() + " MODE " + args[0] + " -i\r\n";
    }
    else if (args[1].size() == 2 && args[1][1] == 'o')
    {
        if (args.size() < 3)
            return "ERROR: need nickname\n";
        Client *target = findUser(args[2]);
        if (!target)
            return "ERROR: User not found\n";
        if (channel->plase_user_in_channel(target->get_socket_fd()) == -1)
            return "ERROR: user not in channel\n";
        if (args[1] == "+o")
        {
            if (channel->is_operator(target->get_socket_fd()))
                return "ERROR: already operator\n";
            channel->addOperators(target);
            return ":" + user.get_nickname() + " MODE "
                   + args[0] + " +o "
                   + target->get_nickname() + "\r\n";
        }
        else if (args[1] == "-o")
        {
            if (channel->sizeOperators() == 1 && target->get_socket_fd() == user.get_socket_fd())
                return "ERROR: last operator\n";
            if (!channel->is_operator(target->get_socket_fd()))
                return "ERROR: user is not operator\n";
            channel->remove_operator(target->get_socket_fd());
            return ":" + user.get_nickname() + " MODE "
               + args[0] + " -o "
               + target->get_nickname() + "\r\n";
        }
    }
    else if (args[1] == "+t")
    {
        channel->setTopicRestricted(true);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +t\r\n";
    }
    else if (args[1] == "-t")
    {
        channel->setTopicRestricted(false);
        return ":" + user.get_nickname() + " MODE " + args[0] + " -t\r\n";
    }
    else if (args[1] == "+k")
    {
        if (args.size() < 3)
            return "ERROR: need key\n";
        channel->setKey(true, args[2]);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +k\r\n";
    }
    else if (args[1] == "-k")
    {
        channel->removeKey();
        return ":" + user.get_nickname() + " MODE " + args[0] + " -k\r\n";
    }
    else if (args[1] == "+l")
    {
        if (args.size() < 3)
            return "ERROR: need limit\n";
        channel->setLimit(atoi(args[2].c_str()));
        channel->setHasLimit(true);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +l\r\n";
    }
    else if (args[1] == "-l")
    {
        channel->setHasLimit(false);
        return ":" + user.get_nickname() + " MODE " + args[0] + " -l\r\n";
    }
    return "ERROR: unknown mode\n";
}

std::string Server::handleCommand(Client& user, const std::string& msg)
{
    Command cmd = parse(msg);

    if (cmd.name == "NICK")
        return cmd_NICK(user, cmd.args);

    if (cmd.name == "JOIN")
        return cmd_JOIN(user, cmd.args);

    if (cmd.name == "PRIVMSG")
        return cmd_PRIVMSG(user, cmd.args);
    if (cmd.name == "USER")
        return cmd_USER(user, cmd.args);
    if (cmd.name == "PASS")
        return cmd_PASS(user, cmd.args);
    if (cmd.name == "TOPIC")
        return cmd_TOPIC(user, cmd.args);
    if (cmd.name == "INVITE")
        return cmd_INVITE(user, cmd.args);
    if (cmd.name == "KICK")
        return cmd_KICK(user, cmd.args);
    if (cmd.name == "MODE")
        return cmd_MODE(user, cmd.args);
    return "ERROR: unknown command\n";
}
Channel* Server::findChannel(const std::string& name)
{
    
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i]->setName() == name)
            return channels[i];
    }
    return NULL;
}

Client *Server::findUser(const std::string& name)
{
    std::map<int, Client *>::iterator it = clients.begin();
    for (; it != clients.end(); it++)
    {
        if (it->second->get_nickname() == name)
            return it->second;
    }
    return NULL;
}

Command parse(std::string msg)
{
    while (!msg.empty() && (msg[msg.size() - 1] == '\r'
        || msg[msg.size() - 1] == '\n'))
        msg.erase(msg.size() - 1);;
    
    Command cmd;
    std::istringstream ss(msg);

    ss >> cmd.name;

    std::string word;
    while (ss >> word)
    {
        if (!word.empty() && word[0] == ':')
        {
            word.erase(word.begin());
            std::string rest;
            std::getline(ss, rest);
            word += rest;
            cmd.args.push_back(word);
            break;
        }
        cmd.args.push_back(word);
    }
    return cmd;
}