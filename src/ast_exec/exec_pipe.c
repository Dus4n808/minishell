/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:12 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 16:28:12 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction gère l'exécution du nœud gauche d'un pipe.
 * Elle ferme le côté lecture du pipe, redirige STDOUT, et exécute
 * le sous-arbre gauche.
 *
 * @param pipe_fd Les descripteurs du pipe.
 * @param node Le nœud AST du pipe.
 * @param env Le pointeur vers l'environnement.
 */
static void	node_left(int pipe_fd[2], t_ast *node, t_env **env)
{
	int	exit_code;

	close(pipe_fd[0]);
	dup2(pipe_fd[1], STDOUT_FILENO);
	close(pipe_fd[1]);
	exit_code = exec_ast(node->left, env);
	garbage_collector(NULL, NULL, 1);
	free_env_list(*env);
	exit(exit_code);
}

/**
 * @brief Cette fonction gère l'exécution du nœud droit d'un pipe.
 * Elle ferme le côté écriture du pipe, redirige STDIN, et exécute
 * le sous-arbre droit.
 *
 * @param pipe_fd Les descripteurs du pipe.
 * @param node Le nœud AST du pipe.
 * @param env Le pointeur vers l'environnement.
 */
static void	node_right(int pipe_fd[2], t_ast *node, t_env **env)
{
	int	exit_code;

	close(pipe_fd[1]);
	dup2(pipe_fd[0], STDIN_FILENO);
	close(pipe_fd[0]);
	exit_code = exec_ast(node->right, env);
	garbage_collector(NULL, NULL, 1);
	free_env_list(*env);
	exit(exit_code);
}

/**
 * @brief Cette fonction gère le processus parent lors d'un pipe.
 * Elle ferme les descripteurs du pipe et attend la fin des deux
 * processus enfants.
 *
 * @param pipe_fd Les descripteurs du pipe.
 * @param pid_left L'identifiant du processus gauche.
 * @param pid_right L'identifiant du processus droit.
 * @param status Le pointeur vers le statut de sortie.
 */
static void	parent_process(int pipe_fd[2], int pid_left,
		int pid_right, int *status)
{
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	waitpid(pid_left, NULL, 0);
	waitpid(pid_right, status, 0);
}

/**
 * @brief Cette fonction tue et attend un processus enfant en cas
 * d'erreur, après avoir fermé les descripteurs du pipe.
 *
 * @param pid L'identifiant du processus à tuer.
 * @param pipe_fd Les descripteurs du pipe.
 * @return int Retourne 1 pour indiquer une erreur.
 */
static int	kill_and_wait(pid_t pid, int pipe_fd[2])
{
	close(pipe_fd[0]);
	close(pipe_fd[1]);
	kill(pid, SIGKILL);
	waitpid(pid, NULL, 0);
	return (1);
}

/**
 * @brief Cette fonction exécute un pipe en créant deux processus
 * enfants pour les sous-arbres gauche et droit, en gérant les
 * redirections et en retournant le statut de sortie.
 *
 * @param node Le nœud AST du pipe.
 * @param env Le pointeur vers l'environnement.
 * @return int Le statut de sortie du pipe.
 */
int	exec_pipe(t_ast *node, t_env **env)
{
	int		pipe_fd[2];
	pid_t	pid_left;
	pid_t	pid_right;
	int		status;

	if (pipe(pipe_fd) == -1)
		return (perror("pipe"), 1);
	pid_left = fork();
	if (pid_left == -1)
		return (close(pipe_fd[0]), close(pipe_fd[1]), 1);
	if (pid_left == 0)
		node_left(pipe_fd, node, env);
	pid_right = fork();
	if (pid_right == -1)
		return (kill_and_wait(pid_left, pipe_fd));
	if (pid_right == 0)
		node_right(pipe_fd, node, env);
	parent_process(pipe_fd, pid_left, pid_right, &status);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	else if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (0);
}
