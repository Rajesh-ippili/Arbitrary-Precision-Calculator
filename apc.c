#include "apc.h"

// Function definitions
int cla_validation(int argc, char *argv[])
{
    if(argc==4)
	{
		if(argv[2][0]=='+'||argv[2][0]=='-'||argv[2][0]=='x'||argv[2][0]=='X'||argv[2][0]=='/'||argv[2][0]=='^')
		{
			int i=0;
			int j=0;

			if(argv[1][i]=='+'||argv[1][i]=='-')
			{
				i++;
			}
			if(argv[3][j]=='+'||argv[3][j]=='-')
			{
				j++;
			}
			while(argv[1][i]!='\0')
			{
				if(argv[1][i]>='0' && argv[1][i]<='9')
				{
					i++;
				}
				else
				{
					printf("Enter operand1 is not valid \n");
					return FAILURE;
				}
			}
			while(argv[3][j]!='\0')
			{
				if(argv[3][j]>='0' && argv[3][j]<='9')
				{
					j++;
				}
				else
				{
					printf("Enter operand2 is not valid \n");
					return FAILURE;
				}
			}
			return SUCCESS;

		}
		else
		{
			printf("Enter operation is not valid \n");
			return FAILURE;
		}


	}
	else
	{
		printf("Enter arguments are not valid \n");
		return FAILURE;
	}
}
void create_list(char *opr, node **head, node **tail)
{
	node *signoflist=malloc(sizeof(node));
	signoflist->prev=NULL;
	signoflist->data=(opr[0]=='-')?-1:1;
	signoflist->next=NULL;
	if(*head==NULL)
	{
		*head=signoflist;
		*tail=signoflist;
	}
	int i=0;
	if(opr[0]=='+'||opr[0]=='-')
	{
		i++;
	}
	while(opr[i]!='\0')
	{
		int data=opr[i]-'0';
		if(insert_last(head, tail,data)==FAILURE)
		{
			printf("Memory not allocated for new node");
		}
		i++;
	}
	

}   
int insert_last(node **head, node **tail, int data)
{
	node *new=malloc(sizeof(node));
	if(new == NULL)
	return FAILURE;

	new->data=data;
	new->next=NULL;

	if(*head==NULL && *tail==NULL)
	{
		new->prev = NULL;
		*head=*tail=new;
	}
	else
	{
		new->prev = *tail;
		(*tail)->next=new;
		*tail=new;

	}
	return SUCCESS;
}
void print_list(node *head)
{
	while(head!=NULL)
	{
		printf("%d -> ",head->data);
		head=head->next;
	}
	printf("NULL\n");

}


void remove_pre_zeros(node **head)
{
    node *temp = (*head)->next;

    while(temp != NULL && temp->data == 0 && temp->next != NULL)
    {
        node *del = temp;

        (*head)->next = temp->next;
        temp->next->prev = *head;

        temp = temp->next;

        free(del);
    }
}
int list_len(node *head)
{
	int i=0;
	node *temp=head->next;
	while(temp!=NULL)
	{
		i++;
		temp=temp->next;
	}
	return i;
}
int compare_list(node *head1, node *head2)   // magnitude only
{
    int l1 = list_len(head1), l2 = list_len(head2);
    if (l1 != l2) return (l1 > l2) ? 1 : -1;
    node *a = head1->next, *b = head2->next;
    while (a != NULL)
    {
        if (a->data != b->data) return (a->data > b->data) ? 1 : -1;
        a = a->next; b = b->next;
    }
    return 0;
}

void fix_result(node **head)
{
    remove_pre_zeros(head);
    if ((*head)->next->data == 0 && (*head)->next->next == NULL)
        (*head)->data = 1;                    // zero is never negative
}

void print_result(node *head)
{
    if (head->data < 0) printf("-");
    for (node *t = head->next; t != NULL; t = t->next)
        printf("%d", t->data);
    printf("\n");
}

