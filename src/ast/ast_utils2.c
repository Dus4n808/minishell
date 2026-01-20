/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:30 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 13:28:41 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction utilitaire convertit un type de token en type
 * de nœud AST. Elle mappe les tokens logiques et de pipe aux types
 * de nœuds correspondants pour la construction de l'arbre.
 *
 * @param type Le type de token à convertir (TOKEN_LOGICAL_AND,
 * TOKEN_LOGICAL_OR, ou TOKEN_PIPE).
 * @return t_node_type Le type de nœud AST correspondant (NODE_AND,
 * NODE_OR, ou NODE_PIPE).
 */
t_node_type	get_node_type(t_token_type type)
{
	if (type == TOKEN_LOGICAL_AND)
		return (NODE_AND);
	if (type == TOKEN_LOGICAL_OR)
		return (NODE_OR);
	return (NODE_PIPE);
}

/**
 * @brief Cette fonction convertit un type de token de redirection en
 * type de redirection AST. Elle mappe les différents tokens de
 * redirection aux types de redirection appropriés.
 *
 * @param type Le type de token de redirection (TOKEN_REDIRECT_IN,
 * TOKEN_REDIRECT_OUT, TOKEN_REDIRECT_APPEND, ou TOKEN_HEREDOC).
 * @return t_redir_type Le type de redirection correspondant (REDIR_IN,
 * REDIR_OUT, REDIR_APPEND, ou REDIR_HEREDOC).
 */
t_redir_type	get_redir_type(t_token_type type)
{
	if (type == TOKEN_REDIRECT_IN)
		return (REDIR_IN);
	if (type == TOKEN_REDIRECT_OUT)
		return (REDIR_OUT);
	if (type == TOKEN_REDIRECT_APPEND)
		return (REDIR_APPEND);
	return (REDIR_HEREDOC);
}
