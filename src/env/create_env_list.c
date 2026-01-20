/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_env_list.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 12:02:01 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 18:26:34 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Crée un nouveau nœud pour
 * la liste chaînée des variables d'environnement.
 * Alloue de la mémoire pour un nœud
 * t_env, extrait la clé et la valeur de la chaîne
 * d'entrée au format "KEY=VALUE", et initialise les pointeurs.
 *
 * @param str Chaîne d'environnement au format "KEY=VALUE" ou juste "KEY".
 * @return t_env* Pointeur vers le nouveau
 * nœud créé, ou NULL en cas d'échec d'allocation.
 */
t_env	*new_node(char *str)
{
	t_env	*node;
	char	*pos;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->next = NULL;
	pos = ft_strchr(str, '=');
	if (pos)
	{
		node->key = ft_substr(str, 0, pos - str);
		node->value = ft_strdup(pos + 1);
	}
	else
	{
		node->key = ft_strdup(str);
		node->value = NULL;
	}
	return (node);
}

/**
 * @brief Ajoute un nouveau nœud à la fin de
 * la liste chaînée des variables d'environnement.
 * Si la liste est vide, le nouveau nœud devient la tête de liste.
 *
 * @param head Pointeur vers le pointeur de la tête
 * de liste (pour modification si nécessaire).
 * @param new Pointeur vers le nouveau nœud à ajouter.
 */
void	env_addback(t_env **head, t_env *new)
{
	t_env	*current;

	if (!*head)
	{
		*head = new;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = new;
}

/**
 * @brief Initialise la liste chaînée des
 * variables d'environnement à partir du tableau envp.
 * Parcourt chaque chaîne du tableau,
 * crée un nœud pour chaque variable d'environnement,
 * et les ajoute à la liste.
 *
 * @param envp Tableau de chaînes des variables d'environnement (envp du main).
 * @return t_env* Pointeur vers la tête
 * de la liste créée, ou NULL si envp est vide.
 */
t_env	*init_env_list(char **envp)
{
	t_env	*head;
	t_env	*new;
	int		i;

	head = NULL;
	i = 0;
	if (!envp || !envp[0])
		return (NULL);
	while (envp[i])
	{
		new = new_node(envp[i]);
		env_addback(&head, new);
		i++;
	}
	head->last_status = 0;
	return (head);
}

/**
 * @brief Libère toute la mémoire allouée pour
 * la liste chaînée des variables d'environnement.
 * Parcourt la liste, libère les chaînes key
 * et value si elles existent, puis libère chaque nœud.
 *
 * @param env Pointeur vers la tête de la liste à libérer.
 */
void	free_env_list(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		if (env->key)
			free(env->key);
		if (env->value)
			free(env->value);
		free(env);
		env = tmp;
	}
}

/**
 * @brief Recherche et retourne la valeur
 * associée à une clé donnée dans la liste d'environnement.
 * Parcourt la liste jusqu'à trouver une correspondance exacte de la clé.
 *
 * @param env Pointeur vers la tête de la liste d'environnement.
 * @param key Clé à rechercher (chaîne sans le '=').
 * @return char* Valeur associée à la clé, ou NULL si non trouvée.
 */
char	*get_env_value(t_env *env, char *key)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}
