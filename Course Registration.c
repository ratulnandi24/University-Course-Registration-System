#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NAME_LEN 50
#define MAX 100

//Student Linked List
struct CourseList {
    int courseCode;
    char courseName[NAME_LEN];
    struct CourseList* next;
};

struct Student {
    int id;
    char name[NAME_LEN];
    struct Student* next;
    struct CourseList* courses;
};

//Course Binary Search Tree
struct BstNode {
    int courseCode;
    char courseName[NAME_LEN];
    struct BstNode* left;
    struct BstNode* right;
};

//Queue
struct Queue {
    int studentID[MAX];
    int courseCode[MAX];
    int front;
    int rear;
};

void initQueue(struct Queue* q) {
    q->front = q->rear = -1;
}

int isFull(struct Queue* q) {
    return (q->front == 0 && q->rear == MAX-1) || (q->rear == (q->front-1) % (MAX-1));
}

int isEmpty(struct Queue* q) {
    return q->front == -1;
}

void enqueue(struct Queue* q, int sid, int cid) {
    if(isFull(q)) {
        printf("Queue is full!\n");
        return;
    }
    if(q->front == -1) {
        q->front = q->rear = 0;
    } else if(q->rear == MAX-1 && q->front != 0) {
        q->rear = 0;
    } else {
        q->rear++;
    }
    q->studentID[q->rear] = sid;
    q->courseCode[q->rear] = cid;
    printf("Request added to queue!\n");
}

int dequeue(struct Queue* q, int* sid, int* cid) {
    if(isEmpty(q)) {
        return 0;
    }
    *sid = q->studentID[q->front];
    *cid = q->courseCode[q->front];
    if(q->front == q->rear) {
        q->front = q->rear = -1;
    } else if(q->front == MAX-1) {
        q->front = 0;
    } else {
        q->front++;
    }
    return 1;
}

//Stack
struct Action {
    int sid;
    int cid;
    char cname[NAME_LEN];
};

struct Stack {
    struct Action data[MAX];
    int top;
};

void initStack(struct Stack* s) {
    s->top = -1;
}

int isStackEmpty(struct Stack* s) {
    return s->top == -1;
}

void pushUndo(struct Stack* s, int sid, int cid, const char* cname) {
    if(s->top == MAX-1) {
        printf("Undo stack full!\n");
        return;
    }
    s->top++;
    s->data[s->top].sid = sid;
    s->data[s->top].cid = cid;
    strcpy(s->data[s->top].cname, cname);
}

struct Action popUndo(struct Stack* s) {
    struct Action a;
    a.sid = -1;
    a.cid = -1;
    strcpy(a.cname, "");
    if(!isStackEmpty(s)) {
        a = s->data[s->top];
        s->top--;
    }
    return a;
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

struct Student* findStudent(struct Student* head, int id) {
    while(head) {
        if(head->id == id) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}
//BST
struct BstNode* searchCourse(struct BstNode* root, int cid) {
    if(root == NULL || root->courseCode == cid) {
        return root;
    }
    if(cid < root->courseCode) {
        return searchCourse(root->left, cid);
    } else {
        return searchCourse(root->right, cid);
    }
}

// Core
struct Student* addStudent(struct Student* head, int id, char* name) {
    struct Student* s = (struct Student*)malloc(sizeof(struct Student));
    s->id = id;
    strcpy(s->name, name);
    s->courses = NULL;
    s->next = head;
    printf("Student added!\n");
    return s;
}

void displayStudents(struct Student* head) {
    if(!head) {
        printf("No students available.\n");
        return;
    }
    while(head) {
        printf("ID: %d, Name: %s\n", head->id, head->name);
        struct CourseList* cl = head->courses;
        while(cl) {
            printf("   -> %d %s\n", cl->courseCode, cl->courseName);
            cl = cl->next;
        }
        head = head->next;
    }
}

void searchStudentByID(struct Student* head, int id) {
    struct Student* s = findStudent(head, id);
    if(s) {
        printf("Found Student: ID=%d, Name=%s\n", s->id, s->name);
        struct CourseList* cl = s->courses;
        if(cl == NULL) {
            printf("   No enrolled courses.\n");
        }
        while(cl) {
            printf("   -> %d %s\n", cl->courseCode, cl->courseName);
            cl = cl->next;
        }
    } else {
        printf("Student not found.\n");
    }
}

//Student Delete -----------------
struct Student* deleteStudent(struct Student* head, int sid) {
    struct Student* temp = head;
    struct Student* prev = NULL;

    while(temp) {
        if(temp->id == sid) {
            struct CourseList* cl = temp->courses;
            while(cl) {
                struct CourseList* next = cl->next;
                free(cl);
                cl = next;
            }
            if(prev) {
                prev->next = temp->next;
            } else {
                head = temp->next;
            }
            free(temp);
            printf("Student %d deleted.\n", sid);
            return head;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Student %d not found.\n", sid);
    return head;
}
//BST Course Functions
struct BstNode* insertCourse(struct BstNode* root, int cid, char* cname) {
    if(root == NULL) {
        struct BstNode* n = (struct BstNode*)malloc(sizeof(struct BstNode));
        n->courseCode = cid;
        strcpy(n->courseName, cname);
        n->left = n->right = NULL;
        printf("Course added!\n");
        return n;
    }
    if(cid < root->courseCode) {
        root->left = insertCourse(root->left, cid, cname);
    } else if(cid > root->courseCode) {
        root->right = insertCourse(root->right, cid, cname);
    }
    return root;
}

void inorderCourses(struct BstNode* root) {
    if(root) {
        inorderCourses(root->left);
        printf("%d %s\n", root->courseCode, root->courseName);
        inorderCourses(root->right);
    }
}

struct BstNode* findMinCourse(struct BstNode* node) {
    while(node && node->left) {
        node = node->left;
    }
    return node;
}

struct BstNode* deleteCourse(struct BstNode* root, int cid) {
    if(root == NULL) {
        printf("Course %d not found.\n", cid);
        return NULL;
    }
    if(cid < root->courseCode) {
        root->left = deleteCourse(root->left, cid);
    } else if(cid > root->courseCode) {
        root->right = deleteCourse(root->right, cid);
    } else {
        if(root->left == NULL) {
            struct BstNode* temp = root->right;
            free(root);
            printf("Course %d deleted.\n", cid);
            return temp;
        } else if(root->right == NULL) {
            struct BstNode* temp = root->left;
            free(root);
            printf("Course %d deleted.\n", cid);
            return temp;
        }
        struct BstNode* temp = findMinCourse(root->right);
        root->courseCode = temp->courseCode;
        strcpy(root->courseName, temp->courseName);
        root->right = deleteCourse(root->right, temp->courseCode);
    }
    return root;
}

// Registration
void registerStudentToCourse(struct Student* s, struct BstNode* c, struct Stack* undoStack) {
    if(s == NULL || c == NULL) {
        printf("Invalid student or course!\n");
        return;
    }
    struct CourseList* cl = (struct CourseList*)malloc(sizeof(struct CourseList));
    cl->courseCode = c->courseCode;
    strcpy(cl->courseName, c->courseName);
    cl->next = s->courses;
    s->courses = cl;
    pushUndo(undoStack, s->id, c->courseCode, c->courseName);
    printf("Registered %s to %s\n", s->name, c->courseName);
}

void undoLastAction(struct Student* students, struct Stack* undoStack) {
    if(isStackEmpty(undoStack)) {
        printf("Nothing to undo!\n");
        return;
    }
    struct Action a = popUndo(undoStack);
    struct Student* s = findStudent(students, a.sid);
    if(s) {
        struct CourseList* prev = NULL;
        struct CourseList* cl = s->courses;
        while(cl) {
            if(cl->courseCode == a.cid) {
                if(prev) {
                    prev->next = cl->next;
                } else {
                    s->courses = cl->next;
                }
                free(cl);
                printf("Undo: Removed course %s from student %s\n", a.cname, s->name);
                return;
            }
            prev = cl;
            cl = cl->next;
        }
    }
}

int main() {
    struct BstNode* courseRoot = NULL;
    struct Student* students = NULL;
    struct Queue registrationQueue;
    struct Stack undoStack;

    initQueue(&registrationQueue);
    initStack(&undoStack);

    int choice = 0;

    while(choice != 12) {
        clearScreen();

        printf("\n--- East West Uniersity Course Registration System ---\n");
        printf("1. Add Student\n2. Search Student by ID\n3. Display Students\n");
        printf("4. Add Course\n5. Display Courses\n");
        printf("6. Request Course Registration\n7. Process Registration Requests\n");
        printf("8. Undo Last Registration");
        printf("9. Delete Student\n10. Delete Course\n");
        printf("11. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                int sid; char name[NAME_LEN];
                printf("Enter Student ID: ");
                scanf("%d", &sid);
                printf("Enter Name: ");
                scanf(" %[^\n]", name);
                students = addStudent(students, sid, name);
                break;
            }
            case 2: {
                int sid;
                printf("Enter Student ID to search: ");
                scanf("%d", &sid);
                searchStudentByID(students, sid);
                break;
            }
            case 3: {
                displayStudents(students);
                break;
            }
            case 4: {
                int cid; char cname[NAME_LEN];
                printf("Enter Course ID: "); scanf("%d", &cid);
                printf("Enter Course Name: "); scanf(" %[^\n]", cname);
                courseRoot = insertCourse(courseRoot, cid, cname);
                break;
            }
            case 5: {
                inorderCourses(courseRoot);
                break;
            }
            case 6: {
                int sid, cid;
                printf("Enter Student ID: "); scanf("%d", &sid);
                printf("Enter Course ID: "); scanf("%d", &cid);
                enqueue(&registrationQueue, sid, cid);
                break;
            }
            case 7: {
                int sid, cid;
                while(dequeue(&registrationQueue, &sid, &cid)) {
                    struct Student* s = findStudent(students, sid);
                    struct BstNode* c = searchCourse(courseRoot, cid);
                    registerStudentToCourse(s, c, &undoStack);
                }
                break;
            }
            case 8: {
                undoLastAction(students, &undoStack);
                break;
            }
            case 9: {
                int sid;
                printf("Enter Student ID to delete: ");
                scanf("%d", &sid);
                students = deleteStudent(students, sid);
                break;
            }
            case 10: {
                int cid;
                printf("Enter Course ID to delete: ");
                scanf("%d", &cid);
                courseRoot = deleteCourse(courseRoot, cid);
                break;
            }
            case 11: {
                printf("Exiting...\n");
                break;
            }
            default: {
                printf("Invalid choice.\n");
                break;
            }
        }

        if(choice != 9) {
            printf("\nPress Enter to continue...");
            getchar();
            getchar();
        }
    }

    return 0;
}
