/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_redir.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:02 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 15:51:42 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction applique une redirection d'entrée en ouvrant
 * le fichier spécifié et en redirigeant STDIN vers ce descripteur.
 *
 * @param file Le nom du fichier pour la redirection d'entrée.
 * @return int 0 en cas de succès, 1 en cas d'erreur.
 */
static int	redir_in(char *file)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		perror(file);
		return (1);
	}
	if (dup2(fd, STDIN_FILENO) == -1)
	{
		perror("dup2");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

/**
 * @brief Cette fonction applique une redirection de sortie en ouvrant
 * ou créant le fichier spécifié et en redirigeant STDOUT vers ce
 * descripteur, en mode truncation.
 *
 * @param file Le nom du fichier pour la redirection de sortie.
 * @return int 0 en cas de succès, 1 en cas d'erreur.
 */
static int	redir_out(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror(file);
		return (1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		perror("dup2");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

/**
 * @brief Cette fonction applique une redirection de sortie en mode
 * append en ouvrant ou créant le fichier spécifié et en redirigeant
 * STDOUT vers ce descripteur.
 *
 * @param file Le nom du fichier pour la redirection de sortie en
 * append.
 * @return int 0 en cas de succès, 1 en cas d'erreur.
 */
static int	redir_append(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		perror(file);
		return (1);
	}
	if (dup2(fd, STDOUT_FILENO) == -1)
	{
		perror("dup2");
		close(fd);
		return (1);
	}
	close(fd);
	return (0);
}

/**
 * @brief Cette fonction applique toutes les redirections d'une
 * commande en parcourant la liste des redirections et en appelant
 * la fonction appropriée pour chaque type.
 *
 * @param cmd La structure de commande contenant les redirections.
 * @return int 0 en cas de succès, 1 en cas d'erreur lors d'une
 * redirection.
 */
int	apply_redir(t_cmd *cmd)
{
	t_redir	*tmp;

	if (!cmd || !cmd->redirs)
		return (0);
	tmp = cmd->redirs;
	while (tmp)
	{
		if (tmp->type == REDIR_IN)
		{
			if (redir_in(tmp->file) == 1)
				return (1);
		}
		else if (tmp->type == REDIR_OUT)
		{
			if (redir_out(tmp->file) == 1)
				return (1);
		}
		else if (tmp->type == REDIR_APPEND)
		{
			if (redir_append(tmp->file) == 1)
				return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}
