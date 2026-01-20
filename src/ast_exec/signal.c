/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dufama <dufama@student.42lausanne.ch>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 11:35:31 by dufama            #+#    #+#             */
/*   Updated: 2026/01/06 17:40:04 by dufama           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/**
 * @brief Gestionnaire du signal SIGINT (Ctrl+C). Intercepte le
 * signal d'interruption, réinitialise la ligne de commande et
 * affiche un nouveau prompt sans quitter le shell.
 *
 * @param sig Le numéro du signal reçu (ignoré).
 */
void	handler_sigint(int sig)
{
	(void)sig;
	g_signal = 2;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

/**
 * @brief Gestionnaire du signal pour les heredocs. Définit le
 * signal global à 130, écrit un retour à la ligne et ferme STDIN
 * pour interrompre la lecture.
 *
 * @param sig Le numéro du signal reçu (ignoré).
 */
void	handler_heredoc(int sig)
{
	(void)sig;
	g_signal = 2;
	write(1, "\n", 1);
	close(STDIN_FILENO);
}
