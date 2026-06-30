#ifndef A_USER_HPP
#define A_USER_HPP
// #include "A_user.hpp"
#include <iostream>
#include <string>

class User {
public:
    int fd;//file descriptor
    std::string nick;
    std::string username;
    bool authenticated;
    User():authenticated(false){}
};
#endif
