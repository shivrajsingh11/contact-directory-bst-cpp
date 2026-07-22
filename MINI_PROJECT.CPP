#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Node
{
    string name;
    string phone;
    Node* left;
    Node* right;
};

Node* createNode(string name, string phone)
{
    Node* newNode = new Node();
    newNode->name = name;
    newNode->phone = phone;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}
Node* insert(Node* root, string name, string phone)
{
    if(root == NULL)
    {
        return createNode(name, phone);
    }
    if(name < root->name)
    {
        root->left = insert(root->left,name,phone);
    }
    else if(name > root->name)
    {
        root->right = insert(root->right,name,phone);
    }
    else
    {
        cout<<"Contact already exists"<<endl;
    }
    return root;
}
Node* search(Node* root,string name)
{
    if(root == NULL || root->name == name)
    {
        return root;
    }
    if(name < root->name)
    {
        return search(root->left,name);
    }
    else
    {
        return search(root->right,name);
    }

}
Node* findMin(Node* root)
{
    while(root->left != NULL)
    {
        root = root->left;
    }
    return root;
}
Node* deleteContact(Node* root,string name)
{
    if(root == NULL)
    {
        return NULL;
    }
    if(name < root->name)
    {
        root->left = deleteContact(root->left,name);
    }
    else if(name > root->name)
    {
        root->right = deleteContact(root->right,name);
    }
    else
    {
        if(root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }
        else if(root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if(root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->name = temp->name;
        root->phone = temp->phone;
        root->right = deleteContact(root->right,temp->name);
    }
    return root;
}
void inorder(Node* root)
{
    if(root != NULL)
    {
        inorder(root->left);
        cout<<"Name : "<<root->name
            <<" | Phone : "<<root->phone<<endl;
            inorder(root->right);
        }
    }
int main()
{
    Node* root = NULL;
    int choice;
    string name;
    string phone;
    cout<<"--- Contact Directory ---"<<endl;
    cout<<"1. Add Contact"<<endl;
    cout<<"2. Search Contact"<<endl;
    cout<<"3. Delete Contact"<<endl;
    cout<<"4. Display Contacts"<<endl;
    cout<<"5. Exit"<<endl;
    while(true)
    {
        cout<<"\nEnter choice: ";
        cin>>choice;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            cout<<"Invalid choice. Enter number only."<<endl;
            continue;
        }
        switch(choice)
        {
            case 1:
            cout<<"Enter name: ";
            cin>>ws;
            getline(cin,name);
            cout<<"Enter phone: ";
            getline(cin,phone);
            root = insert(root,name,phone);
            cout<<"Contact added"<<endl;
            break;
            case 2:
            cout<<"Enter name to search: ";
            cin>>ws;
            getline(cin,name);
            if(search(root,name) != NULL)
            {
                Node* temp = search(root,name);
                cout<<"Contact Found"<<endl;
                cout<<"Phone: "<<temp->phone<<endl;
            }
            else
            {
                cout<<"Contact not found"<<endl;
            }
            break;
            case 3:
            cout<<"Enter name to delete: ";
            cin>>ws;
            getline(cin,name);
            if(search(root,name) != NULL)
            {
                root = deleteContact(root,name);
                cout<<"Contact deleted"<<endl;

            }
            else
            {
                cout<<"Contact not found"<<endl;
            }
            break;
            case 4:
            cout<<"\nContacts in Alphabetical Order:"<<endl;
            inorder(root);
            break;
            case 5:
            cout<<"Exiting...";
            return 0;
            default:
            cout<<"Invalid choice. Choose between 1-5."<<endl;
        }
    }
    return 0;
}