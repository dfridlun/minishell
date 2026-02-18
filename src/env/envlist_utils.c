/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envlist_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meevan-d <meevan-d@student.codam.nl>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 19:14:49 by meevan-d          #+#    #+#             */
/*   Updated: 2025/08/12 14:33:11 by meevan-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_envlst_addafter(t_env *target, t_env *node)
{
	if (!target || !node)
		return ;
	node->next = target->next;
	target->next = node;
}

t_env	*ft_envlst_last(t_env *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void	ft_envlstadd_front(t_env **lst, t_env *new)
{
	if (!lst || !new)
		return ;
	new->next = *lst;
	*lst = new;
}

void	ft_envlstadd_back(t_env **lst, t_env *new)
{
	t_env	*last;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	last = ft_envlst_last(*lst);
	last->next = new;
}

t_env	*create_envnode(t_data *shell, char *env)
{
	int		i;
	t_env	*node;

	i = 0;
	if (!env || (!ft_isalpha(env[i]) && env[i] != '_'))
		return (NULL);
	while (env[++i] && env[i] != '=')
		if (!ft_isalnum(env[i]) && env[i] != '_')
			return (NULL);
	node = ft_calloc(sizeof(t_env), 1);
	if (!node)
		return (shell->xstat = NO_MEM, NULL);
	node->var = ft_substr(env, 0, i);
	if (!node->var)
		return (shell->xstat = NO_MEM, free(node), NULL);
	if (env[i] == '=')
		node->value = ft_strdup(&env[i + 1]);
	else if (env[i] == '\0')
		return (node);
	if (!node->value)
		return (shell->xstat = NO_MEM, free(node->var), free(node), NULL);
	return (node);
}
