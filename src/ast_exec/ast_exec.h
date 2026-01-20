/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_exec.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:34:54 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 15:12:47 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AST_EXEC_H
# define AST_EXEC_H

// find path
char	*find_path(t_cmd *cmd, t_env **env);
void	check_path_status(t_env **env, char *path, char *cmd);
//env to tab
char	**env_list_to_tab(t_env *env);
//redir builtin
int		is_builtin(char **args);
int		exec_builtin(char **args, t_env **env);
int		exec_builtin_redir(t_cmd *cmd, t_env **env);

int		exec_ast(t_ast *node, t_env **env);
int		exec_pipe(t_ast *node, t_env **env);
int		exec_cmd(t_cmd *cmd, t_env **env);
int		apply_redir(t_cmd *cmd);
// utils
void	free_tab(char **array);
void	cleanup_and_exit(t_env **env, char *path, int code);
//here_doc
int		fill_heredoc(int fd, char *limiter);
int		scan_heredoc(t_cmd *root);
int		process_heredoc(t_redir *redir);
int		scan_heredoc(t_cmd *root);
int		scan_tree_heredoc(t_ast *node);
void	cleanup_heredoc(t_ast *tree);

//free
void	free_ast(t_ast *node);
void	free_cmd(t_cmd *cmd);
void	free_redir(t_cmd *cmd);
//signaux
void	handler_sigint(int sig);
void	handler_heredoc(int sig);
//garbage collector
void	garbage_collector(t_ast *ast, t_token *tokens, int mode);
void	clean_fds(int fd1, int fd2, int mode);

#endif
