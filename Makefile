#******************************************************************************#
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eborderi <eborderi@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/05 10:36:36 by boschwie          #+#    #+#              #
#    Updated: 2026/03/27 13:53:21 by eborderi         ###   ########.fr        #
#                                                                              #
#******************************************************************************#

DEFAULT		:= \033[0m
BOLD		:= \033[1m

BLUE		:= \033[34m
CYAN		:= \033[36m
GREEN		:= \033[32m
MAGEN		:= \033[35m
RED			:= \033[31m
YELL		:= \033[1;33m

DONE		:= ✅


NAME		:= ircserv

SRC_DIR		:= .
SRC			:= src/main.cpp src/Server.cpp src/Utils.cpp src/Client.cpp

SRC			:= $(SRC:%=$(SRC_DIR)/%)

INC			:= inc

BUILD_DIR	:= build
OBJ			:= $(SRC:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

CC			:= c++
CFLAGS		:= -Wall -Wextra -Werror -std=c++98 -Wshadow -Wno-shadow
CPPFLAGS	:= $(INC:%=-I%)

LDFLAGS		:= $(addprefix -L,$(dir $(LIB_TARGET)))
LDLIBS		:= $(addprefix -l,$(LIB))

MAKEFLAGS	+= --silent --no-print-directory


all		: $(NAME)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	printf "%-50b" \
		"Compiling $(BOLD)$(patsubst $(SRC_DIR)/%,%,$<)... $(DEFAULT)"
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<
	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(NAME): $(LIB_TARGET) $(OBJ)
	printf "%-50b" \
		"Compiling $(BOLD)$@... $(DEFAULT)"
	$(CC) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

bonus	: all

clean	:
	printf "%-55b" "$(RED)Deleting $(BOLD)objects... $(DEFAULT)"
	rm -rf $(BUILD_DIR)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

fclean	: clean
	printf "%-55b" "$(RED)Deleting $(BOLD)executables... $(DEFAULT)"
	rm -f $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

re		: fclean all

run		: all
	./$(NAME)

runv	: all
	valgrind \
		--leak-check=full --show-leak-kinds=all --track-fds=all	\
		./$(NAME)


.PHONY: all bonus clean fclean re run runv
