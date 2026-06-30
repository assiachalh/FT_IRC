#ifndef A_PARSER_HPP
#define A_PARSER_HPP
// #include "A_parser.hpp"
#include <iostream>
#include <string>

struct Command {
    std::string name;
    std::vector<std::string> args;
};

Command parse(std::string msg);

///////////helper///////////

int plase_user_in_channel(Channel *ch, int fd);
int find_channel(std::vector<Channel *> &grp, std::string name);
User *find_user(std::vector<User*> &allUsers, const std::string &name);
bool is_invitedUser(Channel *ch, int fd);
void remove_invitedUser(Channel *ch, int fd);
bool is_operator(Channel *ch, int fd);
////////////////////////////
std::string handleCommand(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::string msg, std::string serverPass);
std::string cmd_NICK(User& user, std::vector<std::string> args);
std::string cmd_USER(User& user, std::vector<std::string> args);
std::string cmd_PASS(User& user, std::vector<std::string> args, std::string serverPass);
std::string cmd_JOIN(std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
std::string cmd_PRIVMSG(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
std::string cmd_TOPIC(std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
std::string cmd_INVITE(std::vector<User*> &allUsers, std::vector<Channel *> &grp, User& user, std::vector<std::string> args);
std::string cmd_MODE(std::vector<Channel *> &grp, User& user, std::vector<std::string> args);

#endif