#include "apc.h"

static void add_signed(node *h1, node *t1, node *h2, node *t2, node **hr, node **tr)
{
    if (h1->data == h2->data)
        addition(t1, t2, hr, tr);          // same sign: add, keep sign
    else if (compare_list(h1, h2) >= 0)
        subtraction(t1, t2, hr, tr);       // |a| >= |b|: sign of a
    else
        subtraction(t2, t1, hr, tr);       // |b| > |a|: sign of b
    fix_result(hr);
}

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    if (cla_validation(argc, argv) != SUCCESS)
        return FAILURE;

    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    char oper = argv[2][0];

    switch (oper)
    {
    case '+':
        add_signed(head1, tail1, head2, tail2, &headR, &tailR);
        printf("Addition of two numbers : ");
        print_result(headR);
        break;

    case '-':
        head2->data = -head2->data;        // a - b == a + (-b)
        add_signed(head1, tail1, head2, tail2, &headR, &tailR);
        printf("Subtraction of two numbers : ");
        print_result(headR);
        break;

    case 'x':
    case 'X':
        multiplication(tail1, tail2, &headR, &tailR);
        fix_result(&headR);
        printf("Multiplication of two numbers : ");
        print_result(headR);
        break;

    case '/':
        if (head2->next->data == 0 && head2->next->next == NULL)
            printf("Undefined (division by zero)\n");
        else
        {
            division(head1, tail1, head2, tail2, &headR, &tailR);
            fix_result(&headR);
            printf("Division of two numbers : ");
            print_result(headR);
        }
        break;

    default:
        printf("Invalid operator\n");
    }
    return 0;
}