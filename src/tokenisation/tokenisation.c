/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenisation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:13:30 by marguima          #+#    #+#             */
/*   Updated: 2026/01/09 10:58:19 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Initialise le contexte du lexer pour la tokenisation.
 *
 * Configure tous les champs de la structure t_lexer_context:
 *  - line: la ligne à tokeniser
 *  - i: index de parcours (initialisé à 0)
 *  - buf: buffer pour construire les tokens (alloué dynamiquement)
 *  - state: état du lexer (initialisé à NORMAL)
 *  - head: tête de la liste chaînée de tokens (initialisée à NULL)
 *
 * @param data Pointeur vers la structure de contexte à initialiser
 * @param str Ligne de commande à tokeniser
 * @return 1 si l'initialisation réussit, 0 si l'allocation du buffer échoue
 */
int	init_data(t_lexer_context *data, char *str)
{
	data->line = str;
	data->i = 0;
	data->buf = malloc(sizeof(char) * (ft_strlen(str) + 1));
	if (!data->buf)
		return (0);
	data->state = NORMAL;
	data->head = NULL;
	return (1);
}

/**
 * @brief Gère la tokenisation en mode SIMPLE_QUOTE.
 *
 * Dans cet état, tout le contenu entre quotes simples devient une chaîne:
 *  - Si quote fermante ' détectée: retour à l'état NORMAL
 *  - Sinon: accumule les caractères dans un token WORD
 *
 * @param data Contexte du lexer
 */
void	state_handle_simplequote(t_lexer_context *data)
{
	if (data->line[data->i] == '\'')
	{
		data->state = NORMAL;
		data->i++;
	}
	else
		token_handle_word(data);
}

/**
 * @brief Gère la tokenisation en mode DOUBLE_QUOTE.
 *
 * Dans cet état, tout le contenu entre guillemets devient une chaîne:
 *  - Si guillemet fermant " détecté: retour à l'état NORMAL
 *  - Sinon: accumule les caractères dans un token WORD
 *
 * @param data Contexte du lexer
 */
void	state_handle_doublequote(t_lexer_context *data)
{
	if (data->line[data->i] == '"')
	{
		data->state = NORMAL;
		data->i++;
	}
	else
		token_handle_word(data);
}

/**
 * @brief Gère la tokenisation en mode NORMAL.
 *
 * Analyse chaque caractère et dispatche vers le handler approprié:
 *  - Whitespace: ignore et continue
 *  - Quotes (' ou "): change l'état du lexer
 *  - Opérateurs (|, >, <, parenthèses, &&): crée les tokens correspondants
 *  - Autres caractères: accumule dans un token WORD
 *
 * @param data Contexte du lexer
 */
void	state_handle_normal(t_lexer_context *data)
{
	if (is_whitespace(data->line[data->i]))
	{
		data->i++;
		return ;
	}
	if (data->line[data->i] == '\'')
		change_state(data);
	else if (data->line[data->i] == '"')
		change_state(data);
	else if (data->line[data->i] == '|')
		token_handle_pipe(data);
	else if (data->line[data->i] == '>')
		token_handle_redirect_out(data);
	else if (data->line[data->i] == '<')
		token_handle_redirect_in(data);
	else if (data->line[data->i] == '(' || data->line[data->i] == ')')
		token_handle_parenthese(data);
	else if (is_logical_and(data->line, data->i))
		token_handle_logical_and(data);
	else
		token_handle_word(data);
}

/**
 * @brief Fonction principale de tokenisation d'une ligne de commande.
 *
 * Parcourt linéairement la chaîne d'entrée et génère une liste de tokens.
 * Pour chaque caractère, dispatche vers le handler approprié selon l'état.
 * Si une quote reste ouverte en fin de ligne, crée un token ERROR.
 *
 * @param str Ligne de commande à tokeniser (retour de readline)
 * @return Liste chaînée de tokens, ou NULL en cas d'échec d'allocation
 */
t_token	*tokenize_input(char *str)
{
	t_lexer_context	data;	

	if (!init_data(&data, str))
		return (NULL);
	while (data.line[data.i])
	{
		if (data.state == NORMAL)
			state_handle_normal(&data);
		else if (data.state == SIMPLE_QUOTE)
			state_handle_simplequote(&data);
		else if (data.state == DOUBLE_QUOTE)
			state_handle_doublequote(&data);
	}
	if (data.state != NORMAL)
		token_handle_error(&data);
	free(data.buf);
	data.head = merge_adjacent_words(data.head);
	return (data.head);
}
