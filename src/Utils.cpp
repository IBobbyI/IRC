#include "Utils.hpp"
#include <sstream>
#include <string>

void	error_msg(std::string str)
{
	std::cout << BOLD << RED << "Error:" << DEFAULT << "\n >  "<< str << std::endl;
	exit(1);
}

void	write_msg(std::string str)
{
	std::cout << str << std::endl;
}

std::string	colorize(const std::string &color, const std::string &text)
{
	return color + text + DEFAULT;
}

void	clearScreen()
{
	std::cout << CLEAR_SCREEN << std::flush;
}

void	moveCursor(int row, int col)
{
	std::ostringstream ss;
	ss << "\033[" << row << ";" << col << "H";
	std::cout << ss.str();
}

void	hideCursor()
{
	std::cout << HIDE_CURSOR;
}

void	showCursor()
{
	std::cout << SHOW_CURSOR;
}

void	clearLine()
{
	std::cout << CLEAR_LINE;
}

void	write_colored(const std::string &color, const std::string &str)
{
	std::cout << colorize(color, str) << std::endl;
}

// Make this readUsername only
std::string	readInput(int fd)
{
	std::string	input;
	char		buffer[1024];
	int			n = recv(fd, buffer, sizeof(buffer), 0);

	if (n > 0)
	{
		input.append(buffer, n);
		std::cout << "New user is " << input << std::endl;
	}
	return(input);
}
