/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:12:41 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:12:42 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Vérifie si un caractère est un espace blanc.
 *
 * @param c Caractère à vérifier
 * @return true si c'est un espace ou une tabulation, false sinon
 */
bool	is_whitespace(char c)
{
	return (c == ' ' || c == '\t');
}

/**
 * @brief Vérifie si un caractère est un opérateur ou symbole spécial.
 *
 * @param c Caractère à vérifier
 * @return true si c'est |, (, ), >, ou <, false sinon
 */
bool	is_operator(char c)
{
	return (c == '|' || c == '(' || c == ')' || c == '>' || c == '<');
}

/**
 * @brief Vérifie si la position actuelle contient l'opérateur logique AND.
 *
 * @param str Chaîne de caractères à analyser
 * @param i Position actuelle dans la chaîne
 * @return true si str[i] et str[i+1] forment "&&", false sinon
 */
bool	is_logical_and(char *str, int i)
{
	return (str[i] == '&' && str[i + 1] == '&');
}

/**
 * @brief Vérifie si le caractère suivant est identique au caractère actuel.
 *
 * Utilisé pour détecter les opérateurs doubles: ||, >>, <<, &&.
 *
 * @param line Chaîne de caractères à analyser
 * @param i Position actuelle dans la chaîne
 * @return true si line[i+1] == line[i], false sinon ou en fin de chaîne
 */
bool	next_same_char(char *line, int i)
{
	if (line[i] != '\0' && line[i + 1] != '\0')
		return (line[i + 1] == line[i]);
	return (false);
}
