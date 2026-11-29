# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: marvin <marvin@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/29 11:37:52 by marvin            #+#    #+#              #
#    Updated: 2026/11/29 20:06:00 by marvin           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
RM			= rm -f

# Add main.c and bench.c once created
SRCS		= disorder.c \
			  quick_sort_utils.c \
			  sort_simple.c \
			  sort_medium.c \
			  sort_complex.c \
			  sort_adaptive.c \
			  ft_push.c \
			  ft_rev_rotate.c \
			  ft_rotate.c \
			  ft_split.c \
			  ft_swap.c \
			  parse_args.c \
			  parse_args_2.c \
			  push_swap_utils.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
