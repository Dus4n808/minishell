/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expension.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:10:21 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:10:22 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPENSION_H
# define EXPENSION_H

typedef struct s_expension
{
	char	*before;
	char	*key;
	char	*var_value;
	char	*after;
	char	*dollar;
	int		key_len;

}	t_expension;

// UTILS
bool	find_dollar(char *value);
char	*get_var(char *str);
void	init_exp(t_expension *exp, char *value);
void	free_exp(t_expension *exp);
char	*replace_value(t_token *token, t_env *env, int exit_status);

// MAIN FUNCTION
void	expand_variables(t_token *tokens, t_env *env, int exit_status);

#endif