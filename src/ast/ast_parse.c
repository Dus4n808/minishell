/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:21 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 13:25:39 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

//fonction parse ast qui va parcourir les tokens pour chercher
//le point de coupe par exemple le dernier && ou ||
// si pas trouvé va chercher le suivant dans l'ordre des priorité
//parse_ast(t_token *tokens)

//la reucrsion va permettre de rappeler notre fonction
//parse_ast sur le node de gauche et de droite

/**
 * @brief Cette fonction cherche l'opérateur de priorité le plus bas
 * dans la liste des tokens, en ignorant ceux à l'intérieur des
 * parenthèses. Elle priorise les opérateurs logiques && et ||,
 * en retournant le dernier trouvé
 *
 * @param tokens La liste chaînée des tokens à analyser.
 * @return t_token* Le token correspondant à l'opérateur de priorité
 * la plus basse, ou NULL si aucun n'est trouvé.
 */
t_token	*find_low_priority(t_token *tokens)
{
	t_token	*current;
	t_token	*target;
	int		bracket;

	current = tokens;
	target = NULL;
	bracket = 0;
	while (current)
	{
		if (current->type == TOKEN_PARENTHESE_OPEN)
			bracket++;
		else if (current->type == TOKEN_PARENTHESE_CLOSE)
			bracket--;
		if (bracket == 0)
		{
			if (current->type == TOKEN_LOGICAL_AND
				|| current->type == TOKEN_LOGICAL_OR)
				target = current;
		}
		current = current->next;
	}
	return (target);
}

/**
 * @brief Cette fonction cherche le dernier opérateur pipe (|)
 * dans la liste des tokens, en ignorant ceux à l'intérieur des
 * parenthèses. Elle retourne le plus à droite pour respecter
 * l'ordre d'exécution des pipelines.
 *
 * @param tokens La liste chaînée des tokens à analyser.
 * @return t_token* Le dernier token pipe trouvé, ou NULL si aucun
 * n'est présent.
 */
t_token	*find_last_pipe(t_token *tokens)
{
	t_token	*current;
	t_token	*target;
	int		bracket;

	current = tokens;
	target = NULL;
	bracket = 0;
	while (current)
	{
		if (current->type == TOKEN_PARENTHESE_OPEN)
			bracket++;
		else if (current->type == TOKEN_PARENTHESE_CLOSE)
			bracket--;
		if (bracket == 0)
		{
			if (current->type == TOKEN_PIPE)
				target = current;
		}
		current = current->next;
	}
	return (target);
}

/**
 * @brief Cette fonction construit un nœud AST pour un opérateur
 * binaire (comme &&, || ou |). Elle divise la liste de tokens
 * autour de l'opérateur, construit récursivement les sous-arbres
 * gauche et droit, puis libère l'opérateur.
 *
 * @param tokens La liste chaînée des tokens, modifiée pour contenir
 * la partie gauche.
 * @param op Le token opérateur autour duquel diviser.
 * @return t_ast* Le nœud AST créé, ou NULL en cas d'échec
 * d'allocation.
 */
static t_ast	*build_operator(t_token *tokens, t_token *op)
{
	t_ast	*node;
	t_token	*right_part;

	node = new_ast_node(get_node_type(op->type));
	if (!node)
		return (NULL);
	right_part = op->next;
	split_list(tokens, op);
	node->left = build_ast(tokens);
	node->right = build_ast(right_part);
	if (op->value)
		free(op->value);
	free(op);
	return (node);
}

/**
 * @brief Cette fonction gère les expressions encapsulées dans des
 * parenthèses. Elle extrait le contenu interne, supprime les
 * parenthèses de la liste de tokens, puis construit récursivement
 * l'AST sur la partie interne.
 *
 * @param tokens La liste chaînée des tokens commençant par une
 * parenthèse ouvrante.
 * @return t_ast* Le nœud AST construit pour l'expression interne,
 * ou NULL en cas d'échec.
 */
static t_ast	*gestion_bracket(t_token *tokens)
{
	t_token	*end;
	t_token	*inside;
	t_ast	*node;

	end = tokens;
	while (end->next)
		end = end->next;
	inside = tokens->next;
	split_list(tokens, end);
	free(tokens->value);
	free(end->value);
	free(end);
	free(tokens);
	node = build_ast(inside);
	return (node);
}

/**
 * @brief Cette fonction principale construit l'arbre de syntaxe
 * abstraite (AST) à partir d'une liste de tokens. Elle utilise une
 * approche récursive : cherche d'abord les opérateurs de basse
 * priorité (&&, ||), puis les pipes, et construit les nœuds
 * correspondants. Si aucun opérateur n'est trouvé, elle gère les
 * parenthèses ou crée une feuille de commande.
 *
 * @param tokens La liste chaînée des tokens à analyser.
 * @return t_ast* La racine de l'AST construit, ou NULL si la liste
 * est vide.
 */
t_ast	*build_ast(t_token *tokens)
{
	t_token	*op;

	if (!tokens)
		return (NULL);
	op = find_low_priority(tokens);
	if (!op)
		op = find_last_pipe(tokens);
	if (op)
		return (build_operator(tokens, op));
	if (is_encapsulated(tokens))
		return (gestion_bracket(tokens));
	return (create_cmd_leaf(tokens));
}
