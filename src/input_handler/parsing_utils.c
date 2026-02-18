/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 17:47:25 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/11 01:23:15 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	find_nextquote(int j, char *input)
{
	char	lastquote;

	if (input[j] == '\'' || input[j] == '\"')
	{
		lastquote = input[j];
		while (input[++j])
		{
			if (input[j] == lastquote)
				return (j);
		}
	}
	else if (input[j] != '\'' && input[j] != '\"')
		return (j);
	return (-1);
}

int	expand_exitcode(int xstat, int *i, int *j, char *newtoken)
{
	char	*xcode;
	int		n;

	n = -1;
	xcode = ft_itoa(xstat);
	if (!xcode)
		return (0);
	while (xcode[++n])
		newtoken[(*j)++] = xcode[n];
	free(xcode);
	(*i)++;
	return (1);
}

int	findendvarname(char *token, int i)
{
	while (token[++i])
	{
		if (!ft_isalnum(token[i]) && token[i] != '_')
			return (i - 1);
	}
	return (i - 1);
}

int	is_var_expandable(char c, char inquote)
{
	if ((ft_isalpha(c) || c == '_' || c == '?') && inquote != '\'')
		return (1);
	return (0);
}

void	set_redir_type(t_redir *redirnode, char *token)
{
	if (token[0] == '<')
	{
		if (token[1] == '<')
			redirnode->type = REDIR_HEREDOC;
		else
			redirnode->type = REDIR_IN;
	}
	else if (token[0] == '>')
	{
		if (token[1] == '>')
			redirnode->type = REDIR_APPEND;
		else
			redirnode->type = REDIR_OUT;
	}
}
