/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   built_in.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:09:28 by marguima          #+#    #+#             */
/*   Updated: 2026/01/06 17:18:13 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILT_IN_H
# define BUILT_IN_H

// UTILS
void	set_env_value(t_env **env, char *key, char *value);
bool	syntax_ok(char *key);

// BUILT INS
int		bi_cd(char **args, t_env **env);
int		bi_echo(char **args);
int		bi_env(t_env *env);
int		bi_exit(char **args, t_env **env);
int		bi_export(char **args, t_env **env);
int		bi_pwd(void);
int		bi_unset(char **args, t_env **env);

#endif
