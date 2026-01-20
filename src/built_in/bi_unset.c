/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:07:24 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:08:58 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Supprime une variable de la liste d'environnement par son nom.
 *
 * Parcourt la liste chaînée d'environnement pour trouver la clé correspondante.
 * Si la variable est trouvée:
 *  - Ajuste les pointeurs (tête de liste si premier nœud, sinon chaînage)
 *  - Libère la mémoire (key, value si non NULL, et le nœud)
 * Si non trouvée: ne fait rien (succès silencieux)
 *
 * @param env Double pointeur vers la liste d'environnement
 * @param key Nom de la variable à supprimer
 */
void	remove_env_var(t_env **env, char *key)
{
	t_env	*current;
	t_env	*prev;

	current = *env;
	prev = NULL;
	while (current)
	{
		if (ft_strcmp(current->key, key) == 0)
		{
			if (prev == NULL)
				*env = current->next;
			else if (prev)
				prev->next = current->next;
			free(current->key);
			if (current->value)
				free(current->value);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

/**
 * @brief Supprime une ou plusieurs variables d'environnement 
 * spécifiées en arguments.
 * Pour chaque argument:
 *  - Vérifie la validité de l'identifiant (syntax_ok)
 *  - Affiche un message d'erreur si invalide
 *  - Supprime la variable de l'environnement si valide
 * Retourne toujours 0 (succès), même en cas d'erreurs de syntaxe.
 *
 * @param args Tableau d'arguments (args[0] = "unset", args[1..n] = variables)
 * @param env Double pointeur vers la liste d'environnement
 * @return Toujours 0
 */
int	bi_unset(char **args, t_env **env)
{
	int	i;

	i = 0;
	if (!args[1])
		return (0);
	while (args[++i])
	{
		if (!syntax_ok(args[i]))
		{
			ft_putstr_fd("unset: `", 2);
			ft_putstr_fd(args[i], 2);
			ft_putstr_fd("': not a valid identifier\n", 2);
		}
		else
			remove_env_var(env, args[i]);
	}
	return (0);
}
