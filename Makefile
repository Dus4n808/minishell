NAME = minishell
CC = cc
CFLAGS = -g -Wall -Wextra -Werror -I./include
LIBFT_DIR = ./libft
LIBFT = $(LIBFT_DIR)/libft.a

SRCS = main.c $(SRCS_BUILT_IN) $(SRCS_TOKENISATION) $(SRCS_PARSING) $(SRCS_ENV) $(SRCS_AST) $(SRCS_AST_EXEC) $(SRCS_EXPENSION)

SRCS_BUILT_IN = src/built_in/bi_env.c \
				src/built_in/bi_echo.c \
				src/built_in/bi_pwd.c \
				src/built_in/bi_cd.c \
				src/built_in/bi_utils.c \
				src/built_in/bi_export.c \
				src/built_in/bi_unset.c \
				src/built_in/bi_exit.c \

SRCS_TOKENISATION = src/tokenisation/tokenisation_utils.c \
					src/tokenisation/bools.c \
					src/tokenisation/token_handle.c \
					src/tokenisation/token_handle_operators.c \
					src/tokenisation/tokenisation.c \
					src/tokenisation/token_merge.c \

SRCS_AST = src/ast/ast_parse.c \
			src/ast/cmd_leaf.c \
			src/ast/ast_utils.c \
			src/ast/ast_utils2.c \

SRCS_AST_EXEC = src/ast_exec/ast_exec.c \
				src/ast_exec/exec_cmd.c \
				src/ast_exec/exec_pipe.c \
				src/ast_exec/exec_utils.c \
				src/ast_exec/ast_heredoc.c \
				src/ast_exec/ast_redir.c \
				src/ast_exec/free_ast.c \
				src/ast_exec/signal.c \
				src/ast_exec/ast_heredoc2.c \
				src/ast_exec/exec_cmd_env_to_tab.c \
				src/ast_exec/exec_cmd_find_path.c \
				src/ast_exec/garbage_collector.c \
				src/ast_exec/exec_builtin_redir.c \

SRCS_EXPENSION = src/expension/expension.c \
				src/expension/expension_utils.c \

SRCS_PARSING = src/parsing/check_syntax.c

SRCS_ENV = src/env/create_env_list.c

OBJS = $(SRCS:.c=.o)

GREEN = \033[0;32m
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(OBJS) $(LIBFT) -lreadline -lhistory -o $(NAME)
	@echo "$(GREEN)* * * * Minishell compilation done with no errors! * * * *$(RESET)"

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS)
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@echo "$(GREEN)* * * * Minishell directory successfully cleaned! * * * *$(RESET)"

re: fclean all

.PHONY: all clean fclean re
