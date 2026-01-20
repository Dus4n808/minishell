/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:11:09 by marguima          #+#    #+#             */
/*   Updated: 2026/01/06 17:25:01 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Vérifie si un type de token est un opérateur binaire.
 *
 * @param type Type du token à vérifier
 * @return 1 si c'est un opérateur binaire (|, &&, ||), 0 sinon
 */
int	is_binary_op(int type)
{
	return (type == TOKEN_PIPE || type == TOKEN_LOGICAL_AND
		|| type == TOKEN_LOGICAL_OR);
}

/**
 * @brief Vérifie la validité d'un token et gère le compteur de parenthèses.
 *
 * Effectue les vérifications selon le type de token:
 *  - Opérateur binaire: vérifie avec check_operator
 *  - Redirection: vérifie avec check_redir
 *  - Parenthèse ouvrante: incrémente le compteur
 *  - Parenthèse fermante: décrémente le compteur
 *
 * @param tmp Token à vérifier
 * @param parenthesis_count Pointeur vers le compteur de parenthèses
 * @return 1 si valide, 0 en cas d'erreur de syntaxe
 */
int	check_token(t_token *tmp, int *parenthesis_count)
{
	if (is_binary_op(tmp->type))
	{
		if (!check_operator(tmp))
			return (0);
	}
	else if (tmp->type >= TOKEN_REDIRECT_IN && tmp->type <= TOKEN_HEREDOC)
	{
		if (!check_redir(tmp))
			return (0);
	}
	else if (tmp->type == TOKEN_PARENTHESE_OPEN)
		(*parenthesis_count)++;
	else if (tmp->type == TOKEN_PARENTHESE_CLOSE)
		(*parenthesis_count)--;
	return (1);
}

/**
 * @brief Vérifie la syntaxe complète d'une liste de tokens.
 *
 * Parcourt la liste de tokens et effectue les vérifications suivantes:
 *  - Aucun opérateur binaire en début de ligne
 *  - Chaque opérateur binaire suivi d'un token valide
 *  - Chaque redirection suivie d'un TOKEN_WORD
 *  - Parenthèses correctement équilibrées
 * Affiche des messages d'erreur appropriés en cas d'échec.
 *
 * @param tokens Liste de tokens à vérifier
 * @return 1 si la syntaxe est valide, 0 sinon
 */
int	check_syntax(t_token *tokens)
{
	t_token	*tmp;
	int		parenthesis_count;

	tmp = tokens;
	parenthesis_count = 0;
	if (tmp && is_binary_op(tmp->type))
	{
		ft_putstr_fd("Minishell: syntax error near unexpected token '", 2);
		ft_putstr_fd(tmp->value, 2);
		ft_putstr_fd("'\n", 2);
		return (0);
	}
	while (tmp)
	{
		if (!check_token(tmp, &parenthesis_count))
			return (0);
		tmp = tmp->next;
	}
	if (parenthesis_count != 0)
	{
		ft_putstr_fd("Minishell: syntax error: unclosed parenthesis\n", 2);
		return (0);
	}
	return (1);
}

/**
 * @brief Vérifie qu'une redirection est suivie d'un nom de fichier valide.
 *
 * Contrôle que le token de redirection (<, >, >>, <<) est suivi d'un TOKEN_WORD.
 * Affiche un message d'erreur approprié si:
 *  - Le token suivant est manquant (newline)
 *  - Le token suivant n'est pas un TOKEN_WORD
 *
 * @param tokens Token de redirection à vérifier
 * @return 1 si valide, 0 sinon
 */
int	check_redir(t_token *tokens)
{
	if (!tokens->next)
	{
		ft_putstr_fd("Minishel: syntax error near"
			"unexpected token 'newline'", 2);
		ft_putstr_fd("\n", 2);
		return (0);
	}
	if (tokens->next->type != TOKEN_WORD)
	{
		ft_putstr_fd("Minishell: syntax error near unexpected token '", 2);
		ft_putstr_fd(tokens->next->value, 2);
		ft_putstr_fd("'\n", 2);
		return (0);
	}
	return (1);
}

/**
 * @brief Vérifie qu'un opérateur binaire est suivi d'un token valide.
 *
 * Contrôle que l'opérateur binaire (|, &&, ||) est suivi d'un token approprié.
 * Affiche un message d'erreur si le token suivant:
 *  - Est manquant (fin de ligne)
 *  - Est un autre opérateur binaire
 *  - Est une parenthèse fermante
 *
 * @param tokens Token d'opérateur à vérifier
 * @return 1 si valide, 0 sinon
 */
int	check_operator(t_token *tokens)
{
	if (!tokens->next)
	{
		ft_putstr_fd("Minishell: parse error near '", 2);
		ft_putstr_fd(tokens->value, 2);
		ft_putstr_fd("'\n", 2);
		return (0);
	}
	if (is_binary_op(tokens->next->type))
	{
		ft_putstr_fd("Minishell: parse error near '", 2);
		ft_putstr_fd(tokens->next->value, 2);
		ft_putstr_fd("'\n", 2);
		return (0);
	}
	if (tokens->next->type == TOKEN_PARENTHESE_CLOSE)
	{
		ft_putstr_fd("Minishell: parse error near ')", 2);
		return (0);
	}
	return (1);
}
