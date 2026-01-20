/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin_redir.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:05 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 17:18:25 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction vérifie si la commande donnée est une
 * commande builtin en comparant le premier argument avec la liste
 * des builtins supportés.
 *
 * @param args Le tableau d'arguments de la commande.
 * @return int 1 si c'est un builtin, 0 sinon.
 */
int	is_builtin(char **args)
{
	if (ft_strcmp(args[0], "echo") == 0)
		return (1);
	else if (ft_strcmp(args[0], "pwd") == 0)
		return (1);
	else if (ft_strcmp(args[0], "cd") == 0)
		return (1);
	else if (ft_strcmp(args[0], "env") == 0)
		return (1);
	else if (ft_strcmp(args[0], "export") == 0)
		return (1);
	else if (ft_strcmp(args[0], "unset") == 0)
		return (1);
	else if (ft_strcmp(args[0], "exit") == 0)
		return (1);
	else
		return (0);
}

/**
 * @brief Cette fonction exécute une commande builtin en appelant la
 * fonction appropriée selon le nom de la commande.
 *
 * @param args Le tableau d'arguments de la commande.
 * @param env Le pointeur vers l'environnement.
 * @param status Le statut de sortie précédent.
 * @return int Le statut de sortie de la commande builtin.
 */
int	exec_builtin(char **args, t_env **env)
{
	if (ft_strcmp(args[0], "echo") == 0)
		return (bi_echo(args));
	else if (ft_strcmp(args[0], "pwd") == 0)
		return (bi_pwd());
	else if (ft_strcmp(args[0], "cd") == 0)
		return (bi_cd(args, env));
	else if (ft_strcmp(args[0], "env") == 0)
		return (bi_env(*env));
	else if (ft_strcmp(args[0], "export") == 0)
		return (bi_export(args, env));
	else if (ft_strcmp(args[0], "unset") == 0)
		return (bi_unset(args, env));
	else if (ft_strcmp(args[0], "exit") == 0)
		return (bi_exit(args, env));
	return (0);
}

/**
 * @brief Cette fonction exécute une commande builtin avec gestion
 * des redirections. Elle sauvegarde les descripteurs, applique les
 * redirections, exécute le builtin, puis restaure les descripteurs.
 *
 * @param cmd La structure de commande à exécuter.
 * @param env Le pointeur vers l'environnement.
 * @return int Le statut de sortie de l'exécution.
 */
int	exec_builtin_redir(t_cmd *cmd, t_env **env)
{
	int	saved_stdout;
	int	saved_stdin;
	int	status;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	clean_fds(saved_stdin, saved_stdout, 0);
	if (apply_redir(cmd) == 1)
	{
		clean_fds(0, 0, 1);
		return (1);
	}
	status = exec_builtin(cmd->args, env);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	clean_fds(0, 0, 1);
	return (status);
}
