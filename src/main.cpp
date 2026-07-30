#include "Server.hpp"
#include "Client.hpp"

int	main(int argc, char *argv[])
{
	if (argc < 3)
	{
		error_msg("Please enter port number first and a password (digits) !");
		return (1);
	}
	// int			port = StringToInt(argv[1]);
	int			port = toInt(argv[1]);

	std::string	pass = argv[2];

	std::cout << "Port: " << port << std::endl << "Pass: " << pass << std::endl;

	if (port == -1)
	{
		error_msg("Please enter a positive port number and a valid password !");
		return (1);
	}

	Server server(port, pass);
	server.bindSocket();
	server.monitor();
	return (0);
}
