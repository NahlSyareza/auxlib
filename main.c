#include "auxlib.h"
#include <stdlib.h>

typedef struct my_struct_t
{
    int a;
    char *b;
    char *c;
} my_struct_t;

int main()
{
    my_struct_t ms_a = {
        .a = 100,
        .b = "Fall",
        .c = "Nothin' But a G Thang",
    };

    my_struct_t ms_b = {
        .a = 200,
        .b = "679",
        .c = "Freaky Friday",
    };

    printf("A: %d %s %s\nB: %d %s %s\n", ms_a.a, ms_a.b, ms_a.c, ms_b.a, ms_b.b, ms_b.c);

    auxl_swap(&ms_a, &ms_b, sizeof(my_struct_t));

    printf("A: %d %s %s\nB: %d %s %s\n", ms_a.a, ms_a.b, ms_a.c, ms_b.a, ms_b.b, ms_b.c);

    array_t *ar0 = auxl_create_array(10, (int[]){1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, sizeof(int));

    for (int i = 0; i < ar0->size; i++)
    {
        printf("%d\n", ((int *)ar0->arr)[i]);
    }

    auxl_clean_array(ar0);

    my_struct_t ms_c = {
        .a = 300,
        .b = "Grotti X80 Proto",
        .c = "Grotti Vigilante",
    };

    my_struct_t ms_d = {
        .a = 400,
        .b = "Pegassi Tezeract",
        .c = "Pegassi Zorusso",
    };

    linked_list_t *ll0 = auxl_create_linked_list();
    auxl_insert_linked_list(ll0, &ms_a);
    auxl_insert_linked_list(ll0, &ms_b);
    auxl_insert_linked_list(ll0, &ms_c);
    auxl_insert_linked_list(ll0, &ms_d);

    node_t *current = ll0->head;

    while (current != NULL)
    {
        my_struct_t *ms = (my_struct_t *)current->ptr;
        printf("Curr: %d %s %s\n", ms->a, ms->b, ms->c);
        current = current->next;
    }

    auxl_clean_linked_list(ll0);

    array_t *messy_arr = auxl_create_array(10, (int[]){42, 7, 19, 88, 3, 56, 12, 94, 25, 61}, sizeof(int));

    merge_sort(messy_arr->arr, 0, messy_arr->size - 1);

    for (int i = 0; i < messy_arr->size; i++)
    {
        printf("%d ", *((int *)messy_arr->arr + i));
    }
    printf("\n");

    auxl_clean_array(messy_arr);

    return 0;
}