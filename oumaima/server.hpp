#pragma once


#include "client.hpp"
#include "A_Channel.hpp"
#include <cstring>
#include <iostream>
#include <map>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h> // inet_ntoa()

#include <sstream>
#include <cstdlib>
#include <poll.h>
#include <fcntl.h>
#include <cstdio>


struct Command {
    std::string name;
    std::vector<std::string> args;
};

class Server
{
  private:
	
	int server_fd;
	sockaddr_in serverAddress;
	int port;
	std::string password;//
	std::map<int, Client *> clients;//
	std::vector<pollfd> poll_fds;
	std::vector<Channel*> channels;//

 ///////////////////////////////////////////////////////

	std::string modeInvite(Client& user, Channel* channel, const std::vector<std::string>& args);
	std::string modeTopic(Client& user, Channel* channel, const std::vector<std::string>& args);
	std::string modeKey(Client& user, Channel* channel, const std::vector<std::string>& args);
	std::string modeLimit(Client& user, Channel* channel, const std::vector<std::string>& args);
	std::string modeOperator(Client& user, Channel* channel, const std::vector<std::string>& args);

	std::string cmd_PASS(Client& user, const std::vector<std::string>& args);//
    std::string cmd_NICK(Client& user, const std::vector<std::string>& args);//
    std::string cmd_USER(Client& user, const std::vector<std::string>& args);//
    std::string cmd_JOIN(Client& user, const std::vector<std::string>& args);//
    std::string cmd_PRIVMSG(Client& user, const std::vector<std::string>& args);//
    std::string cmd_TOPIC(Client& user, const std::vector<std::string>& args);//
    std::string cmd_INVITE(Client& user, const std::vector<std::string>& args);//
    std::string cmd_KICK(Client& user, const std::vector<std::string>& args);//
    std::string cmd_MODE(Client& user, const std::vector<std::string>& args);//
	Channel* findChannel(const std::string& name);//
    Client* findUser(const std::string& name);//
	void removeClientFromChannels(int client_fd);
	
  public:
	Server();
	Server(int port, const std::string &password);
    ~Server();
	void run();
	void create_socket();
    void setsockpt(); // restart server belama tesssana
	void bind_socket();
	void listen_socket();
	void accept_client();
	void receive_data(int client_fd);
	void disconnect_client(int client_fd);
    void sendToClient(int client_fd, const std::string &msg);
	void setNonBlocking(int fd);
	std::string handleCommand(Client& user, const std::string& msg);//
	void checkRegistration(Client& user);
	bool checkNickname(const std::string& nick);
	bool isValidNickname(const std::string& nick);
};
bool checkWatespaces(const std::string& str);
bool isNumber(const std::string& num);
Command parse(std::string msg);