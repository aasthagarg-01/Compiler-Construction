#include <iostream>
#include <map>
#include <vector>
#include <stack>
#include <queue>
#include <set>
using namespace std;

struct Node
{
    int id; //state number
    map<char, vector<Node*>> transitions; //transitions on input symbol
    vector<Node*> epsilon; //epsilon-transitions

    Node(int stateID)
    {
        id=stateID;
    }
};

struct NFA
{
    Node* start;
    Node* end;
};

int stateCount=0;

NFA createSymbolNFA(char symbol)
{
    Node* start= new Node(stateCount++);
    Node* end= new Node(stateCount++);
    start-> transitions[symbol].push_back(end);
    return {start,end};
}

NFA concatenate(NFA first, NFA second)
{
    first.end->epsilon.push_back(second.start);
    return {first.start, second.end};
}

NFA unite(NFA first, NFA second)
{
    Node* newStart= new Node(stateCount++);
    Node* newEnd= new Node(stateCount++);

    newStart->epsilon.push_back(first.start);
    newStart->epsilon.push_back(second.start);
    
    first.end->epsilon.push_back(newEnd);
    second.end->epsilon.push_back(newEnd);

    return {newStart,newEnd};
}

NFA KleeneStar(NFA first)
{
    Node* newStart= new Node(stateCount++); 
    Node* newEnd= new Node(stateCount++);   

    newStart->epsilon.push_back(first.start); //new start->old start
    newStart->epsilon.push_back(newEnd);      //new start->new end(accepts empty string)

    first.end->epsilon.push_back(first.start); //old end->old start(repeat)
    first.end->epsilon.push_back(newEnd);      //old end->new end(finish)

    return {newStart,newEnd};
}

string addConcatenation(string regex)
{
    string result;
    for(int i=0;i<regex.length();i++)
    {
        result+=regex[i]; //decide whether to add concatenation operator(.)

        if(i==regex.length()-1) continue; //last character, no need to check next character

        char current=regex[i];
        char next=regex[i+1];

        if(isalnum(current) && isalnum(next)) result+='.';
        else if (isalnum(current) && next == '(') result+='.';
        else if (current == ')' && isalnum(next)) result+='.';
        else if (current == ')' && next == '(') result+='.';
        else if (current == '*' && isalnum(next)) result+='.';
        else if (current == '*' && next == '(') result+='.';
    }
    return result;
}

int precedence(char op)
{
    if(op=='*') return 3;
    if(op=='.') return 2;
    if(op=='|') return 1;
    return 0;
}

string infixToPostfix(string regex)
{
    stack<char> st;
    string postfix;

    for (char ch : regex)
    {
        if (isalnum(ch))
        {
            postfix += ch;
        }
        else if (ch == '(')
        {
            st.push(ch);
        }
        else if (ch == ')')
        {
            while (st.top() != '(')
            {
                postfix += st.top();
                st.pop();
            }

            st.pop();
        }
        else
        {
            while (!st.empty() &&
                   st.top() != '(' &&
                   precedence(st.top()) >= precedence(ch))
            {
                postfix += st.top();
                st.pop();
            }

            st.push(ch);
        }
    }

    while (!st.empty())
    {
        postfix += st.top();
        st.pop();
    }

    return postfix;
}

NFA regexToNFA(string postfix)
{
    stack<NFA> st;

    for(char ch : postfix)
    {
        if(isalnum(ch))
        {
            st.push(createSymbolNFA(ch));
        }
        else if(ch == '.')
        {
            NFA second = st.top();
            st.pop();

            NFA first = st.top();
            st.pop();

            st.push(concatenate(first, second));
        }
        else if(ch == '|')
        {
            NFA second = st.top();
            st.pop();

            NFA first = st.top();
            st.pop();

            st.push(unite(first, second));
        }
        else if(ch == '*')
        {
            NFA first = st.top();
            st.pop();

            st.push(KleeneStar(first));
        }
    }

    return st.top();
}

void printNFA(NFA nfa)
{
    queue<Node*> q;
    set<Node*> visited;

    q.push(nfa.start);
    visited.insert(nfa.start);

    cout << "\nStart State : " << nfa.start->id << endl;
    cout << "Final State : " << nfa.end->id << endl;
    cout << "\nNFA Transitions:\n";

    while (!q.empty())
    {
        Node* current = q.front();
        q.pop();

        // Print normal transitions
        for (auto transition : current->transitions)
        {
            char symbol = transition.first;

            for (Node* next : transition.second)
            {
                cout << "State " << current->id
                     << " --" << symbol << "--> State "
                     << next->id << endl;

                if (visited.find(next) == visited.end())
                {
                    visited.insert(next);
                    q.push(next);
                }
            }
        }

        // Print epsilon transitions
        for (Node* next : current->epsilon)
        {
            cout << "State " << current->id
                 << " --eps--> State "
                 << next->id << endl;

            if (visited.find(next) == visited.end())
            {
                visited.insert(next);
                q.push(next);
            }
        }
    }
}

int main()
{
    string regex;

    cout << "Enter Regular Expression: ";
    cin >> regex;

    regex = addConcatenation(regex);
    cout << "After adding '.' : " << regex << endl;
    string postfix = infixToPostfix(regex);
    cout << "Postfix : " << postfix << endl;
    NFA finalNFA = regexToNFA(postfix);
    printNFA(finalNFA);

    return 0;
}