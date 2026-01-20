/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marguima <marguima@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 16:02:10 by marguima          #+#    #+#             */
/*   Updated: 2025/12/30 21:36:12 by marguima         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

// Local libs
# include "../libft/libft.h"
# include "../src/env/env.h"
# include "../src/tokenisation/tokens.h"
# include "../src/parsing/parsing.h"
# include "../src/expension/expension.h"
# include "../src/built_in/built_in.h"
# include "../src/ast/ast.h"
# include "../src/ast_exec/ast_exec.h"

// Libs C
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <limits.h>
# include <fcntl.h>
# include <signal.h>
# include <dirent.h>
# include <string.h>
# include <termios.h>
# include <term.h>
# include <sys/stat.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>

extern int	g_signal;

#endif
