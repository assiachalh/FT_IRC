#include "server.hpp"

bool Server::checkNickname(const std::string& nick)
{
    std::map<int, Client*>::iterator it = clients.begin();

    for (; it != clients.end(); ++it)
    {
        if (it->second->get_nickname() == nick)
            return false;
    }
    return true;
}
void Server::checkRegistration(Client& client)
{
    if (client.getRegistered())
        return;

    if (client.getAuthenticated()
        && !client.get_nickname().empty()
        && !client.get_username().empty())
    {
        client.setRegistered(true);
        std::string msg = ":ircserv 001 " + client.get_nickname() +
            " :Welcome to the IRC server\r\n";
        send(client.get_socket_fd(), msg.c_str(), msg.size(), 0);
    }
}
//USER user 0 * :Real Name
//USER <username> <hostname> <servername> :<realname>
std::string Server::cmd_USER(Client& user, const std::vector<std::string>& args)
{
    //  if (user.getRegistered())
        // return "ERROR: already registered\r\n";
    if (args.size() < 4)
        return "ERROR: need more params\r\n";
    // if (args[1] != "0")
    //     return "ERROR: invalid USER format\r\n";
    // if (args[2] != "*")
    //     return "ERROR: invalid USER format\r\n";

    if (!user.get_username().empty())
            return "ERROR: already username set\n";//
    user.set_username(args[0]);
    user.set_realname(args[3]);
    checkRegistration(user);//
    return "OK USER set\r\n";
}
std::string Server::cmd_PASS(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need password\r\n";
    if (user.getAuthenticated())
            return "ERROR: already authenticated\r\n";//
    if (args[0] == password)
    {
        user.setAuthenticated(true);
        checkRegistration(user);//

        return "Password accepted\r\n";
    }
    return "ERROR: invalid password\r\n";
}
//NICK #
//NICK :
//NICK @@@

std::string Server::cmd_NICK(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need nick\r\n";
    if (args.size() > 1)
    return "ERROR: too many parameters\r\n";
    // if (!isValidNickname(args[0]))
        // return "ERROR: invalid nickname\r\n";<----------------------------
    if (!checkNickname(args[0]))//
        return "ERROR: this nick is already in use, choose another nick\n";
    // if (args[0].empty())
    //     return "ERROR: NICK is empty"; kandan makayn lach 7it aslan la dart NICK ""
    
    user.set_nickname(args[0]);
    checkRegistration(user);//

    return "OK NICK set\r\n";
}
//JOIN #chat
//JOIN #chat key
std::string Server::cmd_JOIN(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need channel name\r\n";
    if (args[0][0] != '#')
        return "ERROR: channel must start with #\r\n";

    Channel *channel = findChannel(args[0]);
    if (!channel)
    {
        Channel *obj = new Channel(args[0], &user);
        channels.push_back(obj);
        return "CHANNEL CREATED & USER JOINED\r\n";
    }
    else
    {
        if (channel->is_hasKey())
        {
            if (args.size() < 2)
                return "Error: need key\r\n";
            if (args[1] != channel->getKey())
                return "ERROR: bad key\r\n";
        }
        if (channel->fullLimit())
            return "ERROR: channel is full\r\n";

        if (channel->plase_user_in_channel(user.get_socket_fd()) != -1)
            return "ERROR: already in channel\r\n";
        if (channel->is_inviteOnly())
        {
            if (!channel->is_invitedUser(user.get_socket_fd()))//
                return "ERROR: invite only channel\r\n";
            channel->remove_invitedUser(user.get_socket_fd());//
            channel->addUser(&user);
            //already user in this channel
            return "USER JOINED CHANNEL\r\n";

        }
        channel->addUser(&user);
        return "USER JOINED CHANNEL\r\n";//add ->>:hamza JOIN #chat and JOIN #a,#b,#c
    }
}
//PRIVMSG nick :hello
//PRIVMSG #chat :hello
//PRIVMSG <target> :<message>
std::string Server::cmd_PRIVMSG(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 2)
        return "ERROR: need target and message\r\n";

    if(args[1].empty())
         return "ERROR: No text to send\n";
    std::string message = ":" + user.get_nickname() + " PRIVMSG " + args[0] + " :" + args[1] + "\r\n";
    if (args[0][0] != '#')
    {
        Client *target = findUser(args[0]);
        if (!target)
            return "ERROR: User not found\r\n";
        send(target->get_socket_fd(), message.c_str(), message.size(), 0);
        // std::cout << message;
        return "Message sent to user\r\n";
    }
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    channel->sendMsg(user, message);
    return "Message sent to channel\r\n";
}
//TOPIC #chat
//TOPIC #chat :new topic
std::string Server::cmd_TOPIC(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 1)
        return "ERROR: need channel\r\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\r\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (channel->isTopicRestricted() && !channel->is_operator(user.get_socket_fd()) && args.size() > 1)
        return "Error: topic restricted\r\n";
    if (args.size() == 1)
    {
        if (channel->getTopic().empty())
            return "No topic is set\r\n";
        std::string msg = "topic: " + channel->getTopic() + "\r\n";
        return msg;
    }
    channel->setTopic(args[1]);
    std::string msg = ":" + user.get_nickname() + " TOPIC " + args[0] + " :" + args[1] + "\r\n";
    return msg;
}
//INVITE sara #chat
std::string Server::cmd_INVITE(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 2)
        return "ERROR: need target and message\r\n";//5asni nbadal had lmessage
    if (args[0][0] == '#')
        return "ERROR: invalid nickname\r\n";
    if (args[1][0] != '#')
        return "ERROR: invalid channel\r\n";
    Channel *channel = findChannel(args[1]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (!channel->is_operator(user.get_socket_fd()))
        return "ERROR: you're not operator\r\n";
    Client *target = findUser(args[0]);
    if (!target)
        return "ERROR: User not found\r\n";
    if (channel->plase_user_in_channel(target->get_socket_fd()) != -1)
        return "ERROR: user already in channel\r\n";
    if (channel->is_invitedUser(target->get_socket_fd()))
        return "ERROR: user already invited\r\n";
    channel->addInvitedUsers(target);
    return ":" + user.get_nickname() + " INVITE " + target->get_nickname() + " " + args[1] + "\r\n";
}
//KICK #chat sara
std::string Server::cmd_KICK(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 2)
        return "ERROR: need channel and nickname\r\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\r\n";
    if (args[1][0] == '#')
        return "ERROR: invalid nickname\r\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (!channel->is_operator(user.get_socket_fd()))
        return "ERROR: you're not operator\r\n";
    Client *target = findUser(args[1]);
    if (!target)
        return "ERROR: User not found\r\n";
    if (channel->plase_user_in_channel(target->get_socket_fd()) == -1)
        return "ERROR: user not in channel\r\n";
    if (user.get_socket_fd() == target->get_socket_fd())
        return "ERROR: cannot kick yourself\r\n";//
    if (channel->is_operator(target->get_socket_fd()))
        channel->remove_operator(target->get_socket_fd());//hna 5asni nzid ila mab9a 7ta operator f channel
    int pos = channel->plase_user_in_channel(target->get_socket_fd());
    channel->removeUser(pos);
    return ":" + user.get_nickname() + " KICK " + args[0] + " " + target->get_nickname() + "\r\n";// :user.get_nickname()
}
// MODE #chat +i
// MODE #chat -i
// MODE #chat +o sara
// MODE #chat -o sara
// MODE #chat +t
// MODE #chat +k secret
// MODE #chat +l 10

std::string Server::cmd_MODE(Client& user, const std::vector<std::string>& args)
{
    if (args.size() < 2)
        return "ERROR: need channel and mode\r\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\r\n";
    Channel *channel = findChannel(args[0]);
    if (!channel)
        return "ERROR: channel not found\r\n";
    if (channel->plase_user_in_channel(user.get_socket_fd()) == -1)
        return "ERROR: you're not in channel\r\n";
    if (!channel->is_operator(user.get_socket_fd()))
        return "ERROR: you're not operator\r\n";
    if (args[1] == "+i" && args.size() == 2)
    {
        channel->setInviteOnly(true);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +i\r\n";
    }
    else if (args[1] == "-i" && args.size() == 2)
    {
        channel->setInviteOnly(false);
        return ":" + user.get_nickname() + " MODE " + args[0] + " -i\r\n";
    }
    else if (args[1].size() == 2 && args[1][1] == 'o')
    {
        if (args.size() < 3)
            return "ERROR: need nickname\r\n";
        Client *target = findUser(args[2]);
        if (!target)
            return "ERROR: User not found\r\n";
        if (channel->plase_user_in_channel(target->get_socket_fd()) == -1)
            return "ERROR: user not in channel\r\n";
        if (args[1] == "+o")
        {
            if (channel->is_operator(target->get_socket_fd()))
                return "ERROR: already operator\r\n";
            channel->addOperators(target);
            return ":" + user.get_nickname() + " MODE "
                   + args[0] + " +o "
                   + target->get_nickname() + "\r\n";
        }
        else if (args[1] == "-o")
        {
            if (channel->sizeOperators() == 1 && target->get_socket_fd() == user.get_socket_fd())
                return "ERROR: last operator\r\n";
            if (!channel->is_operator(target->get_socket_fd()))
                return "ERROR: user is not operator\r\n";
            channel->remove_operator(target->get_socket_fd());
            //add in users
            return ":" + user.get_nickname() + " MODE "
               + args[0] + " -o "
               + target->get_nickname() + "\r\n";
        }
    }
    else if (args[1] == "+t" && args.size() == 2)
    {
        channel->setTopicRestricted(true);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +t\r\n";
    }
    else if (args[1] == "-t" && args.size() == 2)
    {
        channel->setTopicRestricted(false);
        return ":" + user.get_nickname() + " MODE " + args[0] + " -t\r\n";
    }
    else if (args[1] == "+k")
    {
        if (args.size() < 3)
            return "ERROR: need key\r\n";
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
            return "ERROR: need limit\r\n";
        size_t l = atoi(args[2].c_str());
        if (l <= 0)
            return "ERROR: limit is low\n";//
        channel->setLimit(l);
        channel->setHasLimit(true);
        return ":" + user.get_nickname() + " MODE " + args[0] + " +l\r\n";
    }
    else if (args[1] == "-l")
    {
        channel->setHasLimit(false);
        return ":" + user.get_nickname() + " MODE " + args[0] + " -l\r\n";
    }
    return "ERROR: unknown mode\r\n";
}

std::string Server::handleCommand(Client& user, const std::string& msg)
{
    Command cmd = parse(msg);

    if (cmd.name.empty())
        return "";//
    if (cmd.name == "NICK")
        return cmd_NICK(user, cmd.args);
    if (cmd.name == "USER")
        return cmd_USER(user, cmd.args);
    if (cmd.name == "PASS")
        return cmd_PASS(user, cmd.args);

    if (!user.getRegistered())
        return "ERROR: not registered\n";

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
    return "ERROR: unknown command\r\n";
}
Channel* Server::findChannel(const std::string& name)
{
    
    for (size_t i = 0; i < channels.size(); i++)
    {
        if (channels[i]->getName() == name)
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
        msg.erase(msg.size() - 1);
    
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
// makant2kadch mn outher arges ex :  //TOPIC #chat :new topic " ":new topic" --> "dfghjk""