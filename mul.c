#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1=tail1;
    int length1=0;
    while(temp1->prev!=NULL)
    {
        length1++;
        temp1=temp1->prev;
    }
    node *temp2=tail2;
    int length2=0;
    while(temp2->prev!=NULL)
    {
        length2++;
        temp2=temp2->prev;
    }
    int sign=((temp1->data)*(temp2->data))<0?-1:1;
    node *res2_head=NULL;
    node *res2_tail=NULL;
    if(length1==0 || length2==0)
    {
        node *new=malloc(sizeof(node));
        new->prev=NULL;
        new->data=0;
        new->next=NULL;
        res2_head=new;
        res2_tail=new;
    }
    int zeros_count=0;
    node *t1=tail1;
    while(t1!=NULL && t1->prev!=NULL)
    {
        node *res1_head=NULL;
        node *res1_tail=NULL;
        int zeros=zeros_count;
        while(zeros)
        {
            node *new=malloc(sizeof(node));
            new->prev=NULL;
            new->data=0;
            new->next=NULL;
            if(res1_head==NULL && res1_tail==NULL)
            {
                res1_head=new;
                res1_tail=new;
            }
            else
            {
                node *temp=res1_head;
                res1_head=new;
                new->next=temp;
                temp->prev=new;
            }
            zeros--;
        }
        node *t2=tail2;
        int carry=0;
        while(t2!=NULL && t2->prev!=NULL)
        {
            int res=(t1->data)*(t2->data)+carry;
            node *new=malloc(sizeof(node));
            new->prev=NULL;
            new->data=res%10;
            new->next=NULL;
            if(res1_head==NULL && res1_tail==NULL)
            {
                res1_head=new;
                res1_tail=new;
            }
            else
            {
                node *temp=res1_head;
                res1_head=new;
                new->next=temp;
                temp->prev=new;
            }
            carry=res/10;
            t2=t2->prev;
        }
        while(carry)
        {
            node *new=malloc(sizeof(node));
            new->prev=NULL;
            new->data=carry;
            new->next=res1_head;
            res1_head->prev=new;
            res1_head=new;
            carry=carry/10;
        }
        node *res1_temp=res1_tail;
        node *res2_temp=res2_tail;
        int sum=0;
        while(res1_temp!=NULL || res2_temp!=NULL || sum!=0)
        {
            if(res1_temp!=NULL)
            {
                sum+=res1_temp->data;
            }
            if(res2_temp!=NULL)
            {
                sum+=res2_temp->data;
            }
            if(sum>=10)
            {
                if(res2_head==NULL && res2_tail==NULL)
                {
                    node *new=malloc(sizeof(node));
                    new->prev=NULL;
                    new->data=sum%10;
                    new->next=NULL;
                    res2_head=new;
                    res2_tail=new;
                }
                else if(res2_temp==NULL)
                {
                    node *new=malloc(sizeof(node));
                    new->prev=NULL;
                    new->data=sum%10;
                    new->next=res2_head;
                    res2_head->prev=new;
                    res2_head=new;
                }
                else
                {
                    res2_temp->data=sum%10;
                }
                sum=1;
            }
            else
            {
                if(res2_head==NULL && res2_tail==NULL)
                {
                    node *new=malloc(sizeof(node));
                    new->prev=NULL;
                    new->data=sum;
                    new->next=NULL;
                    res2_head=new;
                    res2_tail=new;
                }
                else if(res2_temp==NULL)
                {
                    node *new=malloc(sizeof(node));
                    new->prev=NULL;
                    new->data=sum;
                    new->next=res2_head;
                    res2_head->prev=new;
                    res2_head=new;
                }
                else
                {
                    res2_temp->data=sum;
                }
                sum=0;
            }
            if(res1_temp!=NULL)
            {
                res1_temp=res1_temp->prev;
            }
            if(res2_temp!=NULL)
            {
                res2_temp=res2_temp->prev;
            }

        }
        zeros_count++;
        t1=t1->prev;
    }
    node *temp=res2_head;
    node *new=malloc(sizeof(node));
    new->prev=NULL;
    new->data=sign;
    new->next=temp;
    temp->prev=new;
    *headR=new;
    *tailR=res2_tail;
}