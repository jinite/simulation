#pragma once


typedef struct linked_list_user_variable1 {
	// input user fitted variable
	int mat_number;

} LINKED_LIST_UV1;








typedef struct linked_list {
	LINKED_LIST_UV1 prpty;
	struct linked_list *next;
} LINKED_LIST;

// make starting node (and initialization)
LINKED_LIST *make_start_node(void);

// add new node/ add : (NULL,*) (*,NULL)/ insert : (*,*)/ first node : (NULL,NULL)/ NULL means no correspoding node.
LINKED_LIST *add_new_node(LINKED_LIST *node_before, LINKED_LIST *node_after);

// delete nodes from node1 to node2, delete all : (*first_node, NULL)
void node_delete(LINKED_LIST *node_1, LINKED_LIST *node_2);

// connect node_1 to node_2
void node_connect(LINKED_LIST *node_1, LINKED_LIST *node_2);

// linked list pointer movement (cf : fseek() fucntion) (impossible movement return NULL pointer)
LINKED_LIST *linked_list_seek(LINKED_LIST *first_node, LINKED_LIST *current_node, int offset, int origin);

// list copy
LINKED_LIST *linked_list_copy(LINKED_LIST *start_node_copy, int n_node_copy);