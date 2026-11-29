/*
Problem Name: Regular Expression to NFA Conversion

Question:
Write a C program that takes a regular expression as input and
converts it into a Non-deterministic Finite Automaton (NFA).

The program should generate and display the transition table
based on the given regular expression.

The program should support the following operations:

1. Concatenation of symbols (e.g., ab).
2. Union operation using the OR operator (|), e.g., a|b.
3. Kleene Star (*) operation (e.g., a* or b*).
4. Epsilon (e) transitions between states.
5. Display the current state, input symbol, and next state
   in the transition table.

Example Input:
a|b

Example Output:
Given regular expression: a|b

Transition Table:
Current State | Input | Next State
    q[1]      |   e   | q[2], q[4]
    q[2]      |   a   | q[3]
    q[3]      |   e   | q[6]
    q[4]      |   b   | q[5]
    q[5]      |   e   | q[6]

Note: The program demonstrates NFA construction using
epsilon transitions for supported regular expression patterns.
*/

#include<stdio.h>
#include<string.h>
int main()
{
	char reg[20]; int q[20][3],i=0,j=1,len,a,b;
	for(a=0;a<20;a++) for(b=0;b<3;b++) q[a][b]=0;
	scanf("%s",reg);
	printf("Given regular expression: %s\n",reg);
	len=strlen(reg);
	while(i<len)
	{
		if(reg[i]=='a'&&reg[i+1]!='|'&&reg[i+1]!='*') { q[j][0]=j+1; j++; }
		if(reg[i]=='b'&&reg[i+1]!='|'&&reg[i+1]!='*') {	q[j][1]=j+1; j++;	}
		if(reg[i]=='e'&&reg[i+1]!='|'&&reg[i+1]!='*') {	q[j][2]=j+1; j++;	}
		if(reg[i]=='a'&&reg[i+1]=='|'&&reg[i+2]=='b')
		{
		  q[j][2]=((j+1)*10)+(j+3); j++;
		  q[j][0]=j+1; j++;
			q[j][2]=j+3; j++;
			q[j][1]=j+1; j++;
			q[j][2]=j+1; j++;
			i=i+2;
		}
		if(reg[i]=='b'&&reg[i+1]=='|'&&reg[i+2]=='a')
		{
			q[j][2]=((j+1)*10)+(j+3); j++;
			q[j][1]=j+1; j++;
			q[j][2]=j+3; j++;
			q[j][0]=j+1; j++;
			q[j][2]=j+1; j++;
			i=i+2;
		}
		if(reg[i]=='a'&&reg[i+1]=='*')
		{
			q[j][2]=((j+1)*10)+(j+3); j++;
			q[j][0]=j+1; j++;
			q[j][2]=((j+1)*10)+(j-1); j++;
		}
		if(reg[i]=='b'&&reg[i+1]=='*')
		{
			q[j][2]=((j+1)*10)+(j+3); j++;
			q[j][1]=j+1; j++;
			q[j][2]=((j+1)*10)+(j-1); j++;
		}
		if(reg[i]==')'&&reg[i+1]=='*')
		{
			q[0][2]=((j+1)*10)+1;
			q[j][2]=((j+1)*10)+1;
			j++;
		}
		i++;
	}
	printf("\n\tTransition Table \n");
	printf("_____________________________________\n");
	printf("Current State |\tInput |\tNext State");
	printf("\n_____________________________________\n");
	for(i=0;i<=j;i++)
	{
		if(q[i][0]!=0) printf("\n  q[%d]\t      |   a   |  q[%d]",i,q[i][0]);
		if(q[i][1]!=0) printf("\n  q[%d]\t      |   b   |  q[%d]",i,q[i][1]);
		if(q[i][2]!=0)
		{
			if(q[i][2]<10) printf("\n  q[%d]\t      |   e   |  q[%d]",i,q[i][2]);
			else printf("\n  q[%d]\t      |   e   |  q[%d] , q[%d]",i,q[i][2]/10,q[i][2]%10);
		}
	}
	printf("\n_____________________________________\n");
	return 0;
}