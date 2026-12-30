// Q4. Create, read, update and delete contacts from a menu
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Contact{
    int id;
    string name;
    string phone;
};

class Crud{
    vector<Contact> contacts;
    int nextId = 100;

    // Returns the position of the contact, or -1 if the id does not exist
    int findIndex(int id) const{
        for(size_t i=0; i<contacts.size(); i++){
            if(contacts[i].id == id)
                return (int)i;
        }
        return -1;
    }

public:
    int Create(const string& name, const string& phone){
        contacts.push_back({nextId, name, phone});
        return nextId++;
    }

    void Read() const{
        if(contacts.empty()){
            cout<<"No contacts saved."<<endl;
            return;
        }
        for(const Contact& c : contacts)
            cout<<"Id: "<<c.id<<", Name: "<<c.name<<", Phone: "<<c.phone<<endl;
    }

    bool Update(int id, const string& name, const string& phone){
        int i = findIndex(id);
        if(i == -1)
            return false;
        contacts[i].name = name;
        contacts[i].phone = phone;
        return true;
    }

    bool Delete(int id){
        int i = findIndex(id);
        if(i == -1)
            return false;
        contacts.erase(contacts.begin() + i);
        return true;
    }
};

string readLine(const string& prompt){
    string text;
    cout<<prompt;
    getline(cin, text);
    return text;
}

// Returns -1 if the text is not a valid number
int readNumber(const string& prompt){
    string text = readLine(prompt);
    if(text.empty() || text.size() > 8)
        return -1;
    int number = 0;
    for(char ch : text){
        if(ch < '0' || ch > '9')
            return -1;
        number = number*10 + (ch - '0');
    }
    return number;
}

int main(){
    Crud crud;

    while(cin){
        cout<<"\n1. Create  2. Read  3. Update  4. Delete  5. Exit"<<endl;
        int choice = readNumber("Choose an option: ");
        if(!cin)
            break;

        if(choice == 1){
            string name = readLine("Enter name: ");
            string phone = readLine("Enter phone no.: ");
            cout<<"Saved with id "<<crud.Create(name, phone)<<endl;
        }
        else if(choice == 2){
            crud.Read();
        }
        else if(choice == 3){
            int id = readNumber("Enter id: ");
            string name = readLine("Enter new name: ");
            string phone = readLine("Enter new phone no.: ");
            cout<<(crud.Update(id, name, phone) ? "Updated." : "Id not found.")<<endl;
        }
        else if(choice == 4){
            int id = readNumber("Enter id: ");
            cout<<(crud.Delete(id) ? "Deleted." : "Id not found.")<<endl;
        }
        else if(choice == 5){
            break;
        }
        else{
            cout<<"Please enter a number from 1 to 5."<<endl;
        }
    }
    return 0;
}
