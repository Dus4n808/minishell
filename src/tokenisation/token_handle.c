/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_handle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:13:24 by marguima          #+#    #+#             */
/*   Updated: 2026/01/09 10:55:56 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Gère la création d'un token WORD selon l'état du lexer.
 *
 * Accumule les caractères dans le buffer selon l'état actuel:
 *  - NORMAL: s'arrête sur opérateur, whitespace, logical AND, ou quotes.
 *    Les quotes en mode NORMAL marquent la fin du token actuel pour permettre
 *    la fusion ultérieure des assignations (ex: VAR="valeur").
 *  - SIMPLE_QUOTE: s'arrête uniquement sur la quote fermante '
 *  - DOUBLE_QUOTE: s'arrête uniquement sur la quote fermante "
 * Crée un token TOKEN_WORD avec le contenu du buffer et l'ajoute à la liste.
 *
 * @param data Contexte du lexer contenant la ligne, l'état et la liste de tokens
 */
void	token_handle_word(t_lexer_context *data)
{
	t_token	*new;
	int		ib;

	new = NULL;
	ib = 0;
	if (data->state == NORMAL)
		while (data->line[data->i] && !is_operator(data->line[data->i])
			&& !is_whitespace(data->line[data->i])
			&& !is_logical_and(data->line, data->i)
			&& data->line[data->i] != '\'' && data->line[data->i] != '"')
			data->buf[ib++] = data->line[data->i++];
	else if (data->state == SIMPLE_QUOTE)
		while (data->line[data->i] && data->line[data->i] != '\'')
			data->buf[ib++] = data->line[data->i++];
	else if (data->state == DOUBLE_QUOTE)
		while (data->line[data->i] && data->line[data->i] != '"')
			data->buf[ib++] = data->line[data->i++];
	data->buf[ib] = '\0';
	new = create_token(TOKEN_WORD, data->buf, data->state);
	token_add_back(&data->head, new);
}

/**
 * @brief Gère la création d'un token ERROR pour une quote non fermée.
 *
 * Crée un token TOKEN_ERROR avec le message "unclosed quote" et l'ajoute
 * à la liste de tokens pour signaler une erreur de syntaxe.
 *
 * @param data Contexte du lexer contenant l'état et la liste de tokens
 */
void	token_handle_error(t_lexer_context *data)
{
	t_token	*new;

	new = create_token(TOKEN_ERROR, "unclosed quote", data->state);
	token_add_back(&data->head, new);
}
