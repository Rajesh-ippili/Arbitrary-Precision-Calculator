#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *t1=tail1;
    node *t2=tail2;
    int sum=0;
    while((t1!=NULL && t1->prev!=NULL) || (t2!=NULL && t2->prev!=NULL) || sum!=0)
    {
        if(t1->prev!=NULL)
        {
            sum+=t1->data;
            t1=t1->prev;
        }
        if(t2->prev!=NULL)
        {
            sum+=t2->data;
            t2=t2->prev;
        }
        if(sum>=10)
        {
            node *new=malloc(sizeof(node));
            new->prev=NULL;
            new->data=sum%10;
            new->next=NULL;
            if(*headR==NULL)
            {
                *headR=new;
                *tailR=new;
            }
            else
            {
                node *temp=*headR;
                *headR=new;
                new->next=temp;
                temp->prev = new;
            }
            sum=1;
        }
        else
        {
            node *new=malloc(sizeof(node));
            new->prev=NULL;
            new->data=sum;
            new->next=NULL;
            if(*headR==NULL)
            {
                *headR=new;
                *tailR=new;
            }
            else
            {
                node *temp=*headR;
                *headR=new;
                new->next=temp;
                temp->prev = new;
            }
            sum=0;
        }

    }
    node *sign_node=malloc(sizeof(node));
    sign_node->prev=NULL;
    node *temp=*headR;
    *headR=sign_node;
    sign_node->data=t1->data;
    sign_node->next=temp; 
    temp->prev = sign_node;
}