#include <stdio.h>
#define MAX 100 

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time; 
    int waiting_time;
    int turnaround_time;
    int added_to_queue;
};

int main() {
    struct Process p[MAX];
    int n, time_quantum;
    int i, time = 0, completed = 0;
    int queue[MAX], front = 0, rear = 0;
    float total_turnaround = 0, total_waiting = 0;

    printf("Enter number of Processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time and burst time for process P%d: ", p[i].pid);
        scanf("%d %d", &p[i].arrival_time, &p[i].burst_time);
        p[i].remaining_time = p[i].burst_time;
        p[i].added_to_queue = 0;
    }

    printf("Enter time quantum: ");
    scanf("%d", &time_quantum);

    // Find earliest arrival time process
    int min_arrival = p[0].arrival_time;
    int min_index = 0;
    for(i = 1; i < n; i++) {
        if(p[i].arrival_time < min_arrival) {
            min_arrival = p[i].arrival_time;
            min_index = i;
        }
    }

    time = min_arrival;
    queue[rear++] = min_index;
    p[min_index].added_to_queue = 1;

    while(completed < n) {
        if(front == rear) {
            // Queue empty but processes still left, advance time
            time++;
            for(i = 0; i < n; i++) {
                if(p[i].arrival_time <= time && p[i].added_to_queue == 0 && p[i].remaining_time > 0) {
                    queue[rear++] = i;
                    p[i].added_to_queue = 1;
                }
            }
            continue;
        }

        int current_index = queue[front++];
        int exec_time = (p[current_index].remaining_time < time_quantum) ? p[current_index].remaining_time : time_quantum;

        time += exec_time;
        p[current_index].remaining_time -= exec_time;

        // Add newly arrived processes during execution
        for(i = 0; i < n; i++) {
            if(p[i].arrival_time <= time && p[i].added_to_queue == 0 && p[i].remaining_time > 0) {
                queue[rear++] = i;
                p[i].added_to_queue = 1;
            }
        }

        if(p[current_index].remaining_time == 0) {
            completed++;
            p[current_index].completion_time = time;
            p[current_index].turnaround_time = p[current_index].completion_time - p[current_index].arrival_time;
            p[current_index].waiting_time = p[current_index].turnaround_time - p[current_index].burst_time;

            total_turnaround += p[current_index].turnaround_time;
            total_waiting += p[current_index].waiting_time;
        } else {
            queue[rear++] = current_index;
        }
    }

    printf("\nPID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t\t%d\n", 
               p[i].pid, p[i].arrival_time, p[i].burst_time, 
               p[i].completion_time, p[i].turnaround_time, p[i].waiting_time);
    }

    printf("\nAverage Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);

    return 0;
}