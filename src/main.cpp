#include "Server.hpp"
#include "Client.hpp"

<<<<<<< HEAD

int main(int argc, char *argv[])
{
    if (argc < 2)
        error_msg("Please enter port number !");
    int port = std::atoi(argv[1]);

    Server server(port);
    server.bindSocket();
    server.monitor();
    return 0;
=======
int	main(int argc, char *argv[])
{
	if (argc < 3)
		error_msg("Please enter port number first and a password (digits) !");
	int			port = StringToInt(argv[1]);
	std::string	pass = argv[2];

	std::cout << "Port: " << port << std::endl << "Pass: " << pass << std::endl;

	if (port == -1)
    {
        error_msg("Please enter a positiv port number and a valid password !");
        return (0);
    }

	Server server(port, pass);
	server.bindSocket();
	server.monitor();
	return (0);
>>>>>>> Stables
}
