/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_merge.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 20:00:00 by marguima          #+#    #+#             */
/*   Updated: 2026/01/10 09:12:04 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Vérifie si la valeur d'un token se termine par '='.
 *
 * Utilisé pour identifier les assignations de variables comme "VAR=".
 *
 * @param token Token à vérifier
 * @return 1 si le token se termine par '=', 0 sinon
 */
int	ends_with_equal(t_token *token)
{
	int	len;

	if (!token || !token->value)
		return (0);
	len = ft_strlen(token->value);
	return (len > 0 && token->value[len - 1] == '=');
}

/**
 * @brief Fusionne les tokens formant une assignation de variable avec quote.
 *
 * En bash, VAR="valeur" est un seul argument. Cette fonction fusionne
 * uniquement les tokens WORD adjacents où :
 *  - Le premier se termine par '=' (ex: "HOLA=")
 *  - Le second provient d'une quote (state != NORMAL)
 * 
 * Exemples de fusion :
 *  - HOLA="test" → devient un token "HOLA=test"
 *  - VAR='hello world' → devient un token "VAR=hello world"
 * 
 * Non fusionnés :
 *  - echo "test" → reste deux tokens ("echo" et "test")
 *  - VAR test → reste deux tokens ("VAR" et "test")
 *
 * @param tokens Liste chaînée de tokens à traiter
 * @return t_token* Liste avec tokens fusionnés, ou liste originale si échec
 */
t_token	*merge_adjacent_words(t_token *tokens)
{
	t_token	*cur;
	t_token	*tmp;
	char	*merged;

	cur = tokens;
	while (cur && cur->next)
	{
		if (cur->type == TOKEN_WORD && cur->next->type == TOKEN_WORD
			&& ends_with_equal(cur) && cur->next->state != NORMAL)
		{
			merged = ft_strjoin(cur->value, cur->next->value);
			if (!merged)
				return (tokens);
			tmp = cur->next;
			free(cur->value);
			cur->value = merged;
			cur->next = tmp->next;
			free(tmp->value);
			free(tmp);
		}
		else
			cur = cur->next;
	}
	return (tokens);
}
