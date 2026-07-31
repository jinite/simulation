#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "linked_list.h"

// make starting node (and initialization)
LINKED_LIST *make_start_node(void)
{
	LINKED_LIST *temp;
	temp = (LINKED_LIST*)malloc(sizeof(LINKED_LIST));
	temp->prpty = {};

	temp->next = NULL;

	return temp;
}


// add and initialize new node/ add : (NULL,*) (*,NULL)/ insert : (*,*)/ first node : (NULL,NULL)/ NULL means no correspoding node.
LINKED_LIST *add_new_node(LINKED_LIST *node_before, LINKED_LIST *node_after)
{
	LINKED_LIST *temp;
	temp = (LINKED_LIST*)malloc(sizeof(LINKED_LIST));
	temp->prpty = {};

	temp->next = node_after;

	if (node_before != NULL)
	{
		node_before->next = temp;
	}
	
	return temp;
}


// delete nodes from node1 to node2, delete all : (*first_node, NULL)
void node_delete(LINKED_LIST *node_1, LINKED_LIST *node_2)
{
	LINKED_LIST *ptr, *deletor;
	
	ptr = node_1;
	while (1)
	{
		if (ptr == node_2)
		{
			free(ptr);
			break;
		}
		deletor = ptr;
		ptr = ptr->next;
		free(deletor);
	}
}



// connect node_1 to node_2
void node_connect(LINKED_LIST *node_1, LINKED_LIST *node_2)
{
	node_1->next = node_2;
}

// linked list pointer movement (cf : fseek() fucntion) (impossible movement return NULL pointer)
LINKED_LIST *linked_list_seek(LINKED_LIST *first_node, LINKED_LIST *current_node, int offset, int origin)
{
	int i; // loop counter
	int n_total_node; // total number of node
	int current_node_number;
	LINKED_LIST *ptr;

	// calculate total number of node
	ptr = first_node;
	for (n_total_node = 1; ptr->next != NULL; n_total_node++)
	{
		ptr = ptr->next;
	}
	
	// calculate current node number (first node = 1)
	ptr = current_node;
	for (i = 1; ptr->next != NULL; i++)
	{
		ptr = ptr->next;
	}
	current_node_number = n_total_node - i + 1;


	switch (origin)
	{

	case SEEK_SET:
		ptr = first_node;
		if (offset < 0) return NULL;
		for (i = 1; i <= offset; i++)
		{
			ptr = ptr->next;
		}
		break;

	case SEEK_CUR:
		if (offset < 0)
		{
			ptr = first_node;
			if ((current_node_number + offset - 1) < 0) return NULL;
			for (i = 1; i <= (current_node_number + offset - 1); i++)
			{
				ptr = ptr->next;
			}
		}
		else
		{
			ptr = current_node;
			for (i = 1; i <= offset; i++)
			{
				ptr = ptr->next;
			}
		}
		break;

	case SEEK_END:
		ptr = first_node;
		if (offset > 0) return NULL;
		if ((n_total_node + offset - 1) < 0) return NULL;
		for (i = 1; i <= (n_total_node + offset - 1); i++)
		{
			ptr = ptr->next;
		}
		break;

	default:
		return current_node;
		break;

	}

	return ptr;

}



// list copy
LINKED_LIST *linked_list_copy(LINKED_LIST *start_node_copy, int n_node_copy)
{
	LINKED_LIST *p_init_copy = NULL, *p_cur_copy = NULL;
	LINKED_LIST *p_cur = start_node_copy;
	int i;

	for (i = 1; i <= n_node_copy; i++)
	{
		if (i == 1)
		{
			p_init_copy = make_start_node();
			p_cur_copy = p_init_copy;
			p_cur_copy->prpty.mat_number = p_cur->prpty.mat_number;
			p_cur = p_cur->next;
		}
		else
		{
			p_cur_copy = add_new_node(p_cur_copy, NULL);
			p_cur_copy->prpty.mat_number = p_cur->prpty.mat_number;
			p_cur = p_cur->next;
		}
	}

	return p_init_copy;

}


