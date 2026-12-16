typedef struct elem {
    int inf;
    struct elem *left;
    struct elem *right;
} Elem;

typedef struct {
    Elem *BegL;
    Elem *EndL;
} Deque;

int is_empty(Deque *d);

void push_front(Deque *d, int number);
void push_back(Deque *d, int number);

int pop_front(Deque *d);
int pop_back(Deque *d);