#include <iostream>
#include <fstream>
#include <string>

using namespace std;

typedef string Info;

struct Elem
{
    Elem* link;
    Info info;
};

void enqueue(Elem*& first, Elem*& last, Info value);
Info dequeue(Elem*& first, Elem*& last);
bool createQueueFromFile(Elem*& first, Elem*& last, const string& fileName);
void printQueue(Elem* first);
void findShortestAndLongestWords(Elem* first, string& shortestWord, int& shortestNumber,
    string& longestWord, int& longestNumber);
void copyPartBetweenWords(Elem* first, Elem*& newFirst, Elem*& newLast,
    int firstNumber, int secondNumber);
void deleteQueue(Elem*& first, Elem*& last);

int main()
{
    Elem* first = NULL;
    Elem* last = NULL;

    Elem* newFirst = NULL;
    Elem* newLast = NULL;

    string fileName;

    cout << "Enter file name: ";
    cin >> fileName;

    if (!createQueueFromFile(first, last, fileName))
    {
        cout << "File was not opened!" << endl;
        return 1;
    }

    if (first == NULL)
    {
        cout << "Queue is empty!" << endl;
        return 1;
    }

    cout << "\nQueue content:" << endl;
    printQueue(first);

    string shortestWord;
    string longestWord;
    int shortestNumber;
    int longestNumber;

    findShortestAndLongestWords(first, shortestWord, shortestNumber,
        longestWord, longestNumber);

    cout << "\nShortest word: " << shortestWord
        << ", number: " << shortestNumber << endl;

    cout << "Longest word: " << longestWord
        << ", number: " << longestNumber << endl;

    copyPartBetweenWords(first, newFirst, newLast,
        shortestNumber, longestNumber);

    cout << "\nNew queue between shortest and longest words:" << endl;

    if (newFirst == NULL)
        cout << "There are no words between them." << endl;
    else
        printQueue(newFirst);

    deleteQueue(first, last);
    deleteQueue(newFirst, newLast);

    return 0;
}

void enqueue(Elem*& first, Elem*& last, Info value)
{
    Elem* tmp = new Elem;
    tmp->info = value;
    tmp->link = NULL;

    if (last != NULL)
        last->link = tmp;

    last = tmp;

    if (first == NULL)
        first = tmp;
}

Info dequeue(Elem*& first, Elem*& last)
{
    Elem* tmp = first->link;
    Info value = first->info;

    delete first;

    first = tmp;

    if (first == NULL)
        last = NULL;

    return value;
}

bool createQueueFromFile(Elem*& first, Elem*& last, const string& fileName)
{
    ifstream file(fileName);

    if (!file.is_open())
        return false;

    string word;

    while (file >> word)
    {
        enqueue(first, last, word);
    }

    file.close();

    return true;
}

void printQueue(Elem* first)
{
    Elem* current = first;
    int number = 1;

    while (current != NULL)
    {
        cout << number << ". " << current->info << endl;
        current = current->link;
        number++;
    }
}

void findShortestAndLongestWords(Elem* first, string& shortestWord, int& shortestNumber,
    string& longestWord, int& longestNumber)
{
    Elem* current = first;

    shortestWord = current->info;
    longestWord = current->info;

    shortestNumber = 1;
    longestNumber = 1;

    int number = 1;

    while (current != NULL)
    {
        if (current->info.length() < shortestWord.length())
        {
            shortestWord = current->info;
            shortestNumber = number;
        }

        if (current->info.length() > longestWord.length())
        {
            longestWord = current->info;
            longestNumber = number;
        }

        current = current->link;
        number++;
    }
}

void copyPartBetweenWords(Elem* first, Elem*& newFirst, Elem*& newLast,
    int firstNumber, int secondNumber)
{
    int startNumber;
    int endNumber;

    if (firstNumber < secondNumber)
    {
        startNumber = firstNumber;
        endNumber = secondNumber;
    }
    else
    {
        startNumber = secondNumber;
        endNumber = firstNumber;
    }

    Elem* current = first;
    int number = 1;

    while (current != NULL)
    {
        if (number > startNumber && number < endNumber)
        {
            enqueue(newFirst, newLast, current->info);
        }

        current = current->link;
        number++;
    }
}

void deleteQueue(Elem*& first, Elem*& last)
{
    while (first != NULL)
    {
        dequeue(first, last);
    }
}