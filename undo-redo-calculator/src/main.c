#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COMMAND_SIZE 20

typedef struct Move {
    char operator;
    int value;
    /* These two values let undo/redo restore state directly. */
    int previous_value;
    int next_value;
    struct Move *next;
} Move;

static Move *undo_top = NULL;
static Move *redo_top = NULL;
static int current_value = 0;

static int calculate_result(char operator, int value, int *result);
static int is_valid_operator(char operator);
static Move *create_move(char operator, int value, int previous_value, int next_value);
static void push(Move **top, Move *move);
static Move *pop(Move **top);
static void clear_stack(Move **top);
static void make_move(char operator, int value);
static void undo_move(void);
static void redo_move(void);
static void display_stack(const char *name, Move *top);
static void display_state(void);
static void print_help(void);

int main(void)
{
    char command[COMMAND_SIZE];

    printf("Undo/Redo Calculator in C\n");
    print_help();

    while (1) {
        printf("\n> ");

        if (scanf("%19s", command) != 1) {
            printf("Input error. Exiting.\n");
            break;
        }

        if (strcmp(command, "move") == 0) {
            char operator;
            int value;

            printf("Operator (+, -, *, /): ");
            if (scanf(" %c", &operator) != 1) {
                printf("Invalid operator input.\n");
                continue;
            }

            printf("Value: ");
            if (scanf("%d", &value) != 1) {
                printf("Invalid number input.\n");
                break;
            }

            make_move(operator, value);
        } else if (strcmp(command, "undo") == 0) {
            undo_move();
        } else if (strcmp(command, "redo") == 0) {
            redo_move();
        } else if (strcmp(command, "state") == 0) {
            display_state();
        } else if (strcmp(command, "undo_stack") == 0) {
            display_stack("Undo stack", undo_top);
        } else if (strcmp(command, "redo_stack") == 0) {
            display_stack("Redo stack", redo_top);
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Unknown command. Type 'help' to see commands.\n");
        }
    }

    clear_stack(&undo_top);
    clear_stack(&redo_top);
    return 0;
}

static int calculate_result(char operator, int value, int *result)
{
    if (operator == '+') {
        *result = current_value + value;
    } else if (operator == '-') {
        *result = current_value - value;
    } else if (operator == '*') {
        *result = current_value * value;
    } else if (operator == '/') {
        if (value == 0) {
            printf("Cannot divide by zero.\n");
            return 0;
        }

        *result = current_value / value;
    } else {
        printf("Invalid operator. Use +, -, *, or /.\n");
        return 0;
    }

    return 1;
}

static int is_valid_operator(char operator)
{
    return operator == '+' || operator == '-' || operator == '*' || operator == '/';
}

static Move *create_move(char operator, int value, int previous_value, int next_value)
{
    Move *new_move = malloc(sizeof(Move));

    if (new_move == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    new_move->operator = operator;
    new_move->value = value;
    new_move->previous_value = previous_value;
    new_move->next_value = next_value;
    new_move->next = NULL;
    return new_move;
}

static void push(Move **top, Move *move)
{
    if (move == NULL) {
        return;
    }

    /* Insert the move at the top of the stack. */
    move->next = *top;
    *top = move;
}

static Move *pop(Move **top)
{
    Move *removed;

    if (*top == NULL) {
        return NULL;
    }

    /* Remove the latest move and detach it from the stack. */
    removed = *top;
    *top = (*top)->next;
    removed->next = NULL;
    return removed;
}

static void clear_stack(Move **top)
{
    Move *current = *top;

    while (current != NULL) {
        Move *next = current->next;
        free(current);
        current = next;
    }

    *top = NULL;
}

static void make_move(char operator, int value)
{
    int next_value;
    Move *move;

    if (!is_valid_operator(operator)) {
        printf("Invalid operator. Use +, -, *, or /.\n");
        return;
    }

    if (!calculate_result(operator, value, &next_value)) {
        return;
    }

    move = create_move(operator, value, current_value, next_value);
    if (move == NULL) {
        return;
    }

    current_value = next_value;
    push(&undo_top, move);

    /* A new move creates a new path, so old redo history is invalid. */
    clear_stack(&redo_top);

    display_state();
}

static void undo_move(void)
{
    Move *move = pop(&undo_top);

    if (move == NULL) {
        printf("Undo stack is empty.\n");
        return;
    }

    current_value = move->previous_value;
    push(&redo_top, move);

    display_state();
}

static void redo_move(void)
{
    Move *move = pop(&redo_top);

    if (move == NULL) {
        printf("Redo stack is empty.\n");
        return;
    }

    current_value = move->next_value;
    push(&undo_top, move);

    display_state();
}

static void display_stack(const char *name, Move *top)
{
    Move *current = top;

    printf("%s: ", name);

    if (current == NULL) {
        printf("empty\n");
        return;
    }

    while (current != NULL) {
        printf("[%d %c %d = %d]",
               current->previous_value,
               current->operator,
               current->value,
               current->next_value);
        current = current->next;

        if (current != NULL) {
            printf(" -> ");
        }
    }

    printf("\n");
}

static void display_state(void)
{
    printf("Current value: %d\n", current_value);
}

static void print_help(void)
{
    printf("\nCommands:\n");
    printf("  move        apply a new operation\n");
    printf("  undo        undo the last operation\n");
    printf("  redo        redo the last undone operation\n");
    printf("  state       show current value\n");
    printf("  undo_stack  show undo stack\n");
    printf("  redo_stack  show redo stack\n");
    printf("  help        show this help message\n");
    printf("  quit        exit the program\n");
}
