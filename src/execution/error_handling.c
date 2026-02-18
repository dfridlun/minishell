/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 21:01:32 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/18 15:48:01 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

const char	*more_err_msg(t_err type)
{
	if (type == INVALID_IDENTIFIER)
		return ("not a vailid identifier");
	else
		return ("Unknown error");
}

const char	*get_error_msg(t_err type)
{
	if (type == CMD_NOT_FOUND)
		return ("command not found");
	else if (type == PERMISSION_DENIED)
		return ("Permission denied");
	else if (type == NO_SUCH_FILE)
		return ("No such file or directory");
	else if (type == IS_DIRECTORY)
		return ("Is a directory");
	else if (type == NOT_DIRECTORY)
		return ("Not a directory");
	else if (type == FORK_FAILED)
		return ("Resource remporarily unavaible");
	else if (type == PIPE_FAILED)
		return ("broken pipe");
	else if (type == TOO_MANY_ARGS)
		return ("too many arguments");
	else if (type == NUMERIC_ARG_REQ)
		return ("numeric argument required");
	else if (type == HOME_NOT_SET)
		return ("HOME not set");
	else if (type == OLDPWD_NOT_SET)
		return ("OLDPWD not set");
	else
		return (more_err_msg(type));
}

void	create_error_msg(char *buf, size_t size, char *cmd, const char *msg)
{
	size_t		i;
	size_t		j;
	const char	*mini = "minishell: ";

	i = 0;
	j = 0;
	while (mini[j] && i < size -1)
		buf[i++] = mini[j++];
	j = 0;
	while (cmd[j] && i < size -1)
		buf[i++] = cmd[j++];
	if (i < size - 1)
		buf[i++] = ':';
	if (i < size - 1)
		buf[i++] = ' ';
	j = 0;
	while (msg[j] && i < size - 1)
		buf[i++] = msg[j++];
	buf[i] = '\0';
}

void	err_msg_with_arg(t_data *shell, char *cmd, char *arg, const char *msg)
{
	ft_strcat(shell->xmsg, "minishell: ");
	ft_strcat(shell->xmsg, cmd);
	ft_strcat(shell->xmsg, ": ");
	ft_strcat(shell->xmsg, arg);
	ft_strcat(shell->xmsg, ": ");
	ft_strcat(shell->xmsg, msg);
}

int	set_error_msg(t_data *shell, char *cmd, char *arg, t_err type)
{
	const char	*msg;

	if (!shell || !cmd)
		return (1);
	msg = get_error_msg(type);
	if (arg && (type == NUMERIC_ARG_REQ || type == NO_SUCH_FILE \
|| type == NOT_DIRECTORY || type == IS_DIRECTORY || type == INVALID_IDENTIFIER))
		err_msg_with_arg(shell, cmd, arg, msg);
	else
		create_error_msg(shell->xmsg, sizeof(shell->xmsg), cmd, msg);
	ft_strcat(shell->xmsg, "\n");
	if (type == CMD_NOT_FOUND)
		return (shell->xstat = 127, 127);
	else if (type == PERMISSION_DENIED || type == NO_SUCH_FILE)
		return (shell->xstat = 126, 126);
	else if (type == NUMERIC_ARG_REQ)
		return (shell->xstat = 2, 2);
	else
		return (shell->xstat = 1, 1);
}
