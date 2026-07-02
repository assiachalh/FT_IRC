class Server
{
private:
    std::vector<User*> allusers;
    std::vector<Channel*> channels;

    std::string cmd_NICK(User& user, std::vector<std::string> args);
    std::string cmd_USER(User& user, std::vector<std::string> args);
    std::string cmd_PASS(User& user, std::vector<std::string> args, std::string serverPass);
    std::string cmd_JOIN(std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
    std::string cmd_PRIVMSG(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
    std::string cmd_TOPIC(std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
    std::string cmd_INVITE(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
    std::string cmd_MODE(std::vector<Channel *> &grp, User& user, std::vector<std::string> args);



    std::string cmd_PASS(User&, const std::vector<std::string>&);
    std::string cmd_NICK(User&, const std::vector<std::string>&);
    std::string cmd_USER(User&, const std::vector<std::string>&);
    std::string cmd_JOIN(User&, const std::vector<std::string>&);
    std::string cmd_PRIVMSG(User&, const std::vector<std::string>&);
    std::string cmd_TOPIC(User&, const std::vector<std::string>&);
    std::string cmd_INVITE(User&, const std::vector<std::string>&);
    std::string cmd_KICK(User&, const std::vector<std::string>&);
    std::string cmd_MODE(User&, const std::vector<std::string>&);

    Channel* findChannel(const std::string&);
    User* findUser(const std::string&);

public:
    std::string execute(User& user, const std::string& msg);

};
