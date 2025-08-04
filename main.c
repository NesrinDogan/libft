#include <stdio.h>
#include <stdlib.h>
#include "libft.h"

// 🔧 del fonksiyonu: malloc ile ayrılan int'leri serbest bırakır
void	del(void *content)
{
	free(content);
}

// 🔁 f fonksiyonu: integer değerini 2 ile çarpar, yeni malloc ile döner
void	*f(void *content)
{
	int	*new_int = malloc(sizeof(int));
	if (!new_int)
		return (NULL);
	*new_int = (*(int *)content) * 2;
	return (new_int);
}

// 🖨 Listeyi yazdırmak için küçük yardımcı
void	print_list(t_list *lst)
{
	while (lst)
	{
		printf("%d\n", *(int *)(lst->content));
		lst = lst->next;
	}
}

int	main(void)
{
	t_list	*lst = NULL;
	t_list	*new_lst;
	int		*a, *b, *c;

	// 🔢 Orijinal liste elemanlarını oluştur
	a = malloc(sizeof(int));
	b = malloc(sizeof(int));
	c = malloc(sizeof(int));
	if (!a || !b || !c)
		return (1);
	*a = 1;
	*b = 2;
	*c = 3;

	// 🔗 Listeye ekle
	ft_lstadd_back(&lst, ft_lstnew(a));
	ft_lstadd_back(&lst, ft_lstnew(b));
	ft_lstadd_back(&lst, ft_lstnew(c));

	printf("Original list:\n");
	print_list(lst);

	// 🧠 Map işlemi
	new_lst = ft_lstmap(lst, f, del);
	if (!new_lst)
	{
		printf("Error during ft_lstmap\n");
		ft_lstclear(&lst, del);
		return (1);
	}

	printf("\nMapped list (x2):\n");
	print_list(new_lst);

	// 🧹 Temizlik
	ft_lstclear(&lst, del);
	ft_lstclear(&new_lst, del);
	return (0);
}
