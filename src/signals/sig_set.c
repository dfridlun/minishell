/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sig_set.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 16:29:08 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/17 18:47:02 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_signal(int sig, void (*handler), int flags)
{
	struct sigaction	sa;

	sa.sa_handler = handler;
	sa.sa_flags = flags;
	sigemptyset(&sa.sa_mask);
	sigaction(sig, &sa, NULL);
}

void	setup_signal_exec_parent(void)
{
	g_signal = 1;
	set_signal(SIGINT, SIG_IGN, 0);
	set_signal(SIGQUIT, SIG_IGN, 0);
	set_signal(SIGPIPE, SIG_DFL, 0);
}

void	sigint_exec(int signo)
{
	(void)signo;
	g_signal = 1;
	ft_putchar_fd('\n', STDOUT_FILENO);
	rl_on_new_line();
	rl_replace_line("", 0);
}

void	setup_signal_pipe(void)
{
	g_signal = 1;
	set_signal(SIGINT, sigint_exec, 0);
	set_signal(SIGQUIT, SIG_IGN, 0);
	set_signal(SIGPIPE, SIG_DFL, 0);
}
