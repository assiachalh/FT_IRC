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
	{
		fd_set readfds;
		FD_ZERO(&readfds);
		FD_SET(server_fd, &readfds);
		int max_fd = server_fd;

		for (std::map<int, Client*>::iterator it = clients.begin();
				it != clients.end(); ++it)
		{
			int client_fd = it->first;
			FD_SET(client_fd, &readfds);
			if (client_fd > max_fd)
				max_fd = client_fd;
		}

		int activity = select(max_fd + 1, &readfds, NULL, NULL, NULL);
		if (activity < 0)
			throw std::runtime_error("Select error");

		if (FD_ISSET(server_fd, &readfds))
			accept_client();

		std::vector<int> ready_clients;
		for (std::map<int, Client*>::iterator it = clients.begin();
				it != clients.end(); ++it)
		{
			int client_fd = it->first;
			if (FD_ISSET(client_fd, &readfds))
				ready_clients.push_back(client_fd);
		}

		for (std::vector<int>::iterator it = ready_clients.begin();
				it != ready_clients.end(); ++it)
		{
			receive_data(*it);
		}
	}
}

void Server::create_socket()
{
	int	serverSocket;

	serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (serverSocket == -1)
		throw std::runtime_error("Failed to create socket");
	server_fd = serverSocket;
	memset(&serverAddress, 0, sizeof(serverAddress));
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
    sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);
    int clientSocket = accept(server_fd, (sockaddr *)&clientAddr,
        &clientLen);

    if (clientSocket == -1)
        throw std::runtime_error("Failed to accept client");

    std::string ip = inet_ntoa(clientAddr.sin_addr);
    Client *client = new Client(clientSocket, ip);
    clients[clientSocket] = client;
    std::cout << "New client connected: " << ip << " (fd = " 
	<< clientSocket << ")" << std::endl;
}

void Server::receive_data(int client_fd)
{
    char buffer[1024];
    ssize_t bytesRead = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

    if (bytesRead == -1)
	{
		disconnect_client(client_fd);
		return;
	}
    if (bytesRead == 0)
    {
        std::cout << "Client disconnected." << std::endl;
        disconnect_client(client_fd);
        return;
    }
    buffer[bytesRead] = '\0';
    std::map<int, Client*>::iterator it = clients.find(client_fd);

    if (it != clients.end())
    {
        it->second->append_to_buffer(buffer);
        std::cout << "Received from client " << client_fd << ": " 
		<< buffer << std::endl;
    }
}

void Server::sendToClient(int client_fd, const std::string &msg)
{
    if (send(client_fd, msg.c_str(), msg.size(), 0) == -1)
        throw std::runtime_error("Failed to send data to client");
}

void Server::disconnect_client(int client_fd)
{
	std::map<int, Client*>::iterator it = clients.find(client_fd);

	if (it != clients.end())
	{
		removeClientFromChannels(client_fd);
		delete it->second;
    	clients.erase(it);
	}
	close(client_fd);
	 std::cout << "Client " << client_fd << " disconnected." << std::endl;
}

void Server::removeClientFromChannels(int client_fd)
{
	for (std::vector<Channel *>::iterator channelIt = channels.begin();
		 channelIt != channels.end(); ++channelIt)
	{
		Channel *channel = *channelIt;
		int userIndex = channel->plase_user_in_channel(client_fd);
		if (userIndex != -1)
			channel->removeUser(userIndex);
		if (channel->is_operator(client_fd))
			channel->remove_operator(client_fd);
		if (channel->is_invitedUser(client_fd))
			channel->remove_invitedUser(client_fd);
	}
}
