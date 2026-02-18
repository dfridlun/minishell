/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 20:38:08 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 14:33:31 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_quotes(char *token)
{
	int	i;
	int	count;

	i = -1;
	count = 0;
	if (!token)
		return (0);
	while (token[++i])
	{
		if (ft_isquote(token[i]))
		{
			count += 2;
			i = find_nextquote(i, token);
		}
	}
	return (count);
}

char	*dequote_str(char *str, int quotecount)
{
	char	*newstr;
	int		i;
	int		j;
	char	inquote;

	i = -1;
	j = 0;
	inquote = 0;
	newstr = ft_calloc(ft_strlen(str) - quotecount + 1, sizeof(char));
	if (!newstr)
		return (NULL);
	while (str[++i])
	{
		if ((ft_isquote(str[i]) && !inquote) || str[i] == inquote)
		{
			if (ft_isquote(str[i]) && !inquote)
				inquote = str[i];
			else if (str[i] == inquote)
				inquote = 0;
			continue ;
		}
		newstr[j++] = str[i];
	}
	free(str);
	return (newstr);
}

int	dequote_redirs(t_list *redir)
{
	t_redir	*tmp;
	int		quotecount;

	while (redir)
	{
		tmp = (t_redir *)redir->content;
		quotecount = count_quotes(tmp->filename);
		if (quotecount)
			tmp->filename = dequote_str(tmp->filename, quotecount);
		if (quotecount && tmp->type == REDIR_HEREDOC)
			tmp->quotes = 1;
		if (!tmp->filename)
			return (0);
		redir = redir->next;
	}
	return (1);
}

int	dequote_commands(t_list *cmds)
{
	t_scmd	*tmp;
	int		i;
	int		count;
	char	**tokens;

	while (cmds)
	{
		tmp = (t_scmd *)cmds->content;
		if (!dequote_redirs(tmp->redir))
			return (0);
		i = -1;
		tokens = tmp->full_cmd;
		while (tokens[++i])
		{
			count = count_quotes(tokens[i]);
			if (count)
			{
				tokens[i] = dequote_str(tokens[i], count);
				if (!tokens[i])
					return (free_array(&tokens[i + 1]), 0);
			}
		}
		cmds = cmds->next;
	}
	return (1);
}
