#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

// list item class to be able to determine whats been done and what hasn't been done
class list_item
{
private:
    bool completed = false;
    string item_content;

public:
    list_item(string content);

    void complete_item()
    {
        completed = true;
    }

    void show_item()
    {
        string complete = (completed) ? "done" : "";
        cout << item_content << ": " << complete;
    }

    void edit_item(string content)
    {
        item_content = content;
    }

    string to_string()
    {
        string completeString = (completed) ? "true" : "false";
        string itemString = item_content + ":" + completeString;
        return itemString;
    }
};

list_item::list_item(string content)
{
    item_content = content;
}

// Print the list to the console
void showList(vector<list_item> list)
{
    for (size_t i = 0; i < list.size(); i++)
    {
        cout << i << ": ";
        list.at(i).show_item();
        cout << "\n";
    }
}

// save the list to a file
void saveList(vector<list_item> list)
{
    ofstream to_do_list("to_do_list.txt");

    for (list_item task : list)
    {
        to_do_list << task.to_string() << "\n";
    }

    to_do_list.close();
}

// create a list from a previously saved list
vector<list_item> loadList()
{
    string task;
    vector<list_item> list;
    ifstream to_do_list("to_do_list.txt");

    while (getline(to_do_list, task))
    {
        int splitSpot = task.find(":");
        string task_content;
        string task_status;
        // get the content & status of the task
        for (size_t i = 0; i < task.size(); i++)
        {
            if (i < splitSpot)
            {
                task_content.push_back(task.at(i));
            }
            else
            {
                task_status.push_back(task.at(i));
            }
        }

        list_item item(task_content);


        if (task_status == ":true")
        {
            item.complete_item();
        }

        list.push_back(item);
    }

    to_do_list.close();
    return list;
}
// have the user make the list
vector<list_item> makeList() {
    vector<list_item> list;
    // collect the list
    int listSize;
    cout << "Enter the number of items in the list: ";
    cin >> listSize;
    for (size_t i = 0; i <= listSize; i++)
    {
        string item_content;
        cout << "Enter the task to do \n";
        getline(cin, item_content);
        if (item_content != "")
        {
            list_item listItem = list_item(item_content);
            list.push_back(listItem);
        }
    }
    return list;
}

// check list exists
bool listExists() {
    ifstream file("to_do_list.txt");
    bool fileStatus = file.good();
    file.close();
    return fileStatus;
}

int main()
{
    vector<list_item> toDoList;
    bool workList = true;

    // determine if todo list already exists
    if (listExists()) {
        string load;
        cout << "There is a to do list already saved do you want to load that list (yes or no): ";
        cin >> load;
        if (load=="yes")
        {
            toDoList = loadList();
        }
        else
        {
            toDoList = makeList();
        }
        
    } else
    {
        toDoList = makeList();
    }
    

    // complete items in the list
    while (workList)
    {
        showList(toDoList);

        int itemFinish;
        string keepWorking;
        cout << "What item did you finish (enter the corresponding number):";
        cin >> itemFinish;
        toDoList.at(itemFinish).complete_item();
        cout << "\n"
             << "Do you want to keep working on the to do list (yes or no): ";
        cin >> keepWorking;
        workList = (keepWorking == "yes");
    }

    // determine if the to do list needs to be saved
    string save;
    cout << "\n"
         << "Do you want to save the list? (this will save over any previously saved to do lists) (yes or no): ";
    cin >> save;
    if (save == "yes")
    {
        saveList(toDoList);
    }
}
