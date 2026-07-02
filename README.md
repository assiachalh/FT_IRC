class Server
{
private:
    //std::string serverPass = "hello42";
    std::vector<User*> allusers;
    std::vector<Channel*> channels;

    std::string cmd_PASS(User& user, const std::vector<std::string>& args);
    std::string cmd_NICK(User& user, const std::vector<std::string>& args);
    std::string cmd_USER(User& user, const std::vector<std::string>& args);
    std::string cmd_JOIN(User& user, const std::vector<std::string>& args);
    std::string cmd_PRIVMSG(User& user, const std::vector<std::string>& args);
    std::string cmd_TOPIC(User& user, const std::vector<std::string>& args);
    std::string cmd_INVITE(User& user, const std::vector<std::string>& args);
    std::string cmd_KICK(User& user, const std::vector<std::string>& args);
    std::string cmd_MODE(User& user, const std::vector<std::string>& args);

    // Channel* findChannel(const std::string&);
    // User* findUser(const std::string&);

public:
    std::string handleCommand(User& user, const std::string& msg);

};
