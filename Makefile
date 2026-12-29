# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gukumar <gukumar@student.42lisboa.com>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/17 13:22:30 by gukumar           #+#    #+#              #
#    Updated: 2026/12/28 21:16:16 by gukumar          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

RM = rm -f

SRC = main.c \
      stack.c \
      stack_utils.c \
      operations_swap.c \
      operations_push.c \
      operations_rotate.c \
      operations_rev_rotate.c \
      parsing.c \
      parsing_utils.c \
      utils.c \
      analysis.c \
      bench.c \
      algorithms.c \
      algorithms_small.c \
      algorithms_simple.c \
      algorithms_medium.c \
      algorithms_complex.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
