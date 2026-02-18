/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 15:15:09 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/18 15:54:35 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

int	main(int argc, char **argv, char *envp[])
{
	t_data	shell;
	char	*input;

	if (argc != 1 && argv[1])
		return (0);
	init_shell(&shell, envp);
	while (shell.xstat != NO_MEM)
	{
		setup_signals_interactive();
		g_signal = 0;
		input = readline("minishell> ");
		if (!input)
			clean_and_exit(&shell, NULL, 300 + shell.xstat);
		add_to_history(&shell, input);
		if (g_signal == 1)
			shell.xstat = 130;
		if (!input_handler(&shell, input))
			syntax_error_message(shell.xstat);
		else
			execute_pipeline(shell.cmds, &shell);
		print_err_msg(&shell);
		ft_lstclear(&shell.cmds, free_cmd_node);
		free(input);
	}
	return (shell.xstat);
}
