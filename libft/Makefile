# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ombilica <ombilica@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/17 22:50:10 by ombilica          #+#    #+#              #
#    Updated: 2025/12/01 20:41:18 by ombilica         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME := libft.a
BONUS_FLAG := .bonus
.DEFAULT_GOAL := all
CC := cc
AR := ar
RM := rm -rf

################################################################################
###############                  DIRECTORIES                      ##############
################################################################################

OBJ_DIR := _obj
INC_DIRS := .
SRC_DIRS := .

# Tell the Makefile where headers and source files are
vpath %.h $(INC_DIRS)
vpath %.c $(SRC_DIRS)

################################################################################
###############                  SOURCE FILES                     ##############
################################################################################

SRCS = ft_bzero.c \
		ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c \
		ft_isprint.c ft_memcpy.c ft_memmove.c ft_memset.c ft_strlcpy.c ft_strlen.c \
		ft_strlcat.c ft_toupper.c ft_tolower.c ft_strchr.c ft_strrchr.c \
		ft_strncmp.c ft_memchr.c ft_memcmp.c ft_strnstr.c ft_atoi.c \
		ft_calloc.c ft_strdup.c ft_substr.c ft_strjoin.c ft_strtrim.c \
		ft_split_char.c ft_itoa.c ft_strmapi.c ft_striteri.c ft_putchar_fd.c \
		ft_putstr_fd.c ft_putendl_fd.c ft_putnbr_fd.c

BONUS_SRCS := ft_lstnew_bonus.c ft_lstadd_front_bonus.c ft_lstsize_bonus.c ft_lstlast_bonus.c \
		ft_lstadd_back_bonus.c ft_lstdelone_bonus.c ft_lstclear_bonus.c ft_lstiter_bonus.c \
		ft_lstmap_bonus.c

PRINTF_PATH = printf
PRINTF_SRC = ft_printf.c char_string_conv.c hexa_conv.c int_conv.c \
			pointer_conv.c unsigned_conv.c uppercase_hexa_conv.c
PRINTF_SRCS = $(addprefix $(PRINTF_PATH)/, $(PRINTF_SRC))

GNL_PATH = get_next_line
GNL_SRC := get_next_line_bonus.c get_next_line_utils_bonus.c
GNL_SRCS = $(addprefix $(GNL_PATH)/, $(GNL_SRC) )
# GNL_SRCS = $(addprefix $(GNL_PATH)/, get_next_line_bonus.c get_next_line_utils_bonus.c )

SRCS += $(BONUS_SRCS) $(GNL_SRCS) $(PRINTF_SRCS)
	OBJS := $(addprefix $(OBJ_DIR)/, $(SRCS:%.c=%.o))

# BONUS_OBJS := $(addprefix $(OBJ_DIR)/, $(BONUS_SRCS:%.c=%.o))

################################################################################
########                         COMPILING                      ################
################################################################################

# CFLAGS := -Wall -Wextra -Werror -g -MMD -MP -I$(INC_DIRS)
CFLAGS := -Wall -Wextra -Werror -g -MMD -MP -fPIC $(addprefix -I, $(INC_DIRS))
CFLAGS_SAN := $(CFLAGS) -fsanitize=address
LDFLAGS_SAN := -lncurses
LDFLAGS :=
ARFLAGS := -rcs

# ANSI color codes
GREEN := \033[0;32m
MAGENTA := \033[0;35m
BOLD := \033[1m
NC := \033[0m # Reset

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $(ARFLAGS) $(NAME) $(OBJS)
	@echo "$(GREEN)$(BOLD)Successful Compilation of $(NAME)$(NC)"
# 	@echo "\033[0;32mSuccessful Compilation of $(NAME)\033[0m"

# Rule to compile .o files
$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Ensure the directories exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	$(RM) $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)
	$(RM) $(BONUS_FLAG)
	@echo "$(MAGENTA)$(BOLD)Executable + Object Files cleaned$(NC)"

re: fclean all

san: fclean
	make CFLAGS="$(CFLAGS_SAN)"
	@echo "$(GREEN)$(BOLD)Successful Compilation with fsan$(NC)"

run-san: san
	cc -Wall -Werror -Wextra -fsanitize=address $(ARG) libft.a && ./a.out

-include $(OBJS:%.o=%.d)

.PHONY: all clean fclean re bonus san run_san