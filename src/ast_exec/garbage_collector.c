/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   garbage_collector.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:27 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 16:32:27 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction gère les descripteurs de fichiers sauvegardés
 * pour STDIN et STDOUT. En mode 0, elle sauvegarde les FDs ; en mode
 * 1, elle les ferme.
 *
 * @param fd1 Le descripteur pour STDIN.
 * @param fd2 Le descripteur pour STDOUT.
 * @param mode Le mode d'opération (0 pour sauvegarder, 1 pour fermer).
 */
void	clean_fds(int fd1, int fd2, int mode)
{
	static int	saved_stdin = -1;
	static int	saved_stdout = -1;

	if (mode == 0)
	{
		saved_stdin = fd1;
		saved_stdout = fd2;
	}
	else if (mode == 1)
	{
		if (saved_stdin != -1)
			close(saved_stdin);
		if (saved_stdout != -1)
			close(saved_stdout);
		saved_stdin = -1;
		saved_stdout = -1;
	}
}

/**
 * @brief Cette fonction gère la libération de la mémoire pour l'AST et les
 * tokens. En mode 0, elle stocke les pointeurs ; en mode 1, elle les
 * libère ; en mode 2, elle les réinitialise sans libérer.
 *
 * @param ast Le pointeur vers l'AST.
 * @param tokens Le pointeur vers la liste de tokens.
 * @param mode Le mode d'opération (0 pour stocker, 1 pour libérer,
 * 2 pour réinitialiser).
 */
void	garbage_collector(t_ast *ast, t_token *tokens, int mode)
{
	static t_ast	*current_ast = NULL;
	static t_token	*current_tokens = NULL;

	if (mode == 0)
	{
		current_ast = ast;
		current_tokens = tokens;
	}
	else if (mode == 1)
	{
		if (current_ast)
			free_ast(current_ast);
		if (current_tokens)
			free_tokens(&current_tokens);
		current_ast = NULL;
		current_tokens = NULL;
		clean_fds(0, 0, 1);
	}
	else if (mode == 2)
	{
		current_ast = NULL;
		current_tokens = NULL;
	}
}
