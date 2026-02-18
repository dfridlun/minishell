/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 17:45:50 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/08 21:12:02 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_array(char **array)
{
	int	i;

	i = 0;
	if (!array)
		return ;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	free_redir_node(void *content)
{
	t_redir	*node;

	node = (t_redir *)content;
	if (!node)
		return ;
	if (node->filename)
		free(node->filename);
	free(node);
}

void	free_cmd_node(void *content)
{
	t_scmd	*node;

	node = (t_scmd *)content;
	if (!node)
		return ;
	if (node->full_cmd)
		free_array(node->full_cmd);
	if (node->path)
		free(node->path);
	if (node->redir)
		ft_lstclear(&node->redir, free_redir_node);
	free(node);
}

void	free_envlist(t_env *lst)
{
	t_env	*current;
	t_env	*temp;

	current = lst;
	while (current)
	{
		temp = current;
		current = current->next;
		if (temp->value)
			free(temp->value);
		if (temp->var)
			free(temp->var);
		free(temp);
	}
}
