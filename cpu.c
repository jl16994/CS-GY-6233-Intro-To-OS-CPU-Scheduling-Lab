#include <stdio.h>
#include <limits.h>

#define QUEUEMAX 100

struct PCB {
    int process_id;
    int arrival_timestamp;
    int total_bursttime;
    int execution_starttime;
    int execution_endtime;
    int remaining_bursttime;
    int process_priority;
};

struct PCB NULLPCB = {0, 0, 0, 0, 0, 0, 0};

// Priority-based Preemptive Scheduling - Process Arrival
struct PCB handle_process_arrival_pp(struct PCB ready_queue[QUEUEMAX], int *queue_cnt, 
                                    struct PCB current_process, struct PCB new_process, 
                                    int timestamp) {
    
    // If no process is currently running
    if (current_process.process_id == NULLPCB.process_id) {
        new_process.execution_starttime = timestamp;
        new_process.execution_endtime = timestamp + new_process.total_bursttime;
        new_process.remaining_bursttime = new_process.total_bursttime;
        return new_process;
    }
    
    // If new process has higher priority (lower priority number)
    if (new_process.process_priority < current_process.process_priority) {
        // Preempt current process
        current_process.execution_endtime = 0;
        current_process.remaining_bursttime = current_process.remaining_bursttime - 
                                            (timestamp - current_process.execution_starttime);
        
        // Add current process to ready queue
        ready_queue[*queue_cnt] = current_process;
        (*queue_cnt)++;
        
        // Set up new process
        new_process.execution_starttime = timestamp;
        new_process.execution_endtime = timestamp + new_process.total_bursttime;
        new_process.remaining_bursttime = new_process.total_bursttime;
        return new_process;
    } else {
        // New process has equal or lower priority, add to ready queue
        new_process.execution_starttime = 0;
        new_process.execution_endtime = 0;
        new_process.remaining_bursttime = new_process.total_bursttime;
        ready_queue[*queue_cnt] = new_process;
        (*queue_cnt)++;
        return current_process;
    }
}

// Priority-based Preemptive Scheduling - Process Completion
struct PCB handle_process_completion_pp(struct PCB ready_queue[QUEUEMAX], int *queue_cnt, 
                                       int timestamp) {
    
    if (*queue_cnt == 0) {
        return NULLPCB;
    }
    
    // Find process with highest priority (smallest priority number)
    int highest_priority_index = 0;
    for (int i = 1; i < *queue_cnt; i++) {
        if (ready_queue[i].process_priority < ready_queue[highest_priority_index].process_priority) {
            highest_priority_index = i;
        }
    }
    
    // Remove the selected process from ready queue
    struct PCB next_process = ready_queue[highest_priority_index];
    for (int i = highest_priority_index; i < *queue_cnt - 1; i++) {
        ready_queue[i] = ready_queue[i + 1];
    }
    (*queue_cnt)--;
    
    // Update execution times
    next_process.execution_starttime = timestamp;
    next_process.execution_endtime = timestamp + next_process.remaining_bursttime;
    
    return next_process;
}

// Shortest-Remaining-Time-Next Preemptive Scheduling - Process Arrival
struct PCB handle_process_arrival_srtp(struct PCB ready_queue[QUEUEMAX], int *queue_cnt, 
                                      struct PCB current_process, struct PCB new_process, 
                                      int timestamp) {
    
    // If no process is currently running
    if (current_process.process_id == NULLPCB.process_id) {
        new_process.execution_starttime = timestamp;
        new_process.execution_endtime = timestamp + new_process.total_bursttime;
        new_process.remaining_bursttime = new_process.total_bursttime;
        return new_process;
    }
    
    // Calculate remaining burst time for current process
    int current_remaining = current_process.remaining_bursttime - 
                          (timestamp - current_process.execution_starttime);
    
    // If new process has shorter burst time
    if (new_process.total_bursttime < current_remaining) {
        // Preempt current process
        current_process.execution_endtime = 0;
        current_process.execution_starttime = 0;
        current_process.remaining_bursttime = current_remaining;
        
        // Add current process to ready queue
        ready_queue[*queue_cnt] = current_process;
        (*queue_cnt)++;
        
        // Set up new process
        new_process.execution_starttime = timestamp;
        new_process.execution_endtime = timestamp + new_process.total_bursttime;
        new_process.remaining_bursttime = new_process.total_bursttime;
        return new_process;
    } else {
        // New process doesn't have shorter burst time, add to ready queue
        new_process.execution_starttime = 0;
        new_process.execution_endtime = 0;
        new_process.remaining_bursttime = new_process.total_bursttime;
        ready_queue[*queue_cnt] = new_process;
        (*queue_cnt)++;
        return current_process;
    }
}

// Shortest-Remaining-Time-Next Preemptive Scheduling - Process Completion
struct PCB handle_process_completion_srtp(struct PCB ready_queue[QUEUEMAX], int *queue_cnt, 
                                         int timestamp) {
    
    if (*queue_cnt == 0) {
        return NULLPCB;
    }
    
    // Find process with smallest remaining burst time
    int shortest_index = 0;
    for (int i = 1; i < *queue_cnt; i++) {
        if (ready_queue[i].remaining_bursttime < ready_queue[shortest_index].remaining_bursttime) {
            shortest_index = i;
        }
    }
    
    // Remove the selected process from ready queue
    struct PCB next_process = ready_queue[shortest_index];
    for (int i = shortest_index; i < *queue_cnt - 1; i++) {
        ready_queue[i] = ready_queue[i + 1];
    }
    (*queue_cnt)--;
    
    // Update execution times
    next_process.execution_starttime = timestamp;
    next_process.execution_endtime = timestamp + next_process.remaining_bursttime;
    
    return next_process;
}

// Round-Robin Scheduling - Process Arrival
struct PCB handle_process_arrival_rr(struct PCB ready_queue[QUEUEMAX], int *queue_cnt, 
                                    struct PCB current_process, struct PCB new_process, 
                                    int timestamp, int time_quantum) {
    
    // If no process is currently running
    if (current_process.process_id == NULLPCB.process_id) {
        new_process.execution_starttime = timestamp;
        int execution_time = (time_quantum < new_process.total_bursttime) ? 
                           time_quantum : new_process.total_bursttime;
        new_process.execution_endtime = timestamp + execution_time;
        new_process.remaining_bursttime = new_process.total_bursttime;
        return new_process;
    } else {
        // Add new process to ready queue
        new_process.execution_starttime = 0;
        new_process.execution_endtime = 0;
        new_process.remaining_bursttime = new_process.total_bursttime;
        ready_queue[*queue_cnt] = new_process;
        (*queue_cnt)++;
        return current_process;
    }
}

// Round-Robin Scheduling - Process Completion
struct PCB handle_process_completion_rr(struct PCB ready_queue[QUEUEMAX], int *queue_cnt, 
                                       int timestamp, int time_quantum) {
    
    if (*queue_cnt == 0) {
        return NULLPCB;
    }
    
    // Find process with earliest arrival time
    int earliest_index = 0;
    for (int i = 1; i < *queue_cnt; i++) {
        if (ready_queue[i].arrival_timestamp < ready_queue[earliest_index].arrival_timestamp) {
            earliest_index = i;
        }
    }
    
    // Remove the selected process from ready queue
    struct PCB next_process = ready_queue[earliest_index];
    for (int i = earliest_index; i < *queue_cnt - 1; i++) {
        ready_queue[i] = ready_queue[i + 1];
    }
    (*queue_cnt)--;
    
    // Update execution times
    next_process.execution_starttime = timestamp;
    int execution_time = (time_quantum < next_process.remaining_bursttime) ? 
                       time_quantum : next_process.remaining_bursttime;
    next_process.execution_endtime = timestamp + execution_time;
    
    return next_process;
}