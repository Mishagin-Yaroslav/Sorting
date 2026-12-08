typedef struct elem {
    int inf;
    struct elem *left;
    struct elem *right;
} Elem;

int is_empty(void);


void push_front(int number);

void push_back(int number);

int pop_front(void);

int pop_back(void);