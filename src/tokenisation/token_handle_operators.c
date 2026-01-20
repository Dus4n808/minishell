/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_handle_operators.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:13:20 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:13:21 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Gère la création d'un token PIPE ou LOGICAL_OR.
 *
 * Analyse le caractère '|':
 *  - Si suivi d'un autre '|': crée un token LOGICAL_OR ("||")
 *  - Sinon: crée un token PIPE ("|")
 * Ajoute le token créé à la liste chaînée et met à jour l'index.
 *
 * @param data Contexte du lexer contenant la ligne et la liste de tokens
 */
void	token_handle_pipe(t_lexer_context *data)
{
	t_token	*new;

	new = NULL;
	if (data->line[data->i] == '|')
	{
		if (next_same_char(data->line, data->i))
		{
			new = create_token(TOKEN_LOGICAL_OR, "||", data->state);
			data->i += 2;
		}
		else
		{
			new = create_token(TOKEN_PIPE, "|", data->state);
			data->i++;
		}
	}
	token_add_back(&data->head, new);
}

/**
 * @brief Gère la création d'un token REDIRECT_OUT ou REDIRECT_APPEND.
 *
 * Analyse le caractère '>':
 *  - Si suivi d'un autre '>': crée un token REDIRECT_APPEND (">>")
 *  - Sinon: crée un token REDIRECT_OUT (">")
 * Ajoute le token créé à la liste chaînée et met à jour l'index.
 *
 * @param data Contexte du lexer contenant la ligne et la liste de tokens
 */
void	token_handle_redirect_out(t_lexer_context *data)
{
	t_token	*new;

	new = NULL;
	if (data->line[data->i] == '>')
	{
		if (next_same_char(data->line, data->i))
		{
			new = create_token(TOKEN_REDIRECT_APPEND, ">>", data->state);
			data->i += 2;
		}
		else
		{
			new = create_token(TOKEN_REDIRECT_OUT, ">", data->state);
			data->i++;
		}
	}
	token_add_back(&data->head, new);
}

/**
 * @brief Gère la création d'un token REDIRECT_IN ou HEREDOC.
 *
 * Analyse le caractère '<':
 *  - Si suivi d'un autre '<': crée un token HEREDOC ("<<")
 *  - Sinon: crée un token REDIRECT_IN ("<")
 * Ajoute le token créé à la liste chaînée et met à jour l'index.
 *
 * @param data Contexte du lexer contenant la ligne et la liste de tokens
 */
void	token_handle_redirect_in(t_lexer_context *data)
{
	t_token	*new;

	new = NULL;
	if (data->line[data->i] == '<')
	{
		if (next_same_char(data->line, data->i))
		{
			new = create_token(TOKEN_HEREDOC, "<<", data->state);
			data->i += 2;
		}
		else
		{
			new = create_token(TOKEN_REDIRECT_IN, "<", data->state);
			data->i++;
		}
	}
	token_add_back(&data->head, new);
}

/**
 * @brief Gère la création des tokens de parenthèses.
 *
 * Analyse les caractères de parenthèses:
 *  - '(': crée un token PARENTHESE_OPEN
 *  - ')': crée un token PARENTHESE_CLOSE
 * Ajoute le token créé à la liste chaînée et met à jour l'index.
 *
 * @param data Contexte du lexer contenant la ligne et la liste de tokens
 */
void	token_handle_parenthese(t_lexer_context *data)
{
	t_token	*new;

	new = NULL;
	if (data->line[data->i] == '(')
	{
		new = create_token(TOKEN_PARENTHESE_OPEN, "(", data->state);
		data->i++;
	}
	else if (data->line[data->i] == ')')
	{
		new = create_token(TOKEN_PARENTHESE_CLOSE, ")", data->state);
		data->i++;
	}
	token_add_back(&data->head, new);
}

/**
 * @brief Gère la création d'un token LOGICAL_AND.
 *
 * Analyse le caractère '&':
 *  - Si suivi d'un autre '&': crée un token LOGICAL_AND ("&&")
 *  - Sinon: ne crée rien (le '&' simple n'est pas géré)
 * Ajoute le token créé à la liste chaînée si applicable et met à jour l'index.
 *
 * @param data Contexte du lexer contenant la ligne et la liste de tokens
 */
void	token_handle_logical_and(t_lexer_context *data)
{
	t_token	*new;

	new = NULL;
	if (data->line[data->i] == '&' && data->line[data->i + 1] == '&')
	{
		new = create_token(TOKEN_LOGICAL_AND, "&&", data->state);
		data->i += 2;
	}
	token_add_back(&data->head, new);
}
