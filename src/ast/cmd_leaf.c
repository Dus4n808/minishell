/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_leaf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:36 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 13:30:42 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Cette fonction ajoute une redirection à la liste des
 * redirections d'une commande. Elle crée un nouveau nœud de
 * redirection, copie le nom du fichier, et l'ajoute à la fin de la
 * liste chaînée.
 *
 * @param cmd La structure de commande où ajouter la redirection.
 * @param type Le type de token de redirection.
 * @param filename Le nom du fichier pour la redirection.
 */
void	add_redir_to_list(t_cmd *cmd, t_token_type type, char *filename)
{
	t_redir	*new_redir;
	t_redir	*tmp;

	new_redir = malloc(sizeof(t_redir));
	if (!new_redir)
		return ;
	new_redir->type = get_redir_type(type);
	new_redir->file = ft_strdup(filename);
	new_redir->next = NULL;
	if (!cmd->redirs)
		cmd->redirs = new_redir;
	else
	{
		tmp = cmd->redirs;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new_redir;
	}
}

/**
 * @brief Cette fonction ajoute un argument à la liste d'arguments
 * d'une commande. Elle agrandit le tableau d'arguments et copie la
 * valeur fournie.
 *
 * @param cmd La structure de commande où ajouter l'argument.
 * @param value La valeur de l'argument à ajouter.
 * @return int 1 en cas de succès, 0 en cas d'échec d'allocation.
 */
int	add_arg(t_cmd *cmd, char *value)
{
	char	**new_tab;
	int		len;
	int		i;

	i = 0;
	len = 0;
	while (cmd->args && cmd->args[len])
		len++;
	new_tab = malloc(sizeof(char *) * (len + 2));
	if (!new_tab)
		return (0);
	while (i < len)
	{
		new_tab[i] = cmd->args[i];
		i++;
	}
	new_tab[i] = ft_strdup(value);
	new_tab[i + 1] = NULL;
	if (cmd->args)
		free(cmd->args);
	cmd->args = new_tab;
	return (1);
}

/**
 * @brief Cette fonction traite une redirection dans la liste de
 * tokens. Elle ajoute la redirection à la commande, libère les
 * tokens associés, et retourne le token suivant.
 *
 * @param cmd La structure de commande.
 * @param tokens Le token de redirection à traiter.
 * @return t_token* Le token suivant dans la liste.
 */
static t_token	*process_redir(t_cmd *cmd, t_token *tokens)
{
	t_token	*tmp;
	t_token	*next;

	if (tokens->next)
	{
		add_redir_to_list(cmd, tokens->type, tokens->next->value);
		tmp = tokens->next;
		next = tmp->next;
		free_current_token(tmp);
		free_current_token(tokens);
		return (next);
	}
	next = tokens->next;
	free_current_token(tokens);
	return (next);
}

/**
 * @brief Cette fonction crée une feuille de commande (nœud AST de
 * type NODE_CMD) à partir d'une liste de tokens. Elle traite les
 * arguments et les redirections, libérant les tokens au fur et à
 * mesure.
 *
 * @param tokens La liste chaînée des tokens représentant la commande.
 * @return t_ast* Le nœud AST de commande créé, ou NULL en cas
 * d'échec.
 */
t_ast	*create_cmd_leaf(t_token *tokens)
{
	t_ast	*node;
	t_token	*next;

	node = creat_node();
	if (!node)
		return (NULL);
	while (tokens)
	{
		if (tokens->type >= TOKEN_REDIRECT_IN && tokens->type <= TOKEN_HEREDOC)
			tokens = process_redir(node->cmd, tokens);
		else if (tokens->type == TOKEN_WORD)
		{
			add_arg(node->cmd, tokens->value);
			next = tokens->next;
			free_current_token(tokens);
			tokens = next;
		}
		else
		{
			next = tokens->next;
			free_current_token(tokens);
			tokens = next;
		}
	}
	return (node);
}
