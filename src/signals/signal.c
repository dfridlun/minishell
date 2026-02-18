/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 16:26:27 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 18:45:36 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigint_handler(int signo)
{
	(void)signo;
	g_signal = 1;
	ft_putchar_fd('\n', STDOUT_FILENO);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	heredoc_sigint_handler(int signo)
{
	(void)signo;
	ft_putchar_fd('\n', STDOUT_FILENO);
	exit(130);
}

void	setup_signals_interactive(void)
{
	set_signal(SIGINT, sigint_handler, 0);
	set_signal(SIGQUIT, SIG_IGN, 0);
}

void	setup_signals_heredoc(void)
{
	set_signal(SIGINT, heredoc_sigint_handler, SA_RESTART);
	set_signal(SIGQUIT, SIG_IGN, 0);
}

void	setup_signals_exec(void)
{
	set_signal(SIGINT, SIG_DFL, 0);
	set_signal(SIGQUIT, SIG_DFL, 0);
	set_signal(SIGPIPE, SIG_DFL, 0);
}
