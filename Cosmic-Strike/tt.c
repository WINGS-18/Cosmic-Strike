#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <string.h>

char keyGiver() {
    if(kbhit()) {
        return _getch();
    }
    return'\0';
}

//handles directions

typedef enum {
    left, right, up, down
} Direction;

typedef struct Node{
    char val;
    struct Node* next;
    struct Node* prev;
    int x, y;
    Direction d;
} Node;

//snake combo of nodes

typedef struct {
    Node* head;
    Node* tail;
} Snake;

void node_init(Snake* snake, int x, int y, Direction d) {
    snake->tail->x = x;
    snake->tail->y = y;
    snake->tail->d = d;
}

void snake_push_back(Snake* snake, char val) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->val = val;
    newNode->next = NULL;
    newNode->prev = NULL;

    if(snake->head == NULL) {
        snake->head = newNode;
        snake->tail = newNode;
    }else{
        snake->tail->next = newNode;
        newNode->prev = snake->tail;
        newNode->next = snake->head;
        snake->head->prev = newNode;
        snake->tail = newNode;
    }
}

void snake_push_front(Snake* snake) {
    snake->head = snake->tail;
    snake->head->x = snake->tail->next->x;
    snake->head->y = snake->tail->next->y;
    snake->head->d = snake->tail->next->d;
    snake->tail = snake->tail->prev;
}

int snake_delete(Snake* snake) {
    if(snake->head == NULL){
        return 0;
    }

    if(snake->tail != NULL) {
        snake->tail->next = NULL;
    }

    Node* temp = snake->head;

    while(temp != NULL) {
        snake->head = snake->head->next;
        free(temp);
        temp = snake->head;
    }
    snake->tail = NULL;
}

void snake_coordinateChanger(Snake* snake) {
    switch(snake->head->d) {
        case left:
            snake->head->x -= 1;
            break;
        case right:
            snake->head->x += 1;
            break;
        case up:
            snake->head->y -= 1;
            break;
        case down:
            snake->head->y += 1;
            break;
        default:
            break;
    }
}

void node_directionChanger(Snake* snake, char key) {
    switch(key) {
        case 'w':
            if(snake->head->d != down)
            snake->head->d = up;
            break;
        case 's':
            if(snake->head->d != up)
            snake->head->d = down;
            break;
        case 'a':
            if(snake->head->d != right)
            snake->head->d = left;
            break;
        case 'd':
        if(snake->head->d != left)
            snake->head->d = right;
            break;
        default:
            break;
    }
}

typedef struct {
    char grid[30][30];
} Frame;

void frame_gridReset(Frame* f) {
    memset(f->grid, ' ', sizeof(f->grid));
}

void frame_nodeInsert(Frame* f, Snake* snake) {
    Node* temp = NULL;

    while(temp != snake->head) {
        if(temp == NULL) {
            temp = snake->head;
        }
        f->grid[temp->y][temp->x] = temp->val;
        temp = temp->next;
    }
}

void frame_printGrid(Frame* f) {
    for(int i = 0; i < 30; i++) {
        for(int j = 0; j < 30; j++) {
            printf(" %c", f->grid[i][j]);
        }
        printf("\n");
    }
}

void node_printer(Snake* snake) {
    printf("(%d , %d)", snake->head->x, snake->head->y);
    printf("    (%d , %d)", snake->head->next->x, snake->head->next->y);
    printf("    (%d , %d)\n", snake->tail->x, snake->tail->y);
}

void clearScreen() {
    printf("\033[2J\033[H");
}

int gameRunner(Snake* snake, Frame* f) {
    char key;
    while(1) {
        //node_printer(snake);
        key = keyGiver();
        if(key == 'e') return 0;
        snake_push_front(snake);
        node_directionChanger(snake, key);
        snake_coordinateChanger(snake);
        frame_gridReset(f);
        frame_nodeInsert(f, snake);
        frame_printGrid(f);
        Sleep(90);
        clearScreen();
    }
}

int main() {
    Frame f;
    frame_gridReset(&f);
    //frame_printGrid(&f);

    Snake snake = {NULL, NULL};
    snake_push_back(&snake, 'O');
    node_init(&snake, 0, 0, right);
    snake_push_back(&snake, 'O');
    node_init(&snake, 1, 0, right);
    snake_push_back(&snake, 'O');
    node_init(&snake, 2, 0, right);
    // frame_nodeInsert(&f, &snake);
    // frame_printGrid(&f);
    gameRunner(&snake, &f);
    snake_delete(&snake);
    return 0;
}