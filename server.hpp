#pragma once

#include "client.hpp"
#include <cstring>
#include <iostream>
#include <map>
#include <netinet/in.h>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

class Server
{
  private:
	int server_fd;
	sockaddr_in serverAddress;
	int port;
	std::string password;
	int listen_fd;
	std::map<int, Client *> clients;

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
    void sendToClient(int client_fd, const std::string& msg);
};
