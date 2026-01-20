/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokens.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:14:31 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:14:32 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOKENS_H
# define TOKENS_H

# include <stdbool.h>

typedef enum s_token_type
{
	TOKEN_WORD, // Cmd, arg ou nom de fichier
	TOKEN_PIPE, // Opérateur |
	TOKEN_REDIRECT_IN, // Opérateur < : (open O_RDONLY)
	TOKEN_REDIRECT_OUT, // Opérateur > : (open O_WRONLY|O_CREAT|O_TRUNC)
	TOKEN_REDIRECT_APPEND, // Opérateur >> : (open O_WRONLY|O_CREAT|O__APPEND)
	TOKEN_HEREDOC, // Opérateur << : Creation file temp (O_CREAT|O_TRUNC)
	TOKEN_LOGICAL_AND, // opérateur && (bonus)
	TOKEN_LOGICAL_OR, // Opérateur || (bonus)
	TOKEN_PARENTHESE_OPEN, // Gestion priorités (bonus)
	TOKEN_PARENTHESE_CLOSE, // Gestion priorités (bonus)
	TOKEN_ERROR, // Utile pour signaler erreur de lexing (quote non fermée)
}	t_token_type;

typedef enum e_state
{
	NORMAL,
	SIMPLE_QUOTE,
	DOUBLE_QUOTE,
}	t_state;

typedef struct s_token
{
	t_token_type	type;
	char			*value;
	t_state			state;
	struct s_token	*next;
}	t_token;
typedef struct s_lexer_context
{
	char	*line;
	int		i;
	char	*buf;
	t_state	state;
	t_token	*head;
}	t_lexer_context;

// TOKENISATION MAIN FUNCTION
t_token	*tokenize_input(char *line);

// TOKENS LISTS & STRUCTS
t_token	*create_token(t_token_type type, char *value, t_state state);
void	token_add_back(t_token **head, t_token *new);
void	free_tokens(t_token **tokens);

// TOKEN HANDLERS
void	token_handle_pipe(t_lexer_context *data);
void	token_handle_redirect_out(t_lexer_context *data);
void	token_handle_redirect_in(t_lexer_context *data);
void	token_handle_parenthese(t_lexer_context *data);
void	token_handle_logical_and(t_lexer_context *data);
void	token_handle_word(t_lexer_context *data);
void	token_handle_error(t_lexer_context *data);

// STATE HANDLERS
void	change_state(t_lexer_context *data);
void	state_handle_normal(t_lexer_context *data);
void	state_handle_simplequote(t_lexer_context *data);
void	state_handle_doublequote(t_lexer_context *data);

// BOOLS
bool	is_whitespace(char c);
bool	is_operator(char c);
bool	next_same_char(char *line, int i);
bool	is_logical_and(char *str, int i);

// TOKEN MERGING
t_token	*merge_adjacent_words(t_token *tokens);

#endif