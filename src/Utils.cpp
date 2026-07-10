#include "Utils.hpp"
#include <sstream>
#include <string>
#include <ctime>
#include <cstring>

void	error_msg(const char* str)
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
	return (color + text + DEFAULT);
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

std::string timestamp()
{
	time_t t;
	time(&t);
	struct tm *lt = localtime(&t);
	char buf[16];
	if (lt)
		strftime(buf, sizeof(buf), "%H:%M:%S", lt);
	else
		std::strcpy(buf, "00:00:00");
	return (std::string(buf));
}

std::string formatMessageFull(const std::string &text, const std::string &color, bool useColor)
{
	std::string out = std::string("[") + timestamp() + "] " + text;
	out = ensureCRLF(out);
	if (useColor && !color.empty())
		return (colorize(color, out));
	return (out);
}

std::string formatStructuredMessage(MessageType type, const std::string &sender, const std::string &target, const std::string &text, const std::string &color, bool useColor)
{
	std::ostringstream ss;
	// ss << "[" << timestamp() << "] ";
	switch (type)
	{
		case MT_SERVER:
			ss << "[SERVER] ";
			break;
		case MT_JOIN:
			if (!sender.empty()) ss << sender << " has joined the server !";
			if (!target.empty()) ss << target << " ";
			break;
		case MT_LEAVE:
			if (!sender.empty()) ss << sender << " has left the server.";
			if (!target.empty()) ss << target << " ";
			break;
		case MT_CHANNEL:
			if (!target.empty()) ss << "[" << target << "] ";
			if (!sender.empty()) ss << "[" << sender << "] ";
			break;
		case MT_PRIVATE:
			ss << "[PM] ";
			if (!sender.empty()) ss << sender << " -> you: ";
			break;
		case MT_INFO:
			ss << "[INFO] ";
			break;
		case MT_WARN:
			ss << "[WARN] ";
			break;
		case MT_ERROR:
			ss << "[ERROR] ";
			break;
		case MT_GENERIC:
		default:
			if (!sender.empty()) ss << sender << ": ";
			break;
	}
	ss << text;
	std::string out = ss.str();
	out = ensureCRLF(out);
	// if (useColor && !color.empty())
	// 	return colorize(color, out);
	(void)color;
	(void)useColor;
	return (out);
}

std::string ensureCRLF(const std::string &s)
{
	if (s.size() >= 2 && s.substr(s.size() - 2) == "\r\n")
		return (s);
	if (s.size() >= 1 && s.substr(s.size() - 1) == "\n")
	{
		std::string out = s;
		out.erase(out.size() - 1);
		out += "\r\n";
		return (out);
	}
	return (s + "\r\n");
}

std::string	IntToString(int n)
{
	std::string	res = "";
	int			temp;
	int			value = n;

	while (value > 0)
	{
		temp = value % 10;
		res.insert(res.begin(), ('0' + temp));
		value = value / 10;
	}
	return (res);
}

bool	isNumbers(std::string s)
{
	size_t	i = 0;
	std::string	numbers = "0123456789";

	while (i < s.size())
	{
		if (numbers.find(s[i]) == std::string::npos)
			return (false);
		i++;
	}
	return (true);
}

int	StringToInt(std::string s)
{
	int i = s.size() - 1;
	int res = 0;
	int mult = 1;

	if (!isNumbers(s))
		return (-1);
	while (i >= 0)
	{
		res = res + (mult * (s[i] - '0'));
		mult = mult * 10;
		i--;
	}
	return (res);
}

std::string	readInput(int fd)
{
	std::string	input;
	char		buffer[1024];
	int			n = recv(fd, buffer, sizeof(buffer), 0);

	input.clear();
	if (n > 0)
		input.append(buffer, n);
	else if (n == 0)
		input.clear();
	else
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			{input.clear();} // no data available right now
		// else
		// {
		// 	write_msg("recv error");
		// 	input.clear();
		// }
	}
	if(input.size() == 1 && input[0] == '\n')
		return ("(NULL)");
	if (!input.empty() && input[input.size() - 1] == '\n')
		input.erase(input.size() - 2);
	write_msg(input);
	return(input);
}

std::string toString(int n)
{
    std::ostringstream oss;
    oss << n;
    return oss.str();
}

<<<<<<< HEAD
int toInt(std::string str)
{
	int n;
	for(unsigned long i=0; i<str.size(); i++)
		if(!isdigit(str[i]))
			return(-1);
	std::istringstream(str) >> n;
    return n;
}

=======
>>>>>>> Elie

