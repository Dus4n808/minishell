/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_ast.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:23 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 16:29:58 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction libère la mémoire des redirections d'une
 * commande, en parcourant la liste chaînée et en libérant chaque
 * nœud et son fichier.
 *
 * @param cmd La structure de commande dont les redirections doivent
 * être libérées.
 */
void	free_redir(t_cmd *cmd)
{
	t_redir	*tmp_redir;
	t_redir	*next_redir;

	if (!cmd || !cmd->redirs)
		return ;
	tmp_redir = cmd->redirs;
	while (tmp_redir)
	{
		next_redir = tmp_redir->next;
		if (tmp_redir->file)
			free(tmp_redir->file);
		free(tmp_redir);
		tmp_redir = next_redir;
	}
	cmd->redirs = NULL;
}

/**
 * @brief Cette fonction libère la mémoire allouée dans la structure
 * de commande, y compris les arguments et les redirections.
 *
 * @param cmd La structure de commande à libérer.
 */
void	free_cmd(t_cmd *cmd)
{
	int		i;

	if (!cmd)
		return ;
	if (cmd->args)
	{
		i = 0;
		while (cmd->args[i])
		{
			free(cmd->args[i]);
			i++;
		}
		free(cmd->args);
	}
	free_redir(cmd);
	free(cmd);
}

/**
 * @brief Cette fonction libère récursivement toute la mémoire
 * allouée dans l'arbre AST, en appelant free_cmd pour les nœuds
 * de commande.
 *
 * @param node Le nœud racine de l'AST à libérer.
 */
void	free_ast(t_ast *node)
{
	if (!node)
		return ;
	free_ast(node->left);
	free_ast(node->right);
	if (node->cmd)
		free_cmd(node->cmd);
	free(node);
}
