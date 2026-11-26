#include "auxlib.h"
#include <stdlib.h>
#include <string.h>

void init()
{
    printf("Smoking trees and ridin' round, come to my side of town\n");
}

void auxl_swap(void *one, void *two, size_t size)
{
    void *v = malloc(size);

    memcpy(v, one, size);
    memcpy(one, two, size);
    memcpy(two, v, size);

    free(v);
}

array_t *auxl_create_array(int arr_size, void *arr, size_t data_size)
{
    array_t *array = (array_t *)malloc(sizeof(array_t));

    array->size = arr_size;
    array->arr = malloc(data_size * arr_size);

    memcpy((char *)array->arr, (char *)arr, data_size * arr_size);

    return array;
}

void auxl_clean_array(array_t *array)
{
    free(array->arr);
    free(array);
}

linked_list_t *auxl_create_linked_list()
{
    linked_list_t *linked_list = (linked_list_t *)malloc(sizeof(linked_list_t));

    linked_list->size = 0;
    linked_list->head = NULL;
    linked_list->tail = NULL;
    // Nah just set to true, who uses double linkged list anyways
    linked_list->is_single = true;

    return linked_list;
}

node_t *auxl_create_node(void *ptr)
{
    node_t *node = (node_t *)malloc(sizeof(node_t));

    node->ptr = ptr;
    node->next = NULL;

    return node;
}

void auxl_insert_linked_list(linked_list_t *linked_list, void *ptr)
{
    node_t *node = auxl_create_node(ptr);

    if (!linked_list->size)
    {
        linked_list->head = node;
        linked_list->tail = node;
    }
    else
    {
        linked_list->tail->next = node;
        linked_list->tail = node;
    }

    linked_list->size++;
}

void auxl_clean_linked_list(linked_list_t *linked_list)
{
    node_t *current = linked_list->head;
    while (current != NULL)
    {
        node_t *freedom = current;
        current = current->next;
        free(freedom);
    }

    free(linked_list);
}

void merge_sort_recurse(int *arr, int left, int mid, int right)
{
    size_t len = right - left + 1;
    int *temp = (int *)malloc(sizeof(int) * (len));
    unsigned int index_loc = 0;

    int left_start = left;
    int left_end = mid;

    int right_start = mid + 1;
    int right_end = right;

    int lx = 0;
    int rx = 0;

    while ((lx + left_start) <= left_end && (rx + right_start) <= right_end)
    {
        // printf("Comparing %d %d\n", arr[lx + left_start], arr[rx + right_start]);
        if (arr[lx + left_start] < arr[rx + right_start])
        {
            *(temp + index_loc) = arr[lx + left_start];
            lx++;
        }
        else
        {
            *(temp + index_loc) = arr[rx + right_start];
            rx++;
        }
        index_loc++;
    }

    while ((lx + left_start) <= left_end)
    {
        *(temp + index_loc) = arr[lx + left_start];
        lx++;
        index_loc++;
    }

    while ((rx + right_start) <= right_end)
    {
        *(temp + index_loc) = arr[rx + right_start];
        rx++;
        index_loc++;
    }

    // for (int i = 0; i < len; i++)
    // {
    //     printf("%d ", temp[i]);
    // }
    // printf("\n");

    memcpy(arr + left, temp, sizeof(int) * len);

    free(temp);
}

void merge_sort(int *arr, int left, int right)
{
    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    // printf("%d %d %d\n", left, mid, right);

    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);
    merge_sort_recurse(arr, left, mid, right);
}

void merge_sort_complex(void *arr, int left, int right)
{
    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    merge_sort_complex(arr, left, mid);
    merge_sort_complex(arr, mid + 1, right);
}

// int main()
// {
//     int arr1[4] = {1, 2, 3, 4};
//     int arr2[8] = {0, 0, 0, 0, 5, 6, 7, 8};

//     for (int i = 0; i < 8; i++)
//     {
//         printf("%d\n", arr2[i]);
//     }

//     // strncat((char *)arr2, (char *)arr1, sizeof(int) * 4);
//     memcpy(arr2, arr1, sizeof(int) * 4);

//     for (int i = 0; i < 4; i++)
//     {
//         printf("%d\n", arr2[i]);
//     }

//     printf("=========================================\n");

//     // 8 element array
//     int scrambled[] = {1, 5, 3, 7, 2, 6, 4, 8};
//     // int scrambled[] = {5, 4, 9, 6};
//     // int scrambled[] = {2, 1};

//     merge_sort(scrambled, 0, 7);

//     for (int i = 0; i < 8; i++)
//     {
//         printf("%d\n", scrambled[i]);
//     }

//     return 0;
// }