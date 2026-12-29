
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Script { int id;
char usn[20], name[50], subject[20];
char facultyID[20], facultyName[50];
float marks;
char status[15];
struct Script *next;
};
struct QNode { struct Script *data; struct QNode *next; };
struct StackNode { struct Script *data; struct StackNode
*next; };
struct Script *head = NULL;
struct QNode *front = NULL, *rear = NULL;
struct StackNode *top = NULL;
struct Script *searchID(int id) {
struct Script *t = head;
while (t != NULL) {
if (t->id == id) return t;
t = t->next;
} return NULL;
}
int enqueue(struct Script *s) {
struct QNode *n = malloc(sizeof(struct QNode));
if (n == NULL) return 0;
n->data = s; n->next = NULL;
if (rear == NULL) front = rear = n;
else { rear->next = n; rear = n; }
return 1;
}
struct Script *dequeue(void) {
if (front == NULL) return NULL;
struct QNode *t = front;
struct Script *s = t->data;
front = front->next;
if (front == NULL) rear = NULL;
free(t);
return s;
}
void push(struct Script *s) {
struct StackNode *n = malloc(sizeof(struct StackNode));
if (n == NULL) {
printf("Stack memory unavailable!\n");
return;
}
n->data = s; n->next = top; top = n;
}
void registerScript(void) {
struct Script *n = malloc(sizeof(struct Script));
if (n == NULL) {
printf("Memory allocation failed!\n");
return;
}
printf("Enter Script ID: ");
scanf("%d", &n->id);
if (searchID(n->id) != NULL) {
printf("Duplicate Script ID!\n");
free(n); return;
}
printf("Enter Student USN: ");
scanf("%19s", n->usn);
printf("Enter Student Name (one word): ");
scanf("%49s", n->name);
printf("Enter Subject Code: ");
scanf("%19s", n->subject);
strcpy(n->facultyID, "NotAssigned");
strcpy(n->facultyName, "NotAssigned");
strcpy(n->status, "Pending");
n->marks = -1; n->next = NULL;
if (!enqueue(n)) {
printf("Queue memory allocation failed!\n");
free(n); return;
}
if (head == NULL) head = n;
else {
struct Script *t = head;
while (t->next != NULL) t = t->next;
t->next = n;
}
printf("Script Registered Successfully!\n");
}
void assignScript(void) {
if (front == NULL) {
printf("Evaluation Queue is Empty!\n");
return;
}
struct Script *s = dequeue();
printf("Assigning Script ID: %d\n", s->id);
printf("Enter Faculty ID: ");
scanf("%19s", s->facultyID);
printf("Enter Faculty Name (one word): ");
scanf("%49s", s->facultyName);
strcpy(s->status, "Assigned");
printf("Script Assigned Successfully!\n");
}
void submitMarks(void) {
int id; float marks;
printf("Enter Script ID: ");
scanf("%d", &id);
struct Script *s = searchID(id);
if (s == NULL) {
printf("Invalid Script ID!\n"); return;
}
if (strcmp(s->status, "Completed") == 0) {
printf("Marks Already Submitted!\n"); return;
}
if (strcmp(s->status, "Pending") == 0) {
printf("Script Not Yet Assigned!\n"); return;
}
printf("Enter Marks (0-100): ");
scanf("%f", &marks);
if (marks < 0 || marks > 100) {
printf("Invalid Marks!\n"); return;
}
s->marks = marks;
strcpy(s->status, "Completed");
push(s);
printf("Marks Submitted Successfully!\n");
}
void displayStatus(char status[]) {
struct Script *t = head; int found = 0;
printf("\n--- %s Scripts ---\n", status);
while (t != NULL) {
if (strcmp(t->status, status) == 0) {
printf("\nScript ID: %d", t->id);
printf("\nStudent USN: %s", t->usn);
printf("\nStudent Name: %s", t->name);
printf("\nSubject Code: %s", t->subject);
printf("\nFaculty: %s", t->facultyName);
if (strcmp(status, "Completed") == 0)
printf("\nMarks: %.2f", t->marks);
printf("\nStatus: %s\n", t->status);
found = 1;
}
t = t->next;
}
if (!found) printf("No Records Found!\n");
}
void searchUSN(char usn[]) {
struct Script *t = head; int found = 0;
while (t != NULL) {
if (strcmp(t->usn, usn) == 0) {
printf("\nScript ID: %d", t->id);
printf("\nStudent: %s", t->name);
printf("\nSubject: %s", t->subject);
printf("\nStatus: %s\n", t->status);
found = 1;
}
t = t->next;
}
if (!found) printf("Script Not Found!\n");
}
void searchScript(void) {
int ch, id; char usn[20];
printf("1. Search by Script ID\n");
printf("2. Search by Student USN\n");
printf("Enter Choice: ");
scanf("%d", &ch);
if (ch == 1) {
printf("Enter Script ID: ");
scanf("%d", &id);
struct Script *s = searchID(id);
if (s == NULL) printf("Script Not Found!\n");
else {
printf("Student: %s\nUSN: %s\n", s->name, s->usn);
printf("Subject: %s\nFaculty: %s\n", s->subject, s->facultyName);
printf("Status: %s\n", s->status);
if (s->marks >= 0) printf("Marks: %.2f\n", s->marks);
}
} else if (ch == 2) {
printf("Enter Student USN: ");
scanf("%19s", usn);
searchUSN(usn);
} else printf("Invalid Choice!\n");
}
void recentCompleted(void) {
struct StackNode *t = top;
if (t == NULL) {
printf("No Completed Scripts!\n"); return;
}
printf("\nRecently Completed Scripts:\n");
while (t != NULL) {
printf("Script ID: %d | Student: %s | Marks: %.2f\n",
t->data->id, t->data->name, t->data->marks);
t = t->next;
}
}
void cleanup(void) {
struct QNode *q;
struct StackNode *s;
struct Script *p;
while (front != NULL) {
q = front; front = front->next; free(q);
}
while (top != NULL) {
s = top; top = top->next; free(s);
}
while (head != NULL) {
p = head; head = head->next; free(p);
}
rear = NULL;
}
int main(void) {
int choice;
while (1) {
printf("\n===== COLLEGE EXAMINATION SYSTEM =====\n1.Register\n2.Assign\n3.Submit\nMarks\n4.Pending\n5.Assigned\n6.Completed\n7.Search\n8.Recently Completed\n9.Exit\n");
printf("Enter Choice: "); scanf("%d", &choice);
switch (choice) {
case 1: registerScript(); break; case 2: assignScript(); break;
case 3: submitMarks(); break; case 4: displayStatus("Pending"); break;
case 5: displayStatus("Assigned"); break; case 6: displayStatus("Completed"); break;
case 7: searchScript(); break; case 8: recentCompleted(); break;
case 9: cleanup(); printf("Exiting System!\n"); return 0;
default: printf("Invalid Choice! Try Again.\n");
}
}
}
