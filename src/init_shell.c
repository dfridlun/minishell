/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 17:50:13 by meevan-d          #+#    #+#             */
/*   Updated: 2025/09/02 16:33:46 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	init_shell(t_data *shell, char **envp)
{
	shell->cmds = NULL;
	shell->history = NULL;
	shell->env = setup_env(shell, envp);
	shell->pipe_fds = NULL;
	shell->xstat = 0;
	shell->xmsg[0] = '\0';
	shell->cmd_count = 0;
	shell->old_pwd = NULL;
	shell->pid = 0;
	shell->pids = NULL;
	shell->error_fd = -1;
	shell->error_fds = NULL;
}
