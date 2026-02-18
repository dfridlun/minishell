/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bi_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dfridlun <dfridlun@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 18:40:37 by dfridlun          #+#    #+#             */
/*   Updated: 2025/09/11 16:06:38 by dfridlun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	flag_check(char *str)
{
	int	i;

	if (!str)
		return (0);
	if (str[0] != '-' || str[1] != 'n')
		return (0);
	i = 1;
	while (str[i] != '\0')
	{
		if (str[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	mini_echo(t_scmd cmds)
{
	int	i;
	int	f;

	i = 1;
	f = 0;
	while (flag_check(cmds.full_cmd[i]))
	{
		f = 1;
		i++;
	}
	while (cmds.full_cmd[i] != NULL)
	{
		printf("%s", cmds.full_cmd[i]);
		if (cmds.full_cmd[i + 1] != NULL)
			printf(" ");
		i++;
	}
	if (f == 0)
		printf("\n");
	return (0);
}
