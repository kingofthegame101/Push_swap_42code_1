/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkuay <wkuay@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 14:18:47 by kitang            #+#    #+#             */
/*   Updated: 2026/12/01 15:07:34 by wkuay            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}					t_node;

typedef struct s_stack
{
	t_node			*top;
	t_node			*bottom;
	int				size;
}					t_stack;

typedef enum e_strategy
{
	STRAT_NONE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
	STRAT_ADAPTIVE
}	t_strategy;

typedef struct s_bench
{
	int				enabled;
	double			disorder;
	char			*strategy_name;
	char			*complexity;
	int				total_ops;
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
}					t_bench;

void				ft_putstring(const char *str);
void				record_op(t_bench *bench, int *op_count);
void				*ft_memcpy(void *dest, const void *src, size_t n);
char				*ft_strdup(const char *s);
char				*ft_substr(char const *s, unsigned int start, size_t len);
int					ft_strcmp(const char *s1, const char *s2);
void				assign_indices(t_stack *a);
void				init_bench(t_bench *bench);
char				**ft_split(char const *s, char c);
void				free_tokens(char **tokens);
int					process_tokens(char **tokens, t_stack *stack);
int					stack_append(t_stack *stack, int value);
int					parse_args(int argc, char **argv, t_stack *stack);
int					parse_strategy_argv(int argc, char **argv,
						t_strategy *strat, int *bench_on);
void				dispatch_sort(t_stack *a, t_stack *b, t_bench *bench,
						t_strategy strat);
void				sort_three_nodes(t_stack *a, t_bench *bench);

void				sa(t_stack *a, t_bench *bench);
void				sb(t_stack *b, t_bench *bench);
void				ss(t_stack *a, t_stack *b, t_bench *bench);
void				pa(t_stack *a, t_stack *b, t_bench *bench);
void				pb(t_stack *a, t_stack *b, t_bench *bench);
void				ra(t_stack *a, t_bench *bench);
void				rb(t_stack *b, t_bench *bench);
void				rr(t_stack *a, t_stack *b, t_bench *bench);
void				rra(t_stack *a, t_bench *bench);
void				rrb(t_stack *b, t_bench *bench);
void				rrr(t_stack *a, t_stack *b, t_bench *bench);

double				compute_disorder(t_stack *a);
void				sort_simple(t_stack *a, t_stack *b, t_bench *bench);
void				sort_medium(t_stack *a, t_stack *b, t_bench *bench);
void				sort_complex(t_stack *a, t_stack *b, t_bench *bench);
void				sort_adaptive(t_stack *a, t_stack *b, t_bench *bench);
void				print_bench(t_bench *bench);

int					get_median(t_stack *s, int len);
void				sort_three_top_a(t_stack *a, t_bench *bench);
void				base_case_a(t_stack *a, t_bench *bench, int len);
void				base_case_b(t_stack *a, t_stack *b, t_bench *bench,
						int len);
int					parse_args(int argc, char **argv, t_stack *stack);
int					stack_append(t_stack *stack, int value);

#endif
