/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expension.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:10:18 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:10:19 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Fonction main de l'expension.
 * Elle se balade dans toute la liste de tokens.
 * Si elle tombe sur un token qui est un WORD, en état NORMAL ou DOUBLE_QUOTE :
 * - Elle va chercher un dollar dans sa value. Si elle ne trouve pas, elle sort
 * de la condition et continue a chercher.
 * 
 * Si elle en trouve, elle : Stock la oldvalue pour la free (car allouée).
 * Remplace la value actuelle par l'expension de variable.
 * Free l'ancienne value.
 * 
 * Elle va toujours continuer de chercher un dollar dans la value, tant qu'elle
 * en trouve, elle remplace. (gestion de "salut $USER$PWD$PATH$" par exemple).
 * 
 * @param tokens Structure de tokens
 * @param env Environnement de minishell
 * @param exit_status INT qui stock les exit status précédents.
 * @return void
 */
void	expand_variables(t_token *tokens, t_env *env, int exit_status)
{
	t_token	*tmp;
	char	*oldvalue;

	tmp = tokens;
	while (tmp)
	{
		if (tmp->type == TOKEN_WORD
			&& (tmp->state == NORMAL || tmp->state == DOUBLE_QUOTE))
		{
			while (find_dollar(tmp->value) == true)
			{
				oldvalue = tmp->value;
				tmp->value = replace_value(tmp, env, exit_status);
				free (oldvalue);
			}
		}
		tmp = tmp->next;
	}
}
