#include "ft_irc.hpp"

Command parse(std::string msg)
{
    while (!msg.empty() && (msg.back() == '\r'
        || msg.back() == '\n'))
        msg.pop_back();
    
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
/*std::transform(
    cmd.name.begin(),
    cmd.name.end(),
    cmd.name.begin(),
    ::toupper
);*/

int find_channel(std::vector<Channel *> &grp, std::string name)
{
    for (size_t i = 0; i < grp.size(); i++)
    {
        if (grp[i]->name == name)
            return i;
    }
    return -1;
}

User *find_user(std::vector<User*> &allUsers, const std::string &name)
{
    for (size_t i = 0; i < allUsers.size(); i++)
    {
        if (allUsers[i]->nick == name)
            return allUsers[i];
        // or grp[index]->users[i]->fd != user.fd
    }
    return NULL;
}
std::string cmd_TOPIC(std::vector<Channel *> &grp, User& user, std::vector<std::string> args)
{
    if (!user.authenticated)
        return "ERROR: not authenticated\n";
    // topic #chat
    // topic #chat message 
    if (args.size() < 1)
        return "ERROR: need channel\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\n";
    int index = find_channel(grp, args[0]);
    if (index == -1)
        return "ERROR: channel not found\n";
    // show topic
    if (grp[index]->topicRestricted && !is_operator(grp[index], user.fd) && args.size() > 1)
        return "Error: topic restricted\n";
    if (args.size() == 1)
    {
        if (grp[index]->topic.empty())
            return "No topic is set\n";
        std::string msg = "topic: " + grp[index]->topic + "\n";//:server TOPIC #chat :hello
        return msg;
    }
    
    grp[index]->topic = args[1];
    std::string msg = ":" + user.nick + " TOPIC " + args[0] + " :" + args[1] + "\r\n";
    return msg;
}
/*operator    INVITE sara #chat  
operator كيعيط لuser يدخل channel

restrictions

consistent*/


std::string cmd_USER(User& user, std::vector<std::string> args)
{
    if (args.size() < 4)
        return "ERROR: need more params\n";

    user.username = args[0];
    return "OK USER set\n";
}
std::string cmd_PASS(User& user, std::vector<std::string> args, std::string serverPass)
{
    if (args.size() < 1)
        return "ERROR: need password\n";
    if (args[0] != serverPass)
        return "ERROR: invalid password\n";
    user.authenticated = true;
    return "Password accepted\n";
}

std::string cmd_NICK(User& user, std::vector<std::string> args)
{
    if (args.size() < 1)
        return "ERROR: need nick\n";

    user.nick = args[0];
    return "OK NICK set\n";
}
  //"إلا ما دارش PASS" → "ما يقدرش يدير JOIN"
    // std::cout << user.nick << "\n";
std::string cmd_JOIN(std::vector<Channel *> &grp, User& user, std::vector<std::string> args)
{
    /********* CHECK PASS *********/
    if (!user.authenticated)
        return "ERROR: not authenticated\n";

    if (args.size() < 1)
        return "ERROR: need channel name\n";
    if (args[0][0] != '#')
        return "ERROR: channel must start with #\n";

    int index = find_channel(grp, args[0]);
    if  (index == -1)
    {
        Channel *obj = new Channel();
        obj->name = args[0];
        obj->users.push_back(&user);
        /********* OPERAOR *********/
        obj->operators.push_back(&user);

        grp.push_back(obj);
        return "CHANNEL CREATED & USER JOINED\n";
    }
    else
    {
        if (grp[index]->hasKey)
        {
            if (args.size() < 2)
                return "Error: need key\n";
            if (args[1] != grp[index]->key)
                return "ERROR: bad key\n";
        }
        if ((grp[index]->hasLimit) 
            && (grp[index]->users.size() >= grp[index]->limit))
            return "ERROR: channel is full\n";

        if (plase_user_in_channel(grp[index], user.fd) != -1)
            return "ERROR: already in channel\n";
        /********* INVITE ONLY CHANNEL *********/
        if (grp[index]->inviteOnly)
        {
            if (!is_invitedUser(grp[index], user.fd))
                return "ERROR: invite only channel\n";

            remove_invitedUser(grp[index], user.fd);
            /********* JOIN *********/
            grp[index]->users.push_back(&user);
            return "USER JOINED CHANNEL\n";

        }
        /********* JOIN *********/
        grp[index]->users.push_back(&user);
        return "USER JOINED CHANNEL\n";
    }
}


// if (channel->inviteOnly) is_invitedUser(...) msg : ERROR: invite only channel
std::string cmd_PRIVMSG(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args)
{
    if (!user.authenticated)
        return "ERROR: not authenticated\n";
    // privmsg nickname message
    if (args.size() < 2)
        return "ERROR: need target and message\n";

    std::string message = ":" + user.nick + " PRIVMSG " + args[0] + " :" + args[1] + "\r\n";
    
    //irssi / netcat//:hamza PRIVMSG sara :hello world <-- format IRC
    if (args[0][0] != '#')
    {
        User *target = find_user(allUsers, args[0]);
        if (!target)
            return "ERROR: User not found\n";
        send(target->fd, message.c_str(), message.size(), 0);
        std::cout << message; //// delete
        return "Message sent to user\n";
    }
    int index = find_channel(grp, args[0]);
    if (index == -1)
        return "ERROR: channel not found\n";
    if (plase_user_in_channel(grp[index], user.fd) == -1)
    return "ERROR: you're not in channel\n";
    for (size_t i = 0; i < grp[index]->users.size(); i++)
    {
        if (grp[index]->users[i]->nick != user.nick)// bach message mayt3awdch ytsift l user li sift l message
            send(grp[index]->users[i]->fd, message.c_str(), message.size(), 0);
    }
    std::cout << message;
    return "Message sent to channel\n"; // :user.nick PRIVMSG #chat : hello all
}
bool is_invitedUser(Channel *ch, int fd)
{
    for (size_t i = 0; i < ch->invitedUsers.size(); i++)
    {
        if (ch->invitedUsers[i]->fd == fd)
            return true;
    }
    return false;
}
void remove_invitedUser(Channel *ch, int fd)
{
    for (size_t i = 0; i < ch->invitedUsers.size(); i++)
    {
        if (ch->invitedUsers[i]->fd == fd)
        {
            ch->invitedUsers.erase(ch->invitedUsers.begin() + i);
            return ;
        }
    }
    
}
void remove_operator(Channel *ch, int fd)
{
    for (size_t i = 0; i < ch->operators.size(); i++)
    {
        if (ch->operators[i]->fd == fd)
        {
            ch->operators.erase(ch->operators.begin() + i);
            return;
        }
    }
}
/*auth check
args check
channel check
user existence
already in channel
already invited*/
std::string cmd_INVITE(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args)
{
    if (!user.authenticated)
        return "ERROR: not authenticated\n";
    //nickname(0) #channel(1)
    if (args.size() < 2)
        return "ERROR: need target and message\n";

    if (args[0][0] == '#')
    return "ERROR: invalid nickname\n";

    if (args[1][0] != '#')
        return "ERROR: invalid channel\n";

    int index = find_channel(grp, args[1]);
    if (index == -1)
        return "ERROR: channel not found\n";

    /********* CHECK WACH USER KAYN F CHANNEL *********/
    if (plase_user_in_channel(grp[index], user.fd) == -1)
        return "ERROR: you're not in channel\n";

    /********* OPERATOR *********/
    if (!is_operator(grp[index], user.fd))
        return "ERROR: you're not operator\n";

    User *target = find_user(allUsers, args[0]);
    if (!target)
        return "ERROR: User not found\n";
    if (plase_user_in_channel(grp[index], target->fd) != -1)
        return "ERROR: user already in channel\n";
    if (is_invitedUser(grp[index], target->fd))
        return "ERROR: user already invited\n";

    grp[index]->invitedUsers.push_back(target);
    return ":" + user.nick + " INVITE " + target->nick + " " + args[1] + "\r\n";
}

int plase_user_in_channel(Channel *ch, int fd)
{
    for (size_t i = 0; i < ch->users.size(); i++)
    {
        if (ch->users[i]->fd == fd)
            return i;
    }
    return -1;
}
std::string cmd_KICK(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args)
{
    //KICK #chat sara
    if (!user.authenticated)
        return "ERROR: not authenticated\n";
    
    if (args.size() < 2)                                                //args.size() >= 2**
        return "ERROR: need channel and nickname\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\n";
    if (args[1][0] == '#')
    return "ERROR: invalid nickname\n";
    int index = find_channel(grp, args[0]);
    if (index == -1)
        return "ERROR: channel not found\n";
    /********* CHECK WACH USER KAYN F CHANNEL *********/
    if (plase_user_in_channel(grp[index], user.fd) == -1)
        return "ERROR: you're not in channel\n";

    /********* OPERATOR *********/
    if (!is_operator(grp[index], user.fd))
        return "ERROR: you're not operator\n";
    
    User *target = find_user(allUsers, args[1]);
    if (!target)
        return "ERROR: User not found\n";
    if (plase_user_in_channel(grp[index], target->fd) == -1)
        return "ERROR: user not in channel\n";
    /********* MAN3 OPERATOR Y KICK RASO *********/
    if (user.fd == target->fd)
        return "ERROR: cannot kick yourself\n";
    
    if (is_operator(grp[index], target->fd))
        remove_operator(grp[index], target->fd);

    int pos = plase_user_in_channel(grp[index], target->fd);
    grp[index]->users.erase(grp[index]->users.begin() + pos);
    
    return ":" + user.nick + " KICK " + args[0] + " " + target->nick + "\r\n";// :user.nick
}

std::string cmd_MODE(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args)
{
    //MODE #chat +i
    if (!user.authenticated)
        return "ERROR: not authenticated\n";
    if (args.size() < 2)
        return "ERROR: need channel and mode\n";
    if (args[0][0] != '#')
        return "ERROR: invalid channel\n";
    int index = find_channel(grp, args[0]);
    if (index == -1)
        return "ERROR: channel not found\n";
    if (!is_operator(grp[index], user.fd))
        return "ERROR\n";
    if (args[1] == "+i")                    /*mode i*/
    {
        grp[index]->inviteOnly = true;
        return ":" + user.nick + " MODE " + args[0] + " +i\r\n";
    }
    else if (args[1] == "-i")
    {
        grp[index]->inviteOnly = false;
        return ":" + user.nick + " MODE " + args[0] + " -i\r\n";
    }
    else if (args[1].size() == 2 && args[1][1] == 'o')                    /*mode o*/
    {
        if (args.size() < 3)
            return "ERROR: need nickname\n";

        User *target = find_user(allUsers, args[2]);

        if (!target)
            return "ERROR: User not found\n";

        if (plase_user_in_channel(grp[index], target->fd) == -1)
            return "ERROR: user not in channel\n";
        
        if (args[1] == "+o")
        {
            if (is_operator(grp[index], target->fd))
                return "ERROR: already operator\n";

            grp[index]->operators.push_back(target);

            return ":" + user.nick + " MODE "
                   + args[0] + " +o "
                   + target->nick + "\r\n";
        }
        else if (args[1] == "-o")
        {
            if (grp[index]->operators.size() == 1 && target->fd == user.fd)
                return "ERROR: last operator\n";

            if (!is_operator(grp[index], target->fd))
                return "ERROR: user is not operator\n";

            remove_operator(grp[index], target->fd);

            return ":" + user.nick + " MODE "
               + args[0] + " -o "
               + target->nick + "\r\n";
        }
    }
    else if (args[1] == "+t")                    /*mode t*/
    {
        grp[index]->topicRestricted = true;
        return ":" + user.nick + " MODE " + args[0] + " +t\r\n";
    }
    else if (args[1] == "-t")
    {
        grp[index]->topicRestricted = false;
        return ":" + user.nick + " MODE " + args[0] + " -t\r\n";
    }
    else if (args[1] == "+k")
    {
        if (args.size() < 3)
            return "ERROR: need key\n";
        grp[index]->hasKey = true;
        grp[index]->key = args[2];
        return ":" + user.nick + " MODE " + args[0] + " +k\r\n";
    }
    else if (args[1] == "-k")
    {
        grp[index]->hasKey = false;
        grp[index]->key.clear();
        return ":" + user.nick + " MODE " + args[0] + " -k\r\n";
    }
    else if (args[1] == "+l")        //limit users.
    {
        if (args.size() < 3)
            return "ERROR: need limit\n";
        grp[index]->limit = atoi(args[2].c_str());
        if (grp[index]->limit <= 0)
            return "ERROR: invalid limit\n";
        grp[index]->hasLimit = true;
        return ":" + user.nick + " MODE " + args[0] + " +l\r\n";
    }
    else if (args[1] == "-l")
    {
        grp[index]->hasLimit = false;
        return ":" + user.nick + " MODE " + args[0] + " -l\r\n";
    }
    return "ERROR: unknown mode\n";
}

/*MODE <nickname> <flags> (user) 
MODE <channel> <flags> [<args>] --->  MODE #chat +i */

bool is_operator(Channel *ch, int fd)
{
    for (size_t i = 0; i < ch->operators.size(); i++)
    {
        if (ch->operators[i]->fd == fd)
            return true;
    }
    return false;
}

std::string handleCommand(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::string msg, std::string serverPass)
{
    Command cmd = parse(msg);

    if (cmd.name == "NICK")
        return cmd_NICK(user, cmd.args);

    if (cmd.name == "JOIN")
        return cmd_JOIN(grp, user, cmd.args);

    if (cmd.name == "PRIVMSG")
        return cmd_PRIVMSG(allUsers, grp, user, cmd.args);
    if (cmd.name == "USER")
        return cmd_USER(user, cmd.args);
    if (cmd.name == "PASS")
        return cmd_PASS(user, cmd.args, serverPass);
    if (cmd.name == "TOPIC")
        return cmd_TOPIC(grp, user, cmd.args);
    if (cmd.name == "INVITE")
        return cmd_INVITE(allUsers, grp, user, cmd.args);
    if (cmd.name == "KICK")
        return cmd_KICK(allUsers, grp, user, cmd.args);
    if (cmd.name == "MODE")
        return cmd_MODE(allUsers, grp, user, cmd.args);
    return "ERROR: unknown command\n";
}
/*
authenticated
↓
channel valid
↓
user kayn f channel
↓
operator
↓
target kayn
↓
target kayn f channel
↓
ma ykickich raso
↓
remove operator (ila kan)
↓
remove user


PASS hello42
NICK hamza
USER hamza_user
JOIN #chat
TOPIC #chat :welcome everyone
PRIVMSG #chat :hello all
INVITE sara #chat
KICK #chat sara
MODE #chat +i
MODE #chat +o sara
*/