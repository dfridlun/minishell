/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 18:08:03 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 14:38:14 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_envlstadd_sorted(t_env **list, t_env *node)
{
	t_env	*temp;

	if (ft_strcmp((*list)->var, node->var) > 0)
	{
		ft_envlstadd_front(list, node);
		return (1);
	}
	temp = *list;
	while (temp->next && ft_strcmp(temp->next->var, node->var) < 0)
		temp = temp->next;
	if (!temp->next)
		ft_envlstadd_back(list, node);
	else if (ft_strcmp(temp->next->var, node->var) == 0)
	{
		if (temp->next->value && node->value)
			free(temp->next->value);
		if (node->value)
			temp->next->value = ft_strdup(node->value);
		free_envlist(node);
		if (!temp->next->value)
			return (0);
	}
	else
		ft_envlst_addafter(temp, node);
	return (1);
}

t_env	*find_env(char *var, t_env *head, int length)
{
	if (length == 0)
		return (NULL);
	if (length == -1)
	{
		while (head)
		{
			if (ft_strcmp(head->var, var) == 0)
				return (head);
			head = head->next;
		}
		return (NULL);
	}
	while (head)
	{
		if (ft_strncmp(head->var, var, (size_t)length) == 0
			&& ft_strlen(head->var) == (size_t)length)
			return (head);
		head = head->next;
	}
	return (NULL);
}

t_env	*setup_env(t_data *shell, char **envp)
{
	t_env	*list;
	t_env	*node;
	int		i;

	i = -1;
	list = NULL;
	if (!envp || !envp[0])
		return (NULL);
	while (envp[++i])
	{
		node = create_envnode(shell, envp[i]);
		if (!node)
			return (shell->xstat = NO_MEM, free_envlist(list), NULL);
		if (!list)
			list = node;
		else if (!ft_envlstadd_sorted(&list, node))
			return (shell->xstat = NO_MEM, free_envlist(list), NULL);
	}
	return (list);
}
