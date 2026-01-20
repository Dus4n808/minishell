/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_heredoc.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:56 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 17:42:56 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction termine le processus d'hérédoc en restaurant
 * l'entrée standard et fermant le descripteur sauvegardé.
 *
 * @param backup Le descripteur de fichier sauvegardé pour STDIN.
 * @param ret Le code de retour à renvoyer.
 * @return int Le code de retour fourni.
 */
static int	end_heredoc(int backup, int ret)
{
	dup2(backup, STDIN_FILENO);
	close(backup);
	return (ret);
}

/**
 * @brief Cette fonction remplit un fichier d'heredoc en lisant des
 * lignes depuis l'entrée standard jusqu'à ce que le limiteur soit
 * atteint. Elle gère les signaux et restaure STDIN à la fin.
 *
 * @param fd Le descripteur de fichier où écrire les lignes.
 * @param limiter La chaîne qui marque la fin de l'heredoc.
 * @return int 0 en cas de succès, 1 en cas d'interruption ou d'erreur.
 */
int	fill_heredoc(int fd, char *limiter)
{
	char	*line;
	int		stdin_backup;

	stdin_backup = dup(STDIN_FILENO);
	signal(SIGINT, handler_heredoc);
	while (1)
	{
		line = readline("heredoc> ");
		if (!line)
			return (end_heredoc(stdin_backup, g_signal == 2));
		if (ft_strcmp(line, limiter) == 0)
		{
			free(line);
			break ;
		}
		ft_putstr_fd(line, fd);
		ft_putstr_fd("\n", fd);
		free(line);
	}
	return (end_heredoc(stdin_backup, 0));
}

/**
 * @brief Cette fonction génère un nom unique pour un fichier
 * d'heredoc temporaire en utilisant un compteur statique.
 *
 * @return char* Le nom du fichier généré, ou NULL en cas d'échec.
 */
char	*create_heredoc_name(void)
{
	static int	i = 0;
	char		*num;
	char		*name;

	num = ft_itoa(i);
	name = ft_strjoin(".heredoc_", num);
	free(num);
	i++;
	return (name);
}

/**
 * @brief Cette fonction traite une redirection d'heredoc en créant
 * un fichier temporaire, le remplissant avec l'entrée utilisateur,
 * et modifiant la redirection pour pointer vers ce fichier.
 *
 * @param redir La structure de redirection à traiter.
 * @return int 0 en cas de succès, 1 en cas d'erreur.
 */
int	process_heredoc(t_redir *redir)
{
	int		fd;
	char	*filename;

	filename = create_heredoc_name();
	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd == -1)
	{
		free(filename);
		return (1);
	}
	if (fill_heredoc(fd, redir->file) == 1)
	{
		close(fd);
		unlink(filename);
		free(filename);
		return (1);
	}
	close(fd);
	free(redir->file);
	redir->file = filename;
	redir->type = REDIR_IN;
	return (0);
}
