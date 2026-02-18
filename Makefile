# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/06 20:49:29 by meevan-d          #+#    #+#              #
#    Updated: 2025/09/17 16:43:56 by dfridlun         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #



NAME			=	minishell

CC				=	cc
CFLAGS  		=	-Wall -Werror -Wextra -Wunreachable-code
LDFLAGS			=	 -lreadline -lhistory
HEADERS				=	-I ./include -I

OBJ_DIR			=	./obj/
SRC_DIR			=	./src/
INC_DIR			=	./include/
LIBFT_DIR		= 	./libft/
LIBFT			=	$(LIBFT_DIR)libft.a

INC		= -I $(INC_DIR) -I $(LIBFT_DIR)

SRC			=		minishell.c \
					init_shell.c \
					cleanup/cleanup_shell.c \
					cleanup/cleanup_utils.c \
					cleanup/cleanup_help.c \
					builtins/bi_echo.c \
					builtins/bi_cd.c \
					builtins/bi_env.c \
					builtins/bi_exit.c \
					builtins/bi_export.c \
					builtins/bi_history.c \
					builtins/bi_pwd.c \
					builtins/bi_unset.c \
					builtins/builtins_router.c \
					builtins/builtins_utils.c \
					env/env_utils.c \
					env/envlist_utils.c \
					execution/build_strjoin.c \
					execution/env_exec_utils.c \
					execution/error_handling.c \
					execution/error_help.c \
					execution/error_utils.c \
					execution/exec_init_utils.c \
					execution/executioner.c \
					execution/heredoc.c \
					execution/path_utils.c \
					execution/pipe_utils.c \
					execution/process_utils.c \
					execution/process_help.c \
					execution/redirect_utils.c \
					execution/redirect_error.c \
					input_handler/expander.c \
					input_handler/fill_commands.c \
					input_handler/input_handler.c \
					input_handler/split_operators.c \
					input_handler/split_words.c \
					input_handler/remove_quotes.c \
					input_handler/parsing_utils.c \
					signals/signal.c \
					signals/sig_set.c

SRCS	= $(addprefix $(SRC_DIR), $(SRC))
OBJ		= $(SRC:.c=.o)
OBJS    = $(addprefix $(OBJ_DIR), $(OBJ))



all:  $(OBJ_DIR) $(LIBFT) $(NAME)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR) \
				$(OBJ_DIR)/builtins \
				$(OBJ_DIR)/env \
				$(OBJ_DIR)/execution \
				$(OBJ_DIR)/input_handler \
				$(OBJ_DIR)/signals \
				$(OBJ_DIR)/cleanup \

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $@ $(LDFLAGS)

$(LIBFT):
		make -C $(LIBFT_DIR)
clean:
	rm -rf $(OBJ_DIR)
	make -C $(LIBFT_DIR) clean

fclean:
	rm -rf $(OBJ_DIR)
	rm -rf $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all, clean, fclean, re
