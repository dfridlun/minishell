/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_commands.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/10 14:50:04 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 14:33:24 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_commands(char **tokens)
{
	int	i;
	int	count;

	count = 0;
	i = -1;
	while (tokens[++i])
	{
		if (tokens[i][0] == '|')
			count++;
	}
	return (count);
}

int	command_length(char **tokens, int i)
{
	int	j;
	int	redircount;

	j = i;
	redircount = 0;
	while (tokens[i] && tokens[i][0] != '|')
	{
		if ((tokens[i][0] == '<' || tokens[i][0] == '>')
			&& tokens[i + 1] && !ft_strchr("<|>", tokens[i + 1][0]))
			redircount += 2;
		i++;
	}
	return (i - j - redircount + 1);
}

int	add_redir_node(t_data *shell, t_list **head, char **tokens, int *i)
{
	t_list	*node;
	t_redir	*redir;

	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (shell->xstat = NO_MEM, 0);
	node = ft_lstnew(redir);
	if (!node)
		return (shell->xstat = NO_MEM, free(redir), 0);
	set_redir_type(redir, tokens[*i]);
	(*i)++;
	if (!tokens[*i] || (ft_strchr("<|>", tokens[*i][0])
		&& tokens[*i][0] != '\0'))
		return (shell->xstat = NO_FILE,
			ft_lstdelone(node, free_redir_node), 0);
	redir->filename = ft_strdup(tokens[(*i)++]);
	if (!redir->filename)
		return (shell->xstat = NO_MEM, ft_lstdelone(node, free_redir_node), 0);
	ft_lstadd_back(head, node);
	return (1);
}

t_scmd	*create_command_node(t_data *shell, char **tokens, int *i)
{
	t_scmd	*command;
	int		j;

	j = 0;
	command = ft_calloc(1, sizeof(t_scmd));
	if (!command)
		return (shell->xstat = NO_MEM, NULL);
	command->full_cmd = ft_calloc(command_length(tokens, *i), sizeof(char *));
	if (!command->full_cmd)
		return (shell->xstat = NO_MEM, free(command), NULL);
	while (tokens[*i] && tokens[*i][0] != '|')
	{
		if (tokens[*i][0] && ft_strchr("<>", tokens[*i][0]))
		{
			if (!add_redir_node(shell, &command->redir, tokens, i))
				return (free_cmd_node(command), NULL);
		}
		else
		{
			command->full_cmd[j] = ft_strdup(tokens[(*i)++]);
			if (!command->full_cmd[j++])
				return (shell->xstat = NO_MEM, free_cmd_node(command), NULL);
		}
	}
	return (command);
}

int	fill_command_list(t_data *shell, char **tokens)
{
	t_scmd	*command;
	t_list	*node;
	int		i;

	i = 0;
	while (tokens[i])
	{
		command = create_command_node(shell, tokens, &i);
		if (!command)
			return (0);
		node = ft_lstnew(command);
		if (!node)
			return (shell->xstat = NO_MEM, free_cmd_node(command), 0);
		ft_lstadd_back(&shell->cmds, node);
		if (tokens[i] && tokens[i][0] == '|'
			&& (i == 0 || tokens[i + 1] == NULL || tokens[i + 1][0] == '|'))
			return (shell->xstat = INV_OPERATOR, 0);
		if (tokens[i])
			i++;
	}
	return (1);
}
