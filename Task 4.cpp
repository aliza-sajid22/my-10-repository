#include<iostream>
using namespace std;
class node {
public:
	int data;
	node* next;
};
void printlist(node* head) {
	if (head == NULL) {
		return ;
	}
	cout << head->data<<" ";
	printlist(head->next);
}
int main() {
	node* first = new node();
	node* second = new node();
	node* third = new node();


	first->data = 10;
	first->next = second;
	cout <<endl;
	second->data = 20;
	second->next = third;
	third->data = 30;
	third->next = NULL;
	cout << "print all" << endl;
	printlist(first);
	cout << endl;
	return 0;
}