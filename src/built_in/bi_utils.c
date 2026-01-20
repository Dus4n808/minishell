/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:07:31 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:07:32 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Vérifie si un nom de variable est un identifiant valide selon bash.
 * Un identifiant valide commence par une lettre ou underscore,
 * et contient uniquement des lettres, chiffres et underscores.
 *
 * @param key Nom de la variable (juste le nom, pas KEY=VALUE)
 * @return true si valide, false si invalide
 */
bool	syntax_ok(char *key)
{
	int	i;

	i = 1;
	if (!key || !key[0])
		return (false);
	if (!ft_isalpha(key[0]) && key[0] != '_')
		return (false);
	while (key[i])
	{
		if (!ft_isalnum(key[i]) && key[i] != '_')
			return (false);
		i++;
	}
	return (true);
}

/**
 * @brief Modifie la valeur d'une variable d'environnement 
 * existante ou la crée si elle n'existe pas.
 * Parcourt la liste pour trouver la variable. Si trouvée, remplace sa valeur.
 * Si non trouvée, crée un nouveau nœud et l'ajoute à la liste.
 *
 * @param env Double pointeur vers la tête de la liste d'environnement
 * @param key Nom de la variable à modifier/créer
 * @param value Nouvelle valeur à assigner
 */
void	set_env_value(t_env **env, char *key, char *value)
{
	t_env	*tmp;
	t_env	*new_node;

	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
		{
			free(tmp->value);
			tmp->value = ft_strdup(value);
			return ;
		}
		tmp = tmp->next;
	}
	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return ;
	new_node->key = ft_strdup(key);
	new_node->value = ft_strdup(value);
	new_node->next = NULL;
	env_addback(env, new_node);
}
