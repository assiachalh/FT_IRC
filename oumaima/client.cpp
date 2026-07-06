#include "client.hpp"
#include <unistd.h> // for close()

Client::Client() : socket_fd(-1), is_connected(false), is_authenticated(false), is_registered(false)
{
}

Client::Client(int fd, const std::string &ip) : socket_fd(fd), ip_address(ip),
	is_connected(true), is_authenticated(false), is_registered(false)
{
}

Client::Client(const std::string &ip, const std::string &nick,
	const std::string &user, const std::string &real) : socket_fd(-1),
	ip_address(ip), nickname(nick), username(user), realname(real),
	is_connected(false), is_authenticated(false), is_registered(false)
{
}

Client::~Client()
{
	if (socket_fd != -1)
	{
		// Close the socket connection
		// close(socket_fd);
		close(socket_fd);
        socket_fd = -1;

		is_connected = false;
		is_authenticated = false;
		is_registered = false;
	}
}
// getters
int Client::get_socket_fd() const
{
	return (socket_fd);
}

std::string Client::get_ip_address() const
{
	return (ip_address);
}

std::string Client::get_nickname() const
{
	return (nickname);
}

std::string Client::get_username() const
{
	return (username);
}

std::string Client::get_realname() const
{
	return (realname);
}

std::string Client::getPrefix() const
{
	return (":" + nickname + "!" + username + "@" + ip_address);
}

const std::string& Client::getBuffer() const
{
    return (buffer);
}

bool Client::getAuthenticated() const
{
    return (is_authenticated);
}

bool Client::getRegistered() const
{
    return (is_registered);
}

bool Client::getConnected() const
{
    return (is_connected);
}

// setters
void Client::set_ip_address(const std::string &ip)
{
	ip_address = ip;
}

void Client::set_nickname(const std::string &nick)
{
	nickname = nick;
}

void Client::set_username(const std::string &user)
{
	username = user;
}

void Client::set_realname(const std::string &real)
{
	realname = real;
}

void Client::setAuthenticated(bool auth)
{
    is_authenticated = auth;
}

void Client::setRegistered(bool regi)
{
    is_registered = regi;
}

void Client::setConnected(bool connect)
{
    is_connected = connect;
}

void Client::append_to_buffer(const std::string &data)
{
	buffer += data;
}

void Client::clear_buffer()
{
	buffer.clear();
}