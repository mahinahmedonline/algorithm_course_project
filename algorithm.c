#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int id;
    char destination[100];
    int time_window_start;
    int time_window_end;
    double weight;
    double value;
    int selected;
} Order;

typedef struct
{
    int id;
    double max_load;
    double current_load;
} Vehicle;

void merge(Order arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Order *L = (Order*)malloc(n1 * sizeof(Order));
    Order *R = (Order*)malloc(n2 * sizeof(Order));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (L[i].time_window_start <= R[j].time_window_start)
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSort(Order arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}
double fractionalKnapsack(Order orders[], int n, Vehicle *vehicle)
{
    double total_value = 0.0;
    for (int i = 0; i < n; i++)
    {
        if (orders[i].selected == 0)
        {
            if (vehicle->current_load + orders[i].weight <= vehicle->max_load)
            {
                vehicle->current_load += orders[i].weight;
                total_value += orders[i].value;
                orders[i].selected = 1;
            }
            else
            {
                double remain = vehicle->max_load - vehicle->current_load;
                total_value += orders[i].value * (remain / orders[i].weight);
                vehicle->current_load = vehicle->max_load;
                break;
            }
        }
    }
    return total_value;
}
int main()
{
    Order orders[] =
    {
        {1, "A", 8, 12, 10.5, 15.0, 0},
        {2, "B", 9, 11, 5.5, 10.0, 0},
        {3, "C", 7, 10, 12.0, 18.0, 0},
        {4, "D", 8, 10, 7.5, 8.0, 0},
        {5, "E", 10, 13, 9.0, 12.0, 0},
        {6, "C", 3, 10, 17.0, 30.0, 0},
        {7, "D", 8, 16, 10.5, 16.0, 0},
        {8, "E", 1, 5, 6.0, 12.0, 0}
    };
    int n = sizeof(orders) / sizeof(orders[0]);

    Vehicle vehicle = {1, 30.0, 0.0};
    Vehicle vehicle1 = {2, 20.0, 0.0};


    mergeSort(orders, 0, n - 1);

    double total_value = fractionalKnapsack(orders, n, &vehicle);
    double total_value1 = fractionalKnapsack(orders, n, &vehicle1);

    printf("Vehicle %d can carry a total value of: %.2f\n", vehicle.id, total_value);
    printf("Current load of the vehicle: %.2f\n", vehicle.current_load);

    printf("Vehicle %d can carry a total value of: %.2f\n", vehicle1.id, total_value1);
    printf("Current load of the vehicle: %.2f\n", vehicle1.current_load);

    return 0;
}

