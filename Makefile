# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: sben-has <sben-has@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/05 10:36:36 by boschwie          #+#    #+#              #
<<<<<<< HEAD
#    Updated: 2026/03/31 15:42:44 by sben-has         ###   ########.fr        #
=======
#    Updated: 2026/04/23 10:08:19 by boschwie         ###   ########.fr        #
>>>>>>> Stables
#                                                                              #
# **************************************************************************** #

DEFAULT		:= \033[0m
BOLD		:= \033[1m

BLUE		:= \033[34m
CYAN		:= \033[36m
GREEN		:= \033[32m
MAGEN		:= \033[35m
RED			:= \033[31m
YELL		:= \033[1;33m

DONE		:= ✅


<<<<<<< HEAD
NAME		:= ircserv

SRC_DIR		:= ./src
SRC			:= main.cpp	Server.cpp Utils.cpp Client.cpp Channel.cpp\

SRC			:= $(SRC:%=$(SRC_DIR)/%)
=======
NAME_SERVER	:= ircserv
>>>>>>> Stables

SRC_DIR		:= ./src
INC			:= inc

BUILD_DIR	:= build

SERVER_SRCS := main.cpp Server.cpp Client.cpp Utils.cpp

SERVER_SRC	:= $(addprefix $(SRC_DIR)/, $(SERVER_SRCS))

SERVER_OBJ	:= $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SERVER_SRC))

CC			:= c++
CFLAGS		:= -Wall -Wextra -Werror -std=c++98 -Wshadow -Wno-shadow
CPPFLAGS	:= $(INC:%=-I%)

LDFLAGS		:= $(addprefix -L,$(dir $(LIB_TARGET)))
LDLIBS		:= $(addprefix -l,$(LIB))

MAKEFLAGS	+= --silent --no-print-directory

all: server

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	printf "%-50b" \
		"Compiling $(BOLD)$(patsubst $(SRC_DIR)/%,%,$<)... $(DEFAULT)"
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<
	echo "$(GREEN)$(DONE)$(DEFAULT)"

server: $(NAME_SERVER)
$(NAME_SERVER): $(SERVER_OBJ)
	printf "%-50b" \
		"Linking $(BOLD)$@... $(DEFAULT)"
	$(CC) $(LDFLAGS) $(SERVER_OBJ) $(LDLIBS) -o $@
	echo "$(GREEN)$(DONE)$(DEFAULT)"

clean	:
	printf "%-55b" "$(RED)Deleting $(BOLD)objects... $(DEFAULT)"
	rm -rf $(BUILD_DIR)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

fclean	: clean
	printf "%-55b" "$(RED)Deleting $(BOLD)executables... $(DEFAULT)"
	rm -f $(NAME_SERVER)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

re		: fclean all

run		: server
	./$(NAME_SERVER) 6667

runv	: server
	valgrind \
		--leak-check=full --show-leak-kinds=all --track-fds=all	\
		./$(NAME_SERVER) 6667

.PHONY: all server clean fclean re run runv
