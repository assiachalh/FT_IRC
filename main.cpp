#include "ft_irc.hpp"

int main(){ 
    std::vector<User*> allUsers;
    User hamza;
    User sara;
    User salma;
    hamza.fd = 1;
    sara.fd = 2;
    sara.fd = 3;
    allUsers.push_back(&hamza);
    allUsers.push_back(&sara);
    allUsers.push_back(&salma);
    std::string serverPass = "hello42";
    std::vector<Channel *> grp;
    std::vector<std::string> tests;
    std::cout << "*************NICK*************\n";
    std::cout << handleCommand(allUsers, grp, hamza, "NICK hamza", serverPass);//NICK
    std::cout << "*************PASS*************\n";
    std::cout << handleCommand(allUsers, grp, hamza, "PASS hello42", serverPass);//PASS
    std::cout << "*************JOIN*************\n";
    std::cout << handleCommand(allUsers, grp, hamza, "JOIN #chat", serverPass);//JOIN
    std::cout << handleCommand(allUsers, grp, hamza, "JOIN #chat", serverPass);
    std::cout << "*************NICK*************\n";
    std::cout << handleCommand(allUsers, grp, sara, "NICK sara", serverPass);
    std::cout << "*************PASS*************\n";
    std::cout << handleCommand(allUsers, grp, sara, "PASS hello42", serverPass);
    std::cout << handleCommand(allUsers, grp, sara, "JOIN #chat1", serverPass);//JOIN
    std::cout << handleCommand(allUsers, grp,hamza,"MODE #chat +i", serverPass);
    std::cout << "*************INVITE*************\n";
    std::cout << handleCommand(allUsers, grp, hamza,"INVITE sara #chat", serverPass);// INVITE
    std::cout << "*************TEST INVITONLY*************\n";
    std::cout << handleCommand(allUsers, grp, sara,"JOIN #chat", serverPass);
    std::cout << "*************USER*************\n";
    std::cout << handleCommand(allUsers, grp, hamza, "USER hamza_user", serverPass);//USER
    std::cout << "*************PRIVMSG*************\n";
    std::cout << handleCommand(allUsers, grp, hamza, "PRIVMSG sara hello sara", serverPass);//PRIVMSG
    std::cout << handleCommand(allUsers, grp, hamza, "PRIVMSG #chat hello sara", serverPass);
    std::cout << "*************TOPIC*************\n";
    std::cout << handleCommand(allUsers, grp, hamza, "TOPIC #chat welcome everyone", serverPass);//TOPIC
    std::cout << handleCommand(allUsers, grp, sara, "TOPIC #chat", serverPass);
    //////////////
    std::cout << handleCommand(allUsers, grp, salma, "NICK salma", serverPass);
    std::cout << handleCommand(allUsers, grp, salma, "PASS hello42", serverPass);
    std::cout << handleCommand(allUsers, grp, salma,"JOIN #chat", serverPass);

}