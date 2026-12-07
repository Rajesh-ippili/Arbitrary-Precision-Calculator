#include "apc.h"
void subtractions(node *tail1, node *tail2)
{
    node *t1=tail1;
    node *t2=tail2;
    int sum=0;
    while((t1!=NULL && t1->prev!=NULL) || (t2!=NULL && t2->prev!=NULL) )
    {
        if(t1->prev!=NULL)
        {
            sum+=t1->data;
        }
        if(t2->prev!=NULL)
        {
            sum-=t2->data;
        }
        if(sum < 0)
        {
            sum += 10;
            t1->data = sum;
            node *temp = t1->prev;
            while(temp != NULL && temp->prev != NULL) // Safely check temp != NULL
            {
                if(temp->data != 0)
                {
                    temp->data--;
                    break;
                }
                else
                {
                    temp->data = 9; // If it's 0, it should become 9 during a borrow cascade!
                }
                temp = temp->prev;
            }
        }
        else
        {
            t1->data=sum;
        }
        if(t1->prev!=NULL)
        {
            t1=t1->prev;
        }
        if(t2->prev!=NULL)
        {
            t2=t2->prev;
        }
        sum=0;

    }
}
void remove_zeros(node *prev1)
{
    node *temp = (prev1)->next;

    while(temp != NULL && temp->data == 0 && temp->next != NULL)
    {
        node *del = temp;

        (prev1)->next = temp->next;
        temp->next->prev = prev1;

        temp = temp->next;

        free(del);
    }
}
int compare(node *t1, node *t2)
{
	node *temp1=t1;
	node *temp2=t2;
	temp1=temp1->next;
	temp2=temp2->next;
	while(temp1 !=NULL && temp2 !=NULL)
	{
		if(temp1->data!=temp2->data)
		return (temp1->data > temp2->data) ? 1 : -1;
		temp1=temp1->next;
		temp2=temp2->next;
	}
	return 0;            // FIX: loop ended, so both are equal (old code crashed on temp1->next)
}
void division(node *head1,node *tail1, node *head2, node *tail2, node **headR, node **tailR)
{
    int sign=(head1->data)*(head2->data)<0?-1:1;
    node *new=malloc(sizeof(node));
    new->prev=NULL;
    new->data=0;
    new->next=NULL;
    *headR=new;
    *tailR=new;
    while(1)
    {
        remove_zeros(head1);
        int length1=0;
        node *temp1=head1->next;
        while(temp1!=NULL)
        {
            length1++;
            temp1=temp1->next;
        }
        int length2=0;
        node *temp2=head2->next;
        while(temp2!=NULL)
        {
            length2++;
            temp2=temp2->next;
        }
        if(length1==1 && head1->next->data==0)
        {
            break;
        }
        if(length1==length2)
        {
            if(compare(head1,head2)==-1)
            {
                break;
            }
        }
        else if(length1<length2)
        {
            break;
        }
        subtractions(tail1,tail2);

        // FIX: add 1 to quotient starting from the LAST digit (tailR), carry towards head
        node *q=*tailR;
        while(q!=NULL)
        {
            if(q->data==9)
            {
                q->data=0;
                q=q->prev;
            }
            else
            {
                q->data=q->data+1;
                break;
            }
        }
        if(q==NULL)      // all digits were 9, add a new leading 1
        {
            node *new=malloc(sizeof(node));
            new->prev=NULL;
            new->data=1;
            new->next=*headR;
            (*headR)->prev=new;
            *headR=new;
        }
    }

    // FIX: quotient 0 should not be negative
    if((*headR)->next==NULL && (*headR)->data==0)
    {
        sign=1;
    }

    node *sign_node=malloc(sizeof(node));
    sign_node->prev=NULL;
    sign_node->data=sign;
    sign_node->next=*headR;
    (*headR)->prev=sign_node;
    *headR=sign_node;
}