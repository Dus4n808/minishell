/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:13 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 11:49:24 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction nettoie les ressources et termine le
 * processus enfant avec le code spécifié.
 *
 * @param env Le pointeur vers l'environnement à libérer.
 * @param path Le chemin à libérer s'il existe.
 * @param code Le code de sortie.
 */
void	cleanup_and_exit(t_env **env, char *path, int code)
{
	if (path)
		free(path);
	garbage_collector(NULL, NULL, 1);
	free_env_list(*env);
	exit(code);
}

/**
 * @brief Cette fonction affiche un message d'erreur pour une
 * commande non trouvée et termine le processus.
 *
 * @param cmd La structure de commande.
 * @param env Le pointeur vers l'environnement.
 */
static void	cmd_not_found(t_cmd *cmd, t_env **env)
{
	ft_putstr_fd("Minishell : ", 2);
	ft_putstr_fd(cmd->args[0], 2);
	ft_putstr_fd(" : command not found\n", 2);
	cleanup_and_exit(env, NULL, 127);
}

/**
 * @brief Cette fonction exécute la logique du processus enfant :
 * applique les redirections, trouve le chemin, et exécute la
 * commande avec execve.
 *
 * @param cmd La structure de commande à exécuter.
 * @param env Le pointeur vers l'environnement.
 */
static void	execute_child(t_cmd *cmd, t_env **env)
{
	char	*path;
	char	**env_tab;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (apply_redir(cmd) == 1)
		cleanup_and_exit(env, NULL, 1);
	if (!cmd->args || !cmd->args[0])
		cleanup_and_exit(env, NULL, 0);
	path = find_path(cmd, env);
	if (!path)
		cmd_not_found(cmd, env);
	check_path_status(env, path, cmd->args[0]);
	env_tab = env_list_to_tab(*env);
	if (!env_tab)
		cleanup_and_exit(env, path, 1);
	execve(path, cmd->args, env_tab);
	free_tab(env_tab);
	perror(cmd->args[0]);
	cleanup_and_exit(env, path, 126);
}

/**
 * @brief Cette fonction attend la fin du processus enfant et
 * retourne le statut de sortie approprié.
 *
 * @param pid L'identifiant du processus enfant.
 * @return int Le statut de sortie du processus enfant.
 */
static int	wait_child(pid_t pid)
{
	int	status;

	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	signal(SIGINT, handler_sigint);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
			write(1, "\n", 1);
		return (128 + WTERMSIG(status));
	}
	return (1);
}

/**
 * @brief Cette fonction exécute une commande en vérifiant si c'est
 * un builtin ou en forçant un processus enfant pour les autres
 * commandes.
 *
 * @param cmd La structure de commande à exécuter.
 * @param env Le pointeur vers l'environnement.
 * @return int Le statut de sortie de l'exécution.
 */
int	exec_cmd(t_cmd *cmd, t_env **env)
{
	pid_t	pid;

	if (!cmd)
		return (0);
	if (cmd->args && cmd->args[0] && is_builtin(cmd->args))
		return (exec_builtin_redir(cmd, env));
	pid = fork();
	if (pid == -1)
		return (1);
	if (pid == 0)
		execute_child(cmd, env);
	return (wait_child(pid));
}
