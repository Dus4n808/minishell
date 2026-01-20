/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:34 by dufama            #+#    #+#             */
/*   Updated: 2026/01/02 11:34:35 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AST_H
# define AST_H

# include "minishell.h"

/* ===========
Structure des données de l'ast
================*/
//ceci permet d'étiquetter les différents noeud de l'arbre
typedef enum e_node_type
{
	NODE_PIPE,
	NODE_AND,
	NODE_OR,
	NODE_CMD
}	t_node_type;

typedef enum e_redir_type
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	REDIR_HEREDOC,
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char			*file;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char	**args;
	t_redir	*redirs;
}	t_cmd;

typedef struct s_ast
{
	t_node_type		type;
	struct s_ast	*left;
	struct s_ast	*right;
	t_cmd			*cmd;
}	t_ast;

//build AST
t_ast			*build_ast(t_token *tokens);
t_token			*find_low_priority(t_token *tokens);
t_token			*find_last_pipe(t_token *tokens);

//utils
t_node_type		get_node_type(t_token_type type);
t_redir_type	get_redir_type(t_token_type type);
void			split_list(t_token *start, t_token *target);
t_ast			*new_ast_node(t_node_type type);
t_ast			*creat_node(void);
int				is_encapsulated(t_token *tokens);
void			free_current_token(t_token *token);

//creation d'une commande
t_ast			*create_cmd_leaf(t_token *tokens);
int				add_arg(t_cmd *cmd, char *value);
void			add_redir_to_list(t_cmd *cmd, t_token_type type,
					char *filename);

#endif
