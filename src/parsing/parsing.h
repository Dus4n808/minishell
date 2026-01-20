/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 13:12:36 by marguima          #+#    #+#             */
/*   Updated: 2026/01/02 13:12:37 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

int	is_binary_op(int type);
int	check_syntax(t_token *tokens);
int	check_redir(t_token *tokens);
int	check_operator(t_token *tokens);
int	check_token(t_token *tmp, int *parenthesis_count);

#endif
