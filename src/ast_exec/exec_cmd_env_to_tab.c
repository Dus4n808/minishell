/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd_env_to_tab.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:07 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 15:57:49 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction calcule la longueur de la liste chaînée
 * d'environnement en comptant le nombre de nœuds.
 *
 * @param env La liste chaînée d'environnement.
 * @return int Le nombre d'éléments dans la liste.
 */
static int	get_env_len(t_env *env)
{
	int	len;

	len = 0;
	while (env)
	{
		len++;
		env = env->next;
	}
	return (len);
}

/**
 * @brief Cette fonction crée une chaîne de caractères au format
 * "clé=valeur" à partir d'un nœud d'environnement.
 *
 * @param node Le nœud d'environnement à convertir.
 * @return char* La chaîne formatée, ou NULL en cas d'échec
 * d'allocation.
 */
static char	*create_env_str(t_env *node)
{
	char	*tmp;
	char	*result;

	tmp = ft_strjoin(node->key, "=");
	if (!tmp)
		return (NULL);
	result = ft_strjoin(tmp, node->value);
	free(tmp);
	return (result);
}

/**
 * @brief Cette fonction convertit la liste chaînée d'environnement
 * en un tableau de chaînes pour utilisation avec execve. Chaque
 * élément est au format "clé=valeur".
 *
 * @param env La liste chaînée d'environnement.
 * @return char** Le tableau de chaînes, ou NULL en cas d'échec.
 */
char	**env_list_to_tab(t_env *env)
{
	char	**array;
	int		i;

	array = malloc(sizeof(char *) * (get_env_len(env) + 1));
	if (!array)
		return (NULL);
	i = 0;
	while (env)
	{
		array[i] = create_env_str(env);
		if (!array[i])
		{
			free_tab(array);
			return (NULL);
		}
		env = env->next;
		i++;
	}
	array[i] = NULL;
	return (array);
}
