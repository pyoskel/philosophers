# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: pabartoc <pabartoc@student.42heilbronn.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/05 10:20:34 by pabartoc          #+#    #+#              #
#    Updated: 2026/12/07 12:19:12 by pabartoc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= philo

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread

# Directory-structur
SRC_DIR     = src
INC_DIR     = inc

# Source Files and Object Files
SRCS		= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/parsing.c \
			  $(SRC_DIR)/utils.c \
			  $(SRC_DIR)/init.c \
			  $(SRC_DIR)/routine.c \
			  $(SRC_DIR)/monitor.c

OBJS		= $(SRCS:.c=.o)

# Default rule
all: $(NAME)

# Build the programm
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(INC_DIR)/philo.h
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
