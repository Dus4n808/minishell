/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenisation_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:13:27 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:13:28 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Crée un nouveau token avec allocation mémoire indépendante.
 *
 * Alloue un nouveau nœud de token et duplique la valeur sur le tas
 * pour garantir que chaque token possède sa propre copie indépendante.
 * Initialise le type, l'état et met le pointeur next à NULL.
 *
 * @param type Type du token à créer
 * @param value Valeur du token (sera dupliquée)
 * @param state État du lexer lors de la création du token
 * @return Pointeur vers le nouveau token, ou NULL en cas d'échec d'allocation
 */
t_token	*create_token(t_token_type type, char *value, t_state state)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->value = ft_strdup(value);
	if (!new->value)
	{
		free(new);
		return (NULL);
	}
	new->type = type;
	new->state = state;
	new->next = NULL;
	return (new);
}

/**
 * @brief Ajoute un token à la fin de la liste chaînée.
 *
 * Si la liste est vide, le nouveau token devient la tête.
 * Sinon, parcourt la liste jusqu'au dernier élément et y ajoute le token.
 * Ne fait rien si le token à ajouter est NULL.
 *
 * @param head Double pointeur vers la tête de la liste
 * @param new Token à ajouter à la fin
 */
void	token_add_back(t_token **head, t_token *new)
{
	t_token	*current;

	if (!new)
		return ;
	if (!*head)
	{
		*head = new;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = new;
}

/**
 * @brief Libère toute la liste chaînée de tokens.
 *
 * Parcourt la liste et libère chaque nœud ainsi que sa valeur.
 * Met le pointeur de la liste à NULL après libération complète.
 *
 * @param tokens Double pointeur vers la liste de tokens à libérer
 */
void	free_tokens(t_token **tokens)
{
	t_token	*tmp;

	if (!tokens || !*tokens)
		return ;
	while (*tokens)
	{
		tmp = (*tokens)->next;
		if ((*tokens)->value)
			free((*tokens)->value);
		free(*tokens);
		*tokens = tmp;
	}
}

/**
 * @brief Change l'état du lexer lors de la rencontre d'une quote ouvrante.
 *
 * Détecte les quotes ouvrantes et modifie l'état du lexer:
 *  - ' (simple quote): passe à l'état SIMPLE_QUOTE
 *  - " (double quote): passe à l'état DOUBLE_QUOTE
 * Incrémente l'index après avoir détecté la quote.
 * La fermeture se gère dans les fonctions states_handle_simple/doublequote.
 *
 * @param data Contexte du lexer contenant l'état et la position actuelle
 */
void	change_state(t_lexer_context *data)
{
	if (data->line[data->i] == '\'')
	{
		data->state = SIMPLE_QUOTE;
		data->i++;
	}
	else if (data->line[data->i] == '"')
	{
		data->state = DOUBLE_QUOTE;
		data->i++;
	}
}
