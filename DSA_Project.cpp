#include <iostream>
#include <ctype.h>
#include <string>
using namespace std;

struct node
{
    string line;
    struct node *next;
    struct node *prev;

    node()
    {
        next = NULL;
        prev = NULL;
    }
};

struct txt_edt
{
    node *head;
    node *tail; // optional to decrease time complexity
    int count;

    txt_edt()
    {
        head = NULL;
        tail = NULL;
        count = 0;
    }
};

void addline(txt_edt &edtr, string line)
{
    node *n = new node; // create new node
    n->line = line;     // for the line user wrote put the txt in line that n ptr points to

    if (edtr.count == 0) // if list is emp
    {
        edtr.head = n;
        edtr.tail = n;
    }
    else // if list is not emp
    {
        n->prev = edtr.tail; // the ptr n points to the new node , its prev = the tail of the list
        edtr.tail->next = n; // cuz it's dll the next also must be linked
        edtr.tail = n;       // the tail moves?!
    }

    edtr.count++;

    // confirmation
    cout << "\nThe line is added successfully!\n\n";
}

void insertline(txt_edt &edtr, int indx, string line)
{
    // validation
    if (indx < 1 || indx > edtr.count + 1)
    {
        cout << "\nThere is an error please check the index then repeat!\n";
        return;
    }
    // list is emp || index = counter +1
    else if (edtr.count == 0 || indx == edtr.count + 1)
    {
        addline(edtr, line); // calling the addline
        return;
    }
    // list is not emp & index = 1 @beginning
    else if (indx == 1)
    {
        node *n = new node;
        n->prev = NULL;
        n->next = edtr.head;
        edtr.head->prev = n;
        edtr.head = n;

        edtr.count++;
    }
    else // 1 < index < count+1
    {
        // traverse the list to get the target index
        node *curr = edtr.head;
        for (int i = 1; i < indx; i++)
        {
            curr = curr->next; //@curr points to node @ target index
        }

        // assign the data
        node *n = new node;
        n->line = line;

        // linking n
        n->prev = curr->prev; // (n.)prev [link w/] (curr.)prev
        n->next = curr;       // (n.)next [link w/] (curr)->points to a node already

        // linking neighbors
        curr->prev->next = n; // go for w/t ((curr.)prev)next [link w/] n
        curr->prev = n;       // (curr.)prev [w/] n

        edtr.count++;
    }

    // confirmation
    cout << "\nThe line at index " << indx << " is inserted successfully!\n\n";
}

void deleteline(txt_edt &edtr, int indx)
{
    // list is emp
    if (edtr.count == 0)
    {
        cout << "\nThere is no lines to delete!\n";
        return;
    }

    // validation
    else if (indx < 1 || indx > edtr.count)
    {
        cout << "\nThere is an error please check the index then repeat!\n";
        return;
    }

    // if the list is emp
    // in the validation case so !imp
    /* else if (edtr.count == 0)
    {
        cout << "The list is already clear.\nThere is no line to delete.\n";
    }*/

    // if the list is not emp:

    // index = 1 : delete for the 1st node even if it's the only node in the list
    else if (indx == 1)
    {
        if (edtr.count == 1)
        {
            node *curr = edtr.head;
            edtr.head = edtr.tail = NULL;
            delete curr;
            edtr.count--;
        }
        else // count > 1
        {
            node *curr = edtr.head;
            edtr.head = edtr.head->next;
            edtr.head->prev = NULL;
            delete curr;
            edtr.count--;
        }
    }

    // index = count : delete the last node
    else if (indx == edtr.count) // إسناد أم مقارنة!
    {
        node *curr = edtr.tail;
        edtr.tail = edtr.tail->prev;
        edtr.tail->next = NULL;
        delete curr;
        edtr.count--;
    }

    // 1 < index < count : delete middle node
    else
    {
        node *curr = edtr.head;
        for (int i = 1; i < indx; i++)
        {
            curr = curr->next;
        }

        curr->prev->next = curr->next;
        curr->next->prev = curr->prev; //->next!
        delete curr;
        edtr.count--;
    }

    // confirmation
    cout << "\nThe line at index " << indx << " is deleted successfully!\n";
}

string getlinetxt(txt_edt &edtr, int indx)
{
    // validation
    if (indx < 1 || indx > edtr.count)
    {
        cout << "\nError : index out of bounds!\n";
        return "";
    }

    // valid index
    else
    {
        // loop to catch the targeted node (traversal)
        node *curr = edtr.head;
        for (int i = 1; i < indx; i++)
            curr = curr->next;

        cout << indx << "  " << curr->line << endl;
        // return the line
        return curr->line;
    }
}

void display(txt_edt &edtr)
{
    node *curr = edtr.head;
    // for (int i = 1; i < edtr.tail ; i++) // i is int , edtr.tail is ptr

    if (curr == NULL)
    {
        std::cout << "'There is no lines to disply!'" << endl;
        return;
    }

    while (curr != NULL) // curr->next != NULL => 1. no last node 2. crash if list is emp
    {
        std::cout << curr->line << endl;
        curr = curr->next;
    }
}

void update(txt_edt &edtr, int indx, string line)
{
    // validation
    if (indx < 1 || indx > edtr.count)
    {
        std::cout << "\nError: index is out of bound!\n";
        return;
    }

    // treversal O(n)
    node *curr = edtr.head;
    for (int i = 1; i < indx; i++)
    {
        curr = curr->next;
    }

    // update
    curr->line = line;

    // confirmation
    std::cout << "\nThe line at index " << indx << " is updated successfully!\n";
}

void findall(txt_edt &edtr, string word)

// O(n*m) n: no. of lines, m: no. of char of the line
// binary search is not available

{
    // validation
    if (edtr.count == 0)
    {
        std::cout << "The list is empty.\nAdd a line then try again.\n\n";
        return;
    }

    // the i/t to lower case
    for (char &c : word)
    {
        c = tolower(c);
    }

    node *curr = edtr.head;
    // for (int i = 1; i < edtr.count; i++) {}// the hole text to lower case & search
    int indx = 1;
    while (curr != NULL)
    {
        string temp = curr->line;
        for (char &c : temp) // ref & is nesseccery
            c = tolower(c);
        size_t res = temp.find(word);
        if (res != string::npos)
        {
            std::cout << endl
                      << indx << "  " << curr->line << endl;
            return;
        }
        else if (res == string::npos)
        {
            cout << "Not found!";
            return;
        }
        curr = curr->next;
        indx++;
    }
}

void findnreplace(txt_edt &edtr, string i_t, string rep)
{
    // validation
    if (edtr.count == 0)
    {
        std::cout << "\nThe list is empty.\nAdd a line then try again.\n\n";
        return;
    }

    // the i/t to lower case
    for (char &c : i_t)
        c = tolower(c);

    //
    node *curr = edtr.head;
    int indx = 1;
    while (curr != NULL)
    {
        string temp = curr->line;
        for (char &c : temp)
            c = tolower(c);
        size_t res = temp.find(i_t);

        // if (res != string::npos) // if you find
        // update (old_substr).replace( -- , len[old_substr] , new_substr); // ünemle!!
        while (res != string::npos)
        {
            (curr->line).replace(res, i_t.length(), rep);
            res = temp.find(i_t, res + rep.length());
        }
        curr = curr->next;
        indx++;
    }
}

void menu(txt_edt &edtr)
{
    int choice;
    do
    {
        cout << "\n==== mini text editor menu ====\n"
             << "1. Add line\n"
             << "2. Insert line\n"
             << "3. Get line text\n"
             << "4. Delete line\n"
             << "5. Update line\n"
             << "6. Find all\n"
             << "7. Find and replace all\n"
             << "8. Show\n"
             << "0. Exit\n\n"
             << "Note: the index 1-based\n\n\n";

        // cin.ignore(); // don't count the line starts w/ \n as empty line

        if (!(std::cin >> choice))
        {
            cin.clear();            // clear the error state of cin
            cin.ignore(1000, '\n'); // ignore the invalid input
            cout << "\nInvalid input.. Please, enter a number from 0:8.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string i_t;
            cout << "\n== choosen number functionalities ==\n"
                 << "1. adds a new line at the end of the text.\n"
                 << "\nWrite the text: ";

            std::cin.ignore();
            std::getline(std::cin, i_t);
            addline(edtr, i_t);
            break;
        }
        case 2:
        {
            int indx;
            string i_t;
            cout << "\n== choosen number functionalities ==\n"
                 << "2. insert a new line at specific index.\n"
                 << "\nEnter the index: ";
            std::cin >> indx;
            cout << "\nWrite the text: ";
            std::cin.ignore();
            std::getline(std::cin, i_t);
            insertline(edtr, indx, i_t);
            break;
        }
        case 3:
        {
            int indx;
            cout << "\n== choosen number functionalities ==\n"
                 << "3. shows a line text based on a specific index.\n"
                 << "\nEnter the index: ";
            std::cin >> indx;
            cout << getlinetxt(edtr, indx) << endl; // wanna check
            break;
        }
        case 4:
        {
            int indx;
            cout << "\n== choosen number functionalities ==\n"
                 << "4. deletes a line from a specific index.\n"
                 << "\nEnter the index: ";
            std::cin >> indx;
            deleteline(edtr, indx);
            break;
        }
        case 5:
        {
            int indx;
            string i_t;
            cout << "\n== choosen number functionalities ==\n"
                 << "5. modifies the content of an existing line.\n"
                 << "\nEnter the index: ";

            std::cin >> indx;
            cout << "\nWrite the text: ";

            std::cin.ignore();
            std::getline(std::cin, i_t);

            update(edtr, indx, i_t);
            break;
        }
        case 6:
        {
            string i_t;
            cout << "\n== choosen number functionalities ==\n"
                 << "6. search for a specific word in all lines and show those lines.\n"
                 << "\nWrite a single word: ";
            std::cin >> i_t;
            findall(edtr, i_t);
            break;
        }
        case 7:
        {
            string i_t, rep;
            cout << "\n== choosen number functionalities ==\n"
                 << "7. find a specific word and replace it in all lines.\n"
                 << "\nWrite the old text to find: ";
            std::cin.ignore();
            std::getline(std::cin, i_t);
            cout << "\nWrite the new text: ";
            // cin.ignore();
            std::getline(std::cin, rep);
            findnreplace(edtr, i_t, rep);
            break;
        }
        case 8:
        {
            cout << "\n== choosen number functionalities ==\n"
                 << "8. displays all stored lines in order.\n\n"
                 << "\nThe text in order: \n";
            display(edtr);
            break;
        }
        case 0:
        {
            cout << "\n== choosen number functionalities ==\n"
                 << "0. exit the program.\n";
            break;
        }
        default:
            cout << "Error : Invalid choice.\nPlease, Try again.\n\n";
            break;
        }
    } while (choice != 0);
}

// instead of the 1<index<count : use binary search ? so you use the tail too!=>could that happen?!
// binary search !w/ linked list otherwise it would be like a vector  & O(nlogn)

int main(void)
{
    txt_edt edtr;
    string i_t;
    int indx;
    // node *n = edtr.head;

    menu(edtr);

    // test cases:
    // cin.ignore();
    // getline(cin, i_t);
    // addline(edtr, i_t);
    // cout << edtr.count << endl;
    // cin.ignore();
    // getline(cin, i_t);
    // cin >> indx;
    // insertline(edtr, indx, i_t);
    // cout << n->line << endl;
    // cout << edtr.count << endl;
    // node *curr = edtr.head;
    // for (int i = 1; i < edtr.count; i++)
    // {
    //     cout << i << "  " << curr->line;
    //     curr = curr->next;
    // }

    system("pause");
    return 0;
}