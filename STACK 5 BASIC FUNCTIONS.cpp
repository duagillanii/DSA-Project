#include<iostream>
#include<stack>
using namespace std;
void printStack (stack<int> s)
{
	while (!s.empty())
	{
	   cout << 	s.top() << endl;
		s.pop();
	}
}
int main ()
{
	//empty, size ,push , pop , top
	stack<int>numbersStack;
	numbersStack.push(4);
	numbersStack.push(5);
	numbersStack.push(9);
	numbersStack.pop();
	printStack (numbersStack);
	if (numbersStack.empty())
	
		cout << "Stack is empty " << endl;
		
	
	else 
	cout << "Stack is not empty " << endl;
	cout << "Stack size is :" << numbersStack.size() << endl;
	
	
}
