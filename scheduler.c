#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100

typedef struct {
    char name[20];
    int execution;
    int period;
    int deadline;
} Task;

typedef struct {
    int remaining_time;
    int absolute_deadline;
    int active;
} JobState;

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a * b) / gcd(a, b);
}

long long calculate_hyperperiod(Task *tasks, int n) {
    long long hp = 1;
    for (int i = 0; i < n; i++) {
        hp = lcm(hp, tasks[i].period);
    }
    return hp;
}

void simulate(Task *tasks, int n, long long max_time, const char *algorithm) {
    JobState *state = (JobState *)malloc(n * sizeof(JobState));
    for (int i = 0; i < n; i++) {
        state[i].remaining_time = 0;
        state[i].absolute_deadline = 0;
        state[i].active = 0;
    }

    printf("\n=======================================\n");
    printf("[%s Scheduling Results]\n", algorithm);
    printf("=======================================\n");
    printf("%5s | %5s | %-15s\n", "Start", "End", "Task scheduled");
    printf("-----------------------------------\n");

    int current_task = -2; // -1 means IDLE, -2 means uninitialized
    int run_start = 0;
    int missed_count = 0;
    
    // Dynamic buffer for missed log to avoid overflow
    char *missed_log = (char *)malloc(4096);
    missed_log[0] = '\0';

    for (long long t = 0; t <= max_time; t++) {
        int chosen = -1;
        
        if (t < max_time) {
            // 1. Arrival of new jobs
            for (int i = 0; i < n; i++) {
                if (t % tasks[i].period == 0) {
                    state[i].remaining_time = tasks[i].execution;
                    state[i].absolute_deadline = t + tasks[i].deadline;
                    state[i].active = 1;
                }
            }
            
            // 2. Deadline misses check
            for (int i = 0; i < n; i++) {
                if (state[i].active && state[i].remaining_time > 0 && t >= state[i].absolute_deadline) {
                    char msg[128];
                    sprintf(msg, " - Time %lld: %s missed deadline (Deadline: %d)\n", t, tasks[i].name, state[i].absolute_deadline);
                    // Append if space permits
                    if (strlen(missed_log) + strlen(msg) < 4000) {
                        strcat(missed_log, msg);
                    }
                    missed_count++;
                    state[i].remaining_time = 0; // Drop the job
                    state[i].active = 0;
                }
            }

            // 3. Select next job
            if (strcmp(algorithm, "RMS") == 0) {
                int min_period = 2147483647;
                for (int i = 0; i < n; i++) {
                    if (state[i].active && state[i].remaining_time > 0) {
                        if (tasks[i].period < min_period) {
                            min_period = tasks[i].period;
                            chosen = i;
                        }
                    }
                }
            } else if (strcmp(algorithm, "EDF") == 0) {
                int earliest_deadline = 2147483647;
                for (int i = 0; i < n; i++) {
                    if (state[i].active && state[i].remaining_time > 0) {
                        if (state[i].absolute_deadline < earliest_deadline) {
                            earliest_deadline = state[i].absolute_deadline;
                            chosen = i;
                        }
                    }
                }
            }
        }

        // Print context switch
        if (chosen != current_task || t == max_time) {
            if (current_task != -2 && run_start < t) {
                if (current_task == -1) {
                    printf("%5d | %5lld | IDLE\n", run_start, t);
                } else {
                    printf("%5d | %5lld | %-15s\n", run_start, t, tasks[current_task].name);
                }
            }
            run_start = t;
            current_task = chosen;
        }

        if (t < max_time && chosen != -1) {
            state[chosen].remaining_time--; // Execute for 1 unit
        }
    }

    printf("\n[Analysis]\n");
    if (missed_count > 0) {
        printf("Status: FAILED (%d Deadlines Missed)\n", missed_count);
        printf("%s", missed_log);
    } else {
        printf("Status: SUCCESS (All deadlines met!)\n");
    }

    free(state);
    free(missed_log);
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int n;
    printf("Enter number of periodic tasks: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_TASKS) {
        printf("Invalid input. Please enter a valid number of tasks.\n");
        return 1;
    }
    clear_input_buffer();

    Task *tasks = (Task *)malloc(n * sizeof(Task));
    double utilization = 0.0;

    for (int i = 0; i < n; i++) {
        printf("\n--- Task %d Details ---\n", i + 1);
        printf("Name (e.g., T1): ");
        scanf("%19s", tasks[i].name);
        
        printf("Execution Time (C): ");
        scanf("%d", &tasks[i].execution);
        
        printf("Period/Deadline (T): ");
        scanf("%d", &tasks[i].period);
        tasks[i].deadline = tasks[i].period;

        utilization += (double)tasks[i].execution / tasks[i].period;
    }

    long long hyperperiod = calculate_hyperperiod(tasks, n);
    
    printf("\nCalculated Hyperperiod (LCM): %lld\n", hyperperiod);
    
    long long simulate_time = hyperperiod;
    printf("Enter simulation duration (0 to use Hyperperiod): ");
    long long custom_time;
    if (scanf("%lld", &custom_time) == 1 && custom_time > 0) {
        simulate_time = custom_time;
    }

    printf("\n[System Configuration]\n");
    printf("Number of tasks: %d\n", n);
    printf("System Utilization: %.2f%%\n", utilization * 100);
    printf("Hyperperiod: %lld\n", hyperperiod);
    printf("Simulation Time: %lld\n", simulate_time);
    printf("-----------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("Task %s: C=%d, T=%d, D=%d\n", tasks[i].name, tasks[i].execution, tasks[i].period, tasks[i].deadline);
    }

    simulate(tasks, n, simulate_time, "RMS");
    simulate(tasks, n, simulate_time, "EDF");

    free(tasks);
    return 0;
}
