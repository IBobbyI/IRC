# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/05 10:36:36 by boschwie          #+#    #+#              #
#    Updated: 2026/04/03 13:00:52 by boschwie         ###   ########.fr        #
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


NAME_SERVER	:= ircserv
NAME_CLIENT	:= ircclient

SRC_DIR		:= ./src
INC			:= inc

BUILD_DIR	:= build

SERVER_SRCS := main.cpp Server.cpp Client.cpp Utils.cpp
CLIENT_SRCS := practiceClient.cpp Client.cpp Utils.cpp

SERVER_SRC	:= $(addprefix $(SRC_DIR)/, $(SERVER_SRCS))
CLIENT_SRC	:= $(addprefix $(SRC_DIR)/, $(CLIENT_SRCS))

SERVER_OBJ	:= $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SERVER_SRC))
CLIENT_OBJ	:= $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(CLIENT_SRC))

CC			:= c++
CFLAGS		:= -Wall -Wextra -Werror -std=c++98 -Wshadow -Wno-shadow
CPPFLAGS	:= $(INC:%=-I%)

LDFLAGS		:= $(addprefix -L,$(dir $(LIB_TARGET)))
LDLIBS		:= $(addprefix -l,$(LIB))

MAKEFLAGS	+= --silent --no-print-directory

all: server client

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

client: $(NAME_CLIENT)
$(NAME_CLIENT): $(CLIENT_OBJ)
	printf "%-50b" \
		"Linking $(BOLD)$@... $(DEFAULT)"
	$(CC) $(LDFLAGS) $(CLIENT_OBJ) $(LDLIBS) -o $@
	echo "$(GREEN)$(DONE)$(DEFAULT)"

clean	:
	printf "%-55b" "$(RED)Deleting $(BOLD)objects... $(DEFAULT)"
	rm -rf $(BUILD_DIR)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

fclean	: clean
	printf "%-55b" "$(RED)Deleting $(BOLD)executables... $(DEFAULT)"
	rm -f $(NAME_SERVER) $(NAME_CLIENT)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

re		: fclean all

run		: server
	./$(NAME_SERVER)

run-client	: client
	./$(NAME_CLIENT)

runv	: server
	valgrind \
		--leak-check=full --show-leak-kinds=all --track-fds=all	\
		./$(NAME_SERVER)

.PHONY: all server client clean fclean re run run-client runv
