# Delivery Optimization Algorithm

This repository contains a C program that models and solves a delivery optimization problem. The goal is to maximize the total value of orders that can be loaded onto delivery vehicles with specific weight capacities.

## Project Description

The program simulates a scenario where multiple delivery orders need to be assigned to vehicles. Each order has a specific weight, value, and a designated time window for delivery. The vehicles have a maximum load capacity. The program utilizes sorting and greedy algorithms to optimize the loading process and maximize the total value carried by the vehicles.

## Data Structures

The project uses the following custom data structures:

*   **`Order`**: Represents a delivery order. It contains:
    *   `id`: Unique identifier for the order.
    *   `destination`: The delivery destination.
    *   `time_window_start` & `time_window_end`: The time frame within which the order must be delivered.
    *   `weight`: The weight of the order.
    *   `value`: The priority or profit value of the order.
    *   `selected`: A flag indicating if the order has been assigned to a vehicle.
*   **`Vehicle`**: Represents a delivery vehicle. It contains:
    *   `id`: Unique identifier for the vehicle.
    *   `max_load`: The maximum weight the vehicle can carry.
    *   `current_load`: The current weight loaded onto the vehicle.

## Algorithms Used

1.  **Merge Sort**: Used to sort the list of delivery orders. In this implementation, the orders are sorted based on their starting time windows (`time_window_start`), ensuring that earlier orders are considered first.
2.  **Fractional Knapsack (Greedy Algorithm)**: Used to select which orders to load onto the vehicles. It iterates through the sorted orders and adds them to the vehicle as long as the capacity allows. If an order exceeds the remaining capacity, it takes a fractional part of the order to completely fill the vehicle and maximize the value.

## How to Compile and Run

To compile and run this program, you need to have a standard C compiler (like GCC) installed on your system.

1.  Open your terminal or command prompt.
2.  Navigate to the directory containing `algorithm.c`.
3.  Compile the code using GCC:
    ```bash
    gcc algorithm.c -o delivery_optimizer
    ```
4.  Run the executable:
    ```bash
    ./delivery_optimizer
    ```

## Example Output

When you run the program, it will process the predefined set of orders and output the total value and current load for each vehicle. The output will look similar to this:

```
Vehicle 1 can carry a total value of: 40.83
Current load of the vehicle: 30.00
Vehicle 2 can carry a total value of: 30.67
Current load of the vehicle: 20.00
```

## Additional Resources

For a more detailed analysis and explanation of the algorithm choices and problem constraints, please refer to the included `algorithm report.docx` document.
