#include "server.hpp"

Server::Server()
{
	server_fd = -1;
	port = 0;
	password = "";
	listen_fd = -1;
}

Server::Server(int port, const std::string &password) : server_fd(-1),
	serverAddress(), port(port), password(password), listen_fd(-1)
{
	create_socket();
	setsockpt();
	bind_socket();
	listen_socket();
}

Server::~Server()
{
    if (server_fd != -1)
        close(server_fd);

    for (std::map<int, Client*>::iterator it = clients.begin();
         it != clients.end(); ++it)
    {
        delete it->second;
    }

    clients.clear();
}

void Server::run()
{
	std::cout << "Server is running on port " << port << std::endl;
	while (true)
		accept_client();
}

void Server::create_socket()
{
	int	serverSocket;

	serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (serverSocket == -1)
		throw std::runtime_error("Failed to create socket");
	server_fd = serverSocket;
	serverAddress = sockaddr_in();
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(port);
	serverAddress.sin_addr.s_addr = INADDR_ANY;
}

void Server::setsockpt()
{
	int opt = 1;

	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
		throw std::runtime_error("Failed to set socket options");
}


void Server::bind_socket()
{
	int	socketBind;

	socketBind = bind(server_fd, (struct sockaddr *)&serverAddress,
			sizeof(serverAddress));
	if (socketBind == -1)
		throw std::runtime_error("Failed to bind socket");
}

void Server::listen_socket()
{
	int	socketListen;

	socketListen = listen(server_fd, 10);
	if (socketListen == -1)
		throw std::runtime_error("Failed to listen on socket");
}

void Server::accept_client()
{
	int	clientSocket;

	clientSocket = accept(server_fd, 0, 0);
	if (clientSocket == -1)
		throw std::runtime_error("Failed to accept client");
}

void Server::receive_data(int client_fd)
{
	char	buffer[1024];
	ssize_t	bytesRead;

	bytesRead = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
	if (bytesRead == -1)
		throw std::runtime_error("Failed to receive data from client");
	buffer[bytesRead] = '\0';
	std::cout << "Received data from client: " << buffer << std::endl;
}

void Server::sendToClient(int client_fd,const std::string& msg)
{
    send(client_fd,msg.c_str(),msg.size(),0);
}

void Server::disconnect_client(int client_fd)
{
	std::map<int, Client*>::iterator it = clients.find(client_fd);
	if (it != clients.end())
	{
		delete it->second;
    	clients.erase(it);
	}
	close(client_fd);
}
