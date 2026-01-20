/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_heredoc2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:59 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 15:49:50 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction scanne les redirections d'une commande pour
 * traiter les heredocs. Elle appelle process_heredoc pour chaque
 * redirection de type REDIR_HEREDOC.
 *
 * @param root La structure de commande à scanner.
 * @return int 0 en cas de succès, 1 en cas d'erreur lors du
 * traitement d'un hérédoc.
 */
int	scan_heredoc(t_cmd *root)
{
	t_redir	*tmp;

	if (!root)
		return (0);
	tmp = root->redirs;
	while (tmp)
	{
		if (tmp->type == REDIR_HEREDOC)
		{
			if (process_heredoc(tmp) == 1)
				return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

/**
 * @brief Cette fonction scanne récursivement l'arbre AST pour
 * traiter tous les heredocs présents dans les commandes. Elle
 * parcourt les nœuds gauche et droit.
 *
 * @param node Le nœud AST à scanner.
 * @return int 0 en cas de succès, 1 en cas d'erreur.
 */
int	scan_tree_heredoc(t_ast *node)
{
	if (!node)
		return (0);
	if (node->type == NODE_CMD)
	{
		if (scan_heredoc(node->cmd) == 1)
			return (1);
	}
	if (scan_tree_heredoc(node->left) == 1)
		return (1);
	if (scan_tree_heredoc(node->right) == 1)
		return (1);
	return (0);
}

/**
 * @brief Cette fonction nettoie les fichiers temporaires d'heredoc
 * en parcourant récursivement l'arbre AST. Elle supprime les
 * fichiers commençant par ".heredoc_".
 *
 * @param tree Le nœud AST à nettoyer.
 */
void	cleanup_heredoc(t_ast *tree)
{
	t_redir	*tmp;

	if (!tree)
		return ;
	if (tree->type == NODE_CMD)
	{
		tmp = tree->cmd->redirs;
		while (tmp)
		{
			if (tmp->type == REDIR_IN
				&& ft_strncmp(tmp->file, ".heredoc_", 9) == 0)
			{
				unlink(tmp->file);
			}
			tmp = tmp->next;
		}
	}
	cleanup_heredoc(tree->left);
	cleanup_heredoc(tree->right);
}
