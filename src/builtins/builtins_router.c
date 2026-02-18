/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_router.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 19:22:33 by dfridlun          #+#    #+#             */
/*   Updated: 2025/08/10 22:46:25 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(const char *str)
{
	if (ft_strncmp("echo", str, 5) == 0)
		return (1);
	if (ft_strncmp("cd", str, 3) == 0)
		return (1);
	if (ft_strncmp("export", str, 7) == 0)
		return (1);
	if (ft_strncmp("unset", str, 6) == 0)
		return (1);
	if (ft_strncmp("env", str, 4) == 0)
		return (1);
	if (ft_strncmp("exit", str, 5) == 0)
		return (1);
	if (ft_strncmp("history", str, 8) == 0)
		return (1);
	if (ft_strncmp("pwd", str, 4) == 0)
		return (1);
	return (0);
}

int	builtins_redirect(t_data *shell, t_scmd cmds)
{
	int	status;

	status = 0;
	if (ft_strncmp("echo", cmds.full_cmd[0], 5) == 0)
		status = mini_echo(cmds);
	else if (ft_strncmp("cd", cmds.full_cmd[0], 3) == 0)
		status = mini_cd(cmds.full_cmd, &shell->env, shell);
	else if (ft_strncmp("export", cmds.full_cmd[0], 7) == 0)
		status = mini_export(cmds.full_cmd, shell);
	else if (ft_strncmp("unset", cmds.full_cmd[0], 6) == 0)
		status = mini_unset(cmds.full_cmd, &shell->env);
	else if (ft_strncmp("env", cmds.full_cmd[0], 4) == 0)
		status = mini_env(&shell->env, shell, cmds.full_cmd);
	else if (ft_strncmp("exit", cmds.full_cmd[0], 5) == 0)
		status = mini_exit(cmds.full_cmd, shell);
	else if (ft_strncmp("history", cmds.full_cmd[0], 8) == 0)
		status = mini_history(shell);
	else if (ft_strncmp("pwd", cmds.full_cmd[0], 4) == 0)
		status = mini_pwd();
	shell->xstat = status;
	return (status);
}
