/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 12:02:40 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 15:10:42 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

typedef struct s_env
{
	char			*key;
	char			*value;
	int				last_status;
	struct s_env	*next;
}	t_env;

t_env	*new_node(char *str);
t_env	*init_env_list(char **envp);
void	free_env_list(t_env *env);
void	env_addback(t_env **head, t_env *new);
char	*get_env_value(t_env *env, char *key);

#endif
