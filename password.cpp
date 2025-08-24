#include <iostream>
#include <string>
#include <map>
#include <fstream>
using namespace std;

class PasswordVault {
private:
    string filename;
    int key;

    //encrypt function
    string encrypt(const string& text)  {
        string result = text;
        for (char& c : result)
        {
            c = c ^ key;
        }
        return result;
    }

    //decrypt function
    string decrypt(const string& text)
    {
        return encrypt(text);
    }

public:
    PasswordVault(string file, int k) : filename(file), key(k) {}

    //save password inside the file now
    void save(const string& account, const string& password)
    {
        ofstream out("password.txt", ios::app);
        if(!out.is_open())
        {
            std::cerr << "Error: File could not open";
            return;
        }
        out << account << " " << encrypt(password) << endl;
        out.close();
    }

    //get the data
    string get(const string& account)
    {
        ifstream in(filename);
        if(!in.is_open())
        {
            std::cerr << "Error: could not open the file";
            return"";
        }
        string acc, encPass;
        while (in >> acc >> encPass)
        {
            if (acc == account)
            {


            in.close();
            return decrypt(encPass);
        }
    }
    in.close();
    return "Account not found";

    }

    //Display all
    void displayAll() {
    ifstream file("password.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open the file";
        return;
    }
    string acc, encPass;
    cout << "--- Stored Account ---";
    while (file >> acc >> encPass)
    {
        std::cout << acc << endl;
    }
    file.close();
    }
};

int main()
{
    PasswordVault vault("pasword.txt", 5);
    int choice;
    string account, password;

    while (true)
    {
        std::cout << "1. Save Password" << std::endl;
        std::cout << "2. Get Password" << std::endl;
        std::cout << "3. Show Account" << std::endl;
        std::cout << "4. Exit" << std::endl;
        cin >> choice;

        if (choice == 1)
        {
            std::cout << "Enter the account: ";
            cin >> account;
            cout << "Enter the password: ";
            cin >> password;
            vault.save(account, password);
        }
         else if (choice == 2)
        {
            std::cout << "Enter the account: ";
            cin >> account;
            cout << "The password to the " << account << " is: " << vault.get(password) << std::endl;
        }
        else if (choice == 3)
        {
            vault.displayAll();
        }
        else if (choice == 4)
        {
            break;
        }
        else
        {
            cout << "Invalid Choice!";
        }

    }
    return 0;
}
