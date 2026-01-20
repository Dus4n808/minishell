/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:27 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 13:27:45 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction crée un nouveau nœud de l'arbre de syntaxe
 * abstraite (AST) avec le type spécifié. Elle alloue la mémoire
 * nécessaire et initialise les pointeurs à NULL.
 *
 * @param type Le type du nœud AST (par exemple, NODE_CMD, NODE_PIPE,
 * etc.).
 * @return t_ast* Le nœud AST créé, ou NULL en cas d'échec
 * d'allocation mémoire.
 */
t_ast	*new_ast_node(t_node_type type)
{
	t_ast	*node;

	node = malloc(sizeof(t_ast));
	if (!node)
		return (NULL);
	node->type = type;
	node->left = NULL;
	node->right = NULL;
	node->cmd = NULL;
	return (node);
}

/**
 * @brief Cette fonction crée un nœud AST de type commande (NODE_CMD).
 * Elle alloue la mémoire pour le nœud et sa structure de commande,
 * initialisant les listes d'arguments et de redirections à NULL.
 *
 * @return t_ast* Le nœud AST de commande créé, ou NULL en cas
 * d'échec d'allocation mémoire.
 */
t_ast	*creat_node(void)
{
	t_ast	*node;

	node = new_ast_node(NODE_CMD);
	if (!node)
		return (NULL);
	node->cmd = malloc(sizeof(t_cmd));
	if (!node->cmd)
	{
		free(node);
		return (NULL);
	}
	node->cmd->args = NULL;
	node->cmd->redirs = NULL;
	return (node);
}

/**
 * @brief Cette fonction divise une liste chaînée de tokens en deux
 * parties autour d'un token cible. Elle annule le pointeur next du
 * token précédent le cible, séparant ainsi la liste.
 *
 * @param start Le début de la liste de tokens.
 * @param target Le token autour duquel diviser la liste.
 */
void	split_list(t_token *start, t_token *target)
{
	t_token	*tmp;

	if (!start || !target || start == target)
		return ;
	tmp = start;
	while (tmp && tmp->next)
	{
		if (tmp->next == target)
		{
			tmp->next = NULL;
			return ;
		}
		tmp = tmp->next;
	}
}

/**
 * @brief Cette fonction vérifie si la liste de tokens est entièrement
 * encapsulée dans un seul bloc de parenthèses. Elle compte les
 * parenthèses pour s'assurer qu'elles sont équilibrées et que la
 * liste commence et se termine par des parenthèses.
 *
 * @param tokens La liste chaînée des tokens à vérifier.
 * @return int 1 si la liste est encapsulée, 0 sinon.
 */
int	is_encapsulated(t_token *tokens)
{
	t_token	*tmp;
	int		bracket;

	if (!tokens || tokens->type != TOKEN_PARENTHESE_OPEN)
		return (0);
	tmp = tokens;
	bracket = 0;
	while (tmp)
	{
		if (tmp->type == TOKEN_PARENTHESE_OPEN)
			bracket++;
		else if (tmp->type == TOKEN_PARENTHESE_CLOSE)
			bracket--;
		if (bracket == 0 && tmp->next != NULL)
			return (0);
		tmp = tmp->next;
	}
	return (bracket == 0);
}

/**
 * @brief Cette fonction libère la mémoire associée à un token
 * spécifique, y compris sa valeur si elle existe.
 *
 * @param token Le token à libérer.
 */
void	free_current_token(t_token *token)
{
	if (!token)
		return ;
	if (token->value)
		free(token->value);
	free(token);
}
