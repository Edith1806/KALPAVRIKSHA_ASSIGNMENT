#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
#include<ctype.h>
#include<unistd.h>

#define LEN 31
#define INPUT_LEN 256
#define TABLE_SIZE 101

typedef enum
{
    READY,
    RUNNING,
    WAITING,
    TERMINATED
}STATE;

typedef enum
{
    PROCESS_COMMAND,
    KILL_COMMAND,
    END_COMMAND,
    INVALID_COMMAND
}COMMAND_TYPE;

typedef struct KillEvent
{
    int pid;
    int kill_time;
    bool applied;
    struct KillEvent *next;
}KillEvent;

typedef struct PCB
{
    char name[LEN];
    int p_id;
    int burst_time;
    int io_start_time;
    int io_duration;
    bool killed;
    int remaining_io_time;
    int remaining_cpu_time;
    int completion_time;
    STATE state;
    struct PCB *hash_next;
    struct PCB *queue_next;
}PCB;

typedef struct
{
    PCB *front;
    PCB *rear;
}Queue;

typedef struct
{
    PCB *table[TABLE_SIZE];
    Queue ready;
    Queue waiting;
    Queue terminated;
    PCB *current;
    KillEvent *kills;
    int process_count;
    int current_time;
}Scheduler;

void enqueue(Queue *queue, PCB *process)
{
    if(queue == NULL || process == NULL)
        return;
    process->queue_next = NULL;
    if(queue->front == NULL)
        queue->front = process;
    else
        queue->rear->queue_next = process;
    queue->rear = process;
}

PCB *dequeue(Queue *queue)
{
    if(queue == NULL || queue->front == NULL)
        return NULL;
    PCB *temp = queue->front;
    queue->front = temp->queue_next;
    if(queue->front == NULL)
        queue->rear = NULL;
    temp->queue_next = NULL;
    return temp;
}

PCB *removeFromQueue(Queue *queue, int pid)
{
    if(queue == NULL)
        return NULL;
    PCB *temp = queue->front;
    PCB *prev = NULL;

    while(temp != NULL && temp->p_id != pid)
    {
        prev = temp;
        temp = temp->queue_next;
    }
    if(temp == NULL)
        return NULL;

    if(prev == NULL)
        queue->front = temp->queue_next;
    else
        prev->queue_next = temp->queue_next;

    if(temp == queue->rear)
        queue->rear = prev;

    temp->queue_next = NULL;
    return temp;
}

PCB *searchHashMap(Scheduler *s, int pid)
{
    if(s == NULL)
        return NULL;
    PCB *temp = s->table[pid % TABLE_SIZE];
    while(temp != NULL && temp->p_id != pid)
        temp = temp->hash_next;
    return temp;
}

PCB *createProcess(const char *name, int pid, int burst_time, int io_start_time, int io_duration)
{
    PCB *newProcess = calloc(1, sizeof(*newProcess));
    if(newProcess == NULL)
        return NULL;
    snprintf(newProcess->name, LEN, "%s", name);
    newProcess->p_id = pid;
    newProcess->burst_time = burst_time;
    newProcess->io_start_time = io_start_time;
    newProcess->io_duration = io_duration;
    newProcess->remaining_cpu_time = burst_time;
    newProcess->state = READY;
    return newProcess;
}

bool processInput(Scheduler *s, const char *input)
{
    if(s == NULL || input == NULL)
        return false;

    char line[INPUT_LEN], name[LEN], extra[2], format[50];
    int pid, burst_time, io_start_time, io_duration;

    snprintf(line, sizeof(line), "%s", input);
    for(int idx = 1; line[idx] != '\0'; idx++)
    {
        if(line[idx] == '-' && isspace((unsigned char)line[idx - 1]) && (line[idx + 1] == '\0' || isspace((unsigned char)line[idx + 1])))
            line[idx] = '0';
    }

    snprintf(format, sizeof(format), "%%%ds %%d %%d %%d %%d %%1s", LEN - 1);
    if(sscanf(line, format, name, &pid, &burst_time, &io_start_time, &io_duration, extra) != 5)
    {
        printf("Error: expected <name> <pid> <burst> <io_start> <io_duration>\n");
        return false;
    }
    if(pid <= 0 || burst_time <= 0 || io_start_time < 0 || io_duration < 0)
    {
        printf("Error: PID and burst must be positive, I/O values cannot be negative\n");
        return false;
    }
    if((io_start_time == 0) != (io_duration == 0))
    {
        printf("Error: I/O start and I/O duration must both be 0 or both be positive\n");
        return false;
    }
    if(io_start_time >= burst_time)
    {
        printf("Error: I/O start time must be less than burst time\n");
        return false;
    }
    if(searchHashMap(s, pid) != NULL)
    {
        printf("Error: PID %d already exists\n", pid);
        return false;
    }

    PCB *pcb_node = createProcess(name, pid, burst_time, io_start_time, io_duration);
    if(pcb_node == NULL)
    {
        printf("Error: memory allocation failed for process %d\n", pid);
        return false;
    }
    pcb_node->hash_next = s->table[pid % TABLE_SIZE];
    s->table[pid % TABLE_SIZE] = pcb_node;
    enqueue(&s->ready, pcb_node);
    s->process_count++;
    return true;
}

COMMAND_TYPE identifyCommand(const char *input)
{
    if(input == NULL)
        return INVALID_COMMAND;
    char command[LEN];
    if(sscanf(input, "%30s", command) != 1)
        return INVALID_COMMAND;
    if(strcmp(command, "KILL") == 0 || strcmp(command, "kill") == 0)
        return KILL_COMMAND;
    if(strcmp(command, "END") == 0 || strcmp(command, "end") == 0)
        return END_COMMAND;
    return PROCESS_COMMAND;
}

bool killInput(KillEvent **kill_head, const char *input)
{
    if(kill_head == NULL || input == NULL)
        return false;
    char command[10], extra[2];
    int pid, kill_time;

    if(sscanf(input, "%9s %d %d %1s", command, &pid, &kill_time, extra) != 3 || pid <= 0 || kill_time < 0)
    {
        printf("Error: expected KILL <pid> <kill_time>\n");
        return false;
    }

    KillEvent *new_event = malloc(sizeof(*new_event));
    if(new_event == NULL)
    {
        printf("Error: memory allocation failed for kill event\n");
        return false;
    }
    new_event->pid = pid;
    new_event->kill_time = kill_time;
    new_event->applied = false;
    new_event->next = NULL;

    while(*kill_head != NULL)
        kill_head = &(*kill_head)->next;
    *kill_head = new_event;
    return true;
}

void readInput(Scheduler *s)
{
    char input[INPUT_LEN];

    printf("Enter processes: <name> <pid> <burst> <io_start> <io_duration>\n");
    printf("Enter kill events: KILL <pid> <kill_time>\n");
    printf("Type END to start the simulation\n");

    while(fgets(input, sizeof(input), stdin) != NULL)
    {
        if(strchr(input, '\n') == NULL && !feof(stdin))
        {
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);
            printf("Error: input line is too long\n");
            continue;
        }
        COMMAND_TYPE type = identifyCommand(input);
        if(type == END_COMMAND)
            break;
        if(type == KILL_COMMAND)
            killInput(&s->kills, input);
        else if(type == PROCESS_COMMAND)
            processInput(s, input);
    }
}

void terminateProcess(Scheduler *s, PCB *process)
{
    process->state = TERMINATED;
    process->completion_time = s->current_time;
    enqueue(&s->terminated, process);
}

void applyKillEvents(Scheduler *s)
{
    for(KillEvent *event = s->kills;
        event != NULL;
        event = event->next)
    {
        if(event->kill_time != s->current_time || event->applied)
            continue;
        event->applied = true;
        PCB *process = searchHashMap(s, event->pid);

        if(process == NULL)
        {
            printf("Time %d: kill failed, PID %d does not exist\n",
                   s->current_time, event->pid);
            continue;
        }
        if(process->state == TERMINATED)
        {
            printf("Time %d: kill failed, PID %d is already terminated\n",
                   s->current_time, event->pid);
            continue;
        }
        if(process->state == READY)
            removeFromQueue(&s->ready, event->pid);
        else if(process->state == WAITING)
            removeFromQueue(&s->waiting, event->pid);
        else
            s->current = NULL;

        process->killed = true;

        printf("Time %d: PID %d killed\n",
               s->current_time, event->pid);

        terminateProcess(s, process);
    }
}

void updateWaitingQueue(Scheduler *s)
{
    PCB *process = s->waiting.front;

    while(process != NULL)
    {
        PCB *next = process->queue_next;
        if(--process->remaining_io_time == 0)
        {
            removeFromQueue(&s->waiting, process->p_id);
            process->state = READY;
            enqueue(&s->ready, process);
            printf("Time %d: PID %d completed I/O\n", s->current_time, process->p_id);
        }
        process = next;
    }
}

void finishTick(Scheduler *s)
{
    PCB *process = s->current;
    if(process == NULL)
        return;

    if(process->remaining_cpu_time == 0)
    {
        printf("Time %d: PID %d completed\n", s->current_time, process->p_id);
        terminateProcess(s, process);
        s->current = NULL;
    }
    else if(process->io_duration > 0 && process->burst_time - process->remaining_cpu_time == process->io_start_time)
    {
        printf("Time %d: PID %d started I/O\n", s->current_time, process->p_id);
        process->state = WAITING;
        process->remaining_io_time = process->io_duration;
        enqueue(&s->waiting, process);
        s->current = NULL;
    }
}

void runScheduler(Scheduler *s)
{
    while(s->current != NULL || s->ready.front != NULL || s->waiting.front != NULL)
    {
        applyKillEvents(s);
        if(s->current == NULL && s->ready.front != NULL)
        {
            s->current = dequeue(&s->ready);
            s->current->state = RUNNING;
        }
        if(s->current == NULL && s->waiting.front == NULL)
            break;
        if(s->current != NULL)
        {
            printf("Time %d-%d: running %s (PID %d)\n", s->current_time, s->current_time + 1, s->current->name, s->current->p_id);
            s->current->remaining_cpu_time--;
        }
        else
        {
            printf("Time %d-%d: CPU idle\n", s->current_time, s->current_time + 1);
        }
        fflush(stdout);
        sleep(1);
        s->current_time++;
        updateWaitingQueue(s);
        finishTick(s);
    }

    for(KillEvent *event = s->kills; event != NULL; event = event->next)
    {
        if(!event->applied && event->kill_time >= s->current_time)
        {
            printf("Kill for PID %d at time %d not applied, simulation had already ended\n", event->pid, event->kill_time);
        }
    }
}

int compareByPid(const void *first, const void *second)
{
    const PCB *a = *(PCB * const *)first;
    const PCB *b = *(PCB * const *)second;
    return (a->p_id > b->p_id) - (a->p_id < b->p_id);
}

bool displayResults(Scheduler *s)
{
    PCB **list = malloc(s->process_count * sizeof(*list));
    if(list == NULL)
        return false;

    int total = 0;
    bool any_killed = false;
    while(s->terminated.front != NULL)
    {
        list[total] = dequeue(&s->terminated);
        any_killed = any_killed || list[total]->killed;
        total++;
    }
    qsort(list, total, sizeof(*list), compareByPid);

    printf("\n%-8s%-32s%-6s%-6s", "PID", "Name", "CPU", "IO");
    if(any_killed)
        printf("%-16s", "Status");
    
    printf("%-12s%s\n", "Turnaround", "Waiting");
    for(int idx = 0; idx < total; idx++)
    {
        PCB *p = list[idx];
        printf("%-8d%-32s%-6d%-6d", p->p_id, p->name, p->burst_time, p->io_duration);
        if(p->killed)
        {
            char status[24];
            snprintf(status, sizeof(status), "KILLED at %d", p->completion_time);
            printf("%-16s%-12s%s\n", status, "-", "-");
            continue;
        }
        if(any_killed)
        {
            printf("%-16s", "OK");
        }
        printf("%-12d%d\n", p->completion_time, p->completion_time - p->burst_time);
    }
    free(list);
    return true;
}

void cleanup(Scheduler *s)
{
    for(int idx = 0; idx < TABLE_SIZE; idx++)
    {
        while(s->table[idx] != NULL)
        {
            PCB *process = s->table[idx];
            s->table[idx] = process->hash_next;
            free(process);
        }
    }
    while(s->kills != NULL)
    {
        KillEvent *event = s->kills;
        s->kills = event->next;
        free(event);
    }
}

int main(void)
{
    Scheduler s = {0};
    int status = EXIT_FAILURE;
    readInput(&s);
    if(s.process_count == 0)
    {
        printf("Error: no valid processes to schedule\n");
    }
    else
    {
        runScheduler(&s);
        if(displayResults(&s))
            status = EXIT_SUCCESS;
        else
            printf("Error: could not display results\n");
    }
    cleanup(&s);
    return status;
}