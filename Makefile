# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/21 05:53:03 by ombilica          #+#    #+#              #
#    Updated: 2025/12/09 21:12:36 by ombilica         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pipex

CC = gcc

CFLAGS = -Werror -Wall -Wextra -fPIC

RM = rm -rf

SRCS = 	Mandatory/pipex.c\
		Mandatory/utils.c\
		ft_split.c\
		libft/libft.a\

SRCS_BONUS = 	bonus/pipex_bonus.c\
				bonus/utils_bonus.c\
				bonus/child_process.c\
				bonus/here_doc.c\
				ft_split.c\
				libft/libft.a\

$(NAME) :
	make all -C libft
	gcc $(CFLAGS) $(SRCS) -o $(NAME)


all : $(NAME)

fclean : clean
	$(RM) $(NAME)
	make fclean -C libft

clean :
	$(RM) $(NAME)
	make clean -C libft

re : fclean all

bonus : clean
	make all -C libft
	gcc $(CFLAGS) $(SRCS_BONUS) -o $(NAME)