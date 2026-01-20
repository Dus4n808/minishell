/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd_find_path.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:10 by dufama            #+#    #+#             */
/*   Updated: 2026/01/03 16:58:09 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction vérifie si la commande donnée est un chemin
 * absolu ou relatif et si elle est exécutable.
 *
 * @param cmd La commande à vérifier.
 * @return char* Une copie du chemin si exécutable, NULL sinon.
 */
static char	*check_direct_path(char *cmd)
{
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, F_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	return (NULL);
}

/**
 * @brief Cette fonction tente de construire et vérifier un chemin
 * d'exécution en combinant un répertoire et une commande.
 *
 * @param dir Le répertoire à tester.
 * @param cmd La commande à exécuter.
 * @return char* Le chemin complet si trouvé et exécutable, NULL
 * sinon.
 */
static char	*try_path(char *dir, char *cmd)
{
	char	*exec_path;
	char	*path_part;

	path_part = ft_strjoin(dir, "/");
	if (!path_part)
		return (NULL);
	exec_path = ft_strjoin(path_part, cmd);
	free(path_part);
	if (!exec_path)
		return (NULL);
	if (access(exec_path, X_OK) == 0)
		return (exec_path);
	free(exec_path);
	return (NULL);
}

/**
 * @brief Cette fonction recherche la commande dans tous les
 * répertoires du PATH en utilisant try_path pour chaque.
 *
 * @param all_path Le tableau des répertoires du PATH.
 * @param cmd La commande à rechercher.
 * @return char* Le chemin complet si trouvé, NULL sinon.
 */
static char	*search_in_paths(char **all_path, char *cmd)
{
	char	*exec_path;
	int		i;

	i = 0;
	while (all_path[i])
	{
		exec_path = try_path(all_path[i], cmd);
		if (exec_path)
			return (exec_path);
		i++;
	}
	return (NULL);
}

/**
 * @brief Cette fonction trouve le chemin complet d'une commande en
 * vérifiant d'abord si c'est un chemin direct, puis en recherchant
 * dans le PATH de l'environnement.
 *
 * @param cmd La structure de commande contenant les arguments.
 * @param env Le pointeur vers l'environnement.
 * @return char* Le chemin complet de la commande, ou NULL si non
 * trouvé.
 */
char	*find_path(t_cmd *cmd, t_env **env)
{
	char	*path_var;
	char	**all_path;
	char	*exec_path;

	if (ft_strchr(cmd->args[0], '/'))
		return (check_direct_path(cmd->args[0]));
	path_var = get_env_value(*env, "PATH");
	if (!path_var)
		return (NULL);
	all_path = ft_split(path_var, ':');
	if (!all_path)
		return (NULL);
	exec_path = search_in_paths(all_path, cmd->args[0]);
	free_tab(all_path);
	return (exec_path);
}

void	check_path_status(t_env **env, char *path, char *cmd)
{
	struct stat	path_stat;

	if (stat(path, &path_stat) == -1)
	{
		perror(path);
		return ;
	}
	if (S_ISDIR(path_stat.st_mode))
	{
		ft_putstr_fd("Minishell : ", 2);
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(" : Is a directory\n", 2);
		cleanup_and_exit(env, path, 126);
	}
	if (access(path, X_OK) == -1)
	{
		ft_putstr_fd("Minishell : ", 2);
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(" : Permission denied\n", 2);
		cleanup_and_exit(env, path, 126);
	}
}
