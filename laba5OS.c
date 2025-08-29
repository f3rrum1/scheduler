#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int id;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int start;
    int finish;
    int waiting;
    bool completed;
} Process;

void initialize_processes(Process* processes, int n) {
    for (int i = 0; i < n; i++) {
        printf("Процесс %d (время поступления, время исполнения, приоритет): ", i+1);
        scanf("%d %d %d", &processes[i].arrival, &processes[i].burst, &processes[i].priority);
        processes[i].id = i+1;
        processes[i].remaining = processes[i].burst;
        processes[i].start = -1;
        processes[i].finish = -1;
        processes[i].waiting = 0;
        processes[i].completed = false;
    }
}

void sort_by_arrival(Process* processes, int n) {
    for (int i = 1; i < n; i++) {
        Process key = processes[i];
        int j = i - 1;
        while (j >= 0 && processes[j].arrival > key.arrival) {
            processes[j+1] = processes[j];
            j--;
        }
        processes[j+1] = key;
    }
}

Process* get_highest_priority(Process** queue, int count) {
    if (count == 0) return NULL;

    Process* highest = queue[0];
    for (int i = 1; i < count; i++) {
        if (queue[i]->priority < highest->priority || 
            (queue[i]->priority == highest->priority && queue[i]->arrival < highest->arrival)) {
            highest = queue[i];
        }
    }
    return highest;
}

void draw_gantt_chart(int* gantt, int total_time, Process* processes, int n) {
    printf("\nГрафик Ганта:\n");
    printf("      ");
    for (int t = 0; t < total_time; t++) {
        printf("%2d ", t);
    }
    printf("\n");

    printf("      ");
    for (int t = 0; t < total_time; t++) {
        printf("---");
    }
    printf("\n");
 
    for (int pid = 1; pid <= n; pid++) {
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].id == pid) {
                idx = i;
                break;
            }
        }
        if (idx == -1) continue;
 
        printf("P%-2d: ", pid);

        for (int t = 0; t < total_time; t++) {
            if (t < processes[idx].arrival) {
                printf("   ");
            }
            else if (gantt[t] == pid) {
                printf("И  ");
            }
            else if (!processes[idx].completed || t < processes[idx].finish) {
                printf("Г  ");
            }
            else {
                printf("   ");
            }
        }
        printf("\n");
    }
 
    printf("      ");
    for (int t = 0; t < total_time; t++) {
        printf("---");
    }
    printf("\n");
}

void run_scheduler(Process* processes, int n) {
    Process** ready_queue = (Process**)malloc(n * sizeof(Process*));
    int queue_size = 0;
    Process* current = NULL;
    int time = 0;
    int completed = 0;
    int* gantt = (int*)calloc(1000, sizeof(int));
    int gantt_size = 0;

    while (completed < n) {
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == time && !processes[i].completed) {
                ready_queue[queue_size++] = &processes[i];
            }
        }

        if (current != NULL) {
            Process* highest = get_highest_priority(ready_queue, queue_size);
            if (highest && highest->priority < current->priority) {
                ready_queue[queue_size++] = current;
                current = highest;

                for (int i = 0; i < queue_size; i++) {
                    if (ready_queue[i] == current) {
                        for (int j = i; j < queue_size - 1; j++) {
                            ready_queue[j] = ready_queue[j + 1];
                        }
                        queue_size--;
                        break;
                    }
                }
            }
        }

        if (current == NULL && queue_size > 0) {
            current = get_highest_priority(ready_queue, queue_size);

            for (int i = 0; i < queue_size; i++) {
                if (ready_queue[i] == current) {
                    for (int j = i; j < queue_size-1; j++) {
                        ready_queue[j] = ready_queue[j+1];
                    }
                    queue_size--;
                    break;
                }
            }
            if (current->start == -1) {
                current->start = time;
            }
        }

        if (current != NULL) {
            current->remaining--;
            gantt[time] = current->id;
 
            if (current->remaining == 0) {
                current->finish = time + 1;
                current->completed = true;
                completed++;
                current = NULL;
            }
        }

        for (int i = 0; i < queue_size; i++) {
            ready_queue[i]->waiting++;
        }

        time++;
    }

    draw_gantt_chart(gantt, time, processes, n);

    float avg_turnaround = 0, avg_waiting = 0;
    for (int pid = 1; pid <= n; pid++) {
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].id == pid) {
                idx = i;
                break;
            }
        }
        if (idx == -1) continue;
        int turnaround = processes[idx].finish - processes[idx].arrival;
        avg_turnaround += turnaround;
        avg_waiting += processes[idx].waiting;
    }
    printf("\nСреднее время обработки: %.2f\n", avg_turnaround / n);
    printf("Среднее время ожидания: %.2f\n", avg_waiting / n);

    free(ready_queue);
    free(gantt);
}

int main() {
    int n;
    printf("Введите количество процессов: ");
    scanf("%d", &n);

    Process* processes = (Process*)malloc(n * sizeof(Process));
    initialize_processes(processes, n);
    sort_by_arrival(processes, n);
    run_scheduler(processes, n);

    free(processes);
    return 0;
}