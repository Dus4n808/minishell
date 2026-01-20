/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:06:35 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:06:36 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Change le répertoire de travail courant.
 * Gère trois cas : cd <path>, cd (sans argument = HOME), cd - (OLDPWD).
 * Met à jour les variables PWD et OLDPWD après chaque changement réussi.
 *
 * @param args Tableau d'arguments : args[0]="cd", args[1]=destination
 * @param env Double pointeur vers la liste d'environnement
 * @return Code de retour : 0 si succès, 1 si erreur
 */
int	bi_cd(char **args, t_env **env)
{
	char	*path;
	char	old_pwd[PATH_MAX];
	char	new_pwd[PATH_MAX];

	getcwd(old_pwd, sizeof(old_pwd));
	if (!args[1])
		path = get_env_value(*env, "HOME");
	else if (ft_strcmp(args[1], "-") == 0)
	{
		path = get_env_value(*env, "OLDPWD");
		ft_putendl_fd(path, 1);
	}
	else
		path = args[1];
	if (!path || chdir(path) < 0)
	{
		perror("cd");
		return (1);
	}
	getcwd(new_pwd, sizeof(new_pwd));
	set_env_value(env, "OLDPWD", old_pwd);
	set_env_value(env, "PWD", new_pwd);
	return (0);
}
