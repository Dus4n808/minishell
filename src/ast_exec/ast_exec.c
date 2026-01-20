/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:51 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 11:18:08 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction exécute récursivement l'arbre de syntaxe
 * abstraite (AST). Selon le type de nœud, elle appelle la fonction
 * appropriée pour exécuter une commande, un pipe, ou des opérateurs
 * logiques (&& ou ||).
 *
 * @param node Le nœud AST à exécuter.
 * @param env Le pointeur vers l'environnement shell.
 * @return int Le statut de sortie de l'exécution.
 */
int	exec_ast(t_ast *node, t_env **env)
{
	int	exit_status;

	if (!node)
		return (1);
	if (node->type == NODE_CMD)
		return (exec_cmd(node->cmd, env));
	if (node->type == NODE_PIPE)
		return (exec_pipe(node, env));
	if (node->type == NODE_AND)
	{
		exit_status = exec_ast(node->left, env);
		if (exit_status == 0)
			return (exec_ast(node->right, env));
		return (exit_status);
	}
	if (node->type == NODE_OR)
	{
		exit_status = exec_ast(node->left, env);
		if (exit_status != 0)
			return (exec_ast(node->right, env));
		return (exit_status);
	}
	return (0);
}
