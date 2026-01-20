/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/05 11:59:45 by marguima          #+#    #+#             */
/*   Updated: 2026/01/06 18:20:52 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal = 0;

/**
 * @brief Traite une ligne de commande complète
 *
 * Effectue la tokenisation, l'expansion des variables, la vérification
 * syntaxique, la construction de l'AST et l'exécution.
 *
 * @param line La ligne de commande à traiter
 * @param my_env Pointeur vers la liste des variables d'environnement
 * @param exit_status Le code de sortie de la commande précédente
 * @return Le nouveau code de sortie après exécution
 */
int	process_line(char *line, t_env **my_env, int exit_status)
{
	t_token	*tokens;
	t_ast	*tree;

	tokens = tokenize_input(line);
	expand_variables(tokens, *my_env, exit_status);
	if (check_syntax(tokens))
	{
		tree = build_ast(tokens);
		tokens = NULL;
		garbage_collector(tree, tokens, 0);
		if (scan_tree_heredoc(tree) == 0)
		{
			exit_status = exec_ast(tree, my_env);
			(*my_env)->last_status = exit_status;
		}
		cleanup_heredoc(tree);
		free_ast(tree);
	}
	else
		free_tokens(&tokens);
	garbage_collector(NULL, NULL, 2);
	return (exit_status);
}

void	display_welcome(void)
{
	printf("%*s\033[34;01m     M I N I   \033[0m\n", 30, "");
	printf("%*s\033[35;01m    S H E L L\033[0m\n", 30, "");
	printf("%*s\033[31;01mdufama & marguima\033[0m\n", 30, "");
	printf("%*s\033[36;01m   _  _  _____   \033[0m\n", 30, "");
	printf("%*s\033[32;01m  | || ||__   |  \033[0m\n", 30, "");
	printf("%*s\033[33;01m  | || |_  )  |  \033[0m\n", 30, "");
	printf("%*s\033[36;01m  |__   _|/  /   \033[0m\n", 30, "");
	printf("%*s\033[34;01m     | | /  /__  \033[0m\n", 30, "");
	printf("%*s\033[35;01m     |_||______| \033[0m\n", 30, "");
	printf("%*s\033[36;01m    Lausanne 2025 \033[0m\n\n", 30, "");
}

static void	exit_sig(int *exit_status, t_env **env)
{
	if (g_signal != 0)
	{
		(*env)->last_status = 128 + g_signal;
		*exit_status = (*env)->last_status;
		g_signal = 0;
	}
}

static void	upd_env(t_env **env)
{
	t_env	*tmp;
	int		i;
	char	*new_lvl;

	if (!env || !*env)
		return ;
	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "SHLVL") == 0)
		{
			i = ft_atoi(tmp->value);
			new_lvl = ft_itoa(i + 1);
			if (!new_lvl)
				return ;
			free(tmp->value);
			tmp->value = new_lvl;
			return ;
		}
		tmp = tmp->next;
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_env	*my_env;
	char	*line;
	int		exit_status;

	(void) argc;
	(void) argv;
	signal(SIGINT, handler_sigint);
	signal(SIGQUIT, SIG_IGN);
	my_env = init_env_list(envp);
	upd_env(&my_env);
	exit_status = 0;
	display_welcome();
	while (1)
	{
		line = readline("Minishell : ");
		exit_sig(&exit_status, &my_env);
		if (!line)
			break ;
		add_history(line);
		exit_status = process_line(line, &my_env, exit_status);
		free(line);
	}
	free_env_list(my_env);
	rl_clear_history();
	return (exit_status);
}
