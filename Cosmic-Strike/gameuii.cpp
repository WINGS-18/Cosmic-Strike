#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <list>
#include <unordered_map>
#include <stack>
#include <conio.h>
using namespace std;


class Parts {
public:
    char symbol;
    int hp;
    int attack;
    int defense;

    Parts(char symbol, int hp, int attack, int defense) { //constructor
        this->symbol = symbol;
        this->hp = hp;
        this->attack = attack;
        this->defense = defense;
    }
   
};

class SelectShip {
public:
    vector <int> entity;
    unordered_map <char, int> stats;
   
    SelectShip(vector<int> entity, unordered_map<char, int> stats) {
        this->entity = entity;
        this->stats = stats;
    }
   
    void shipDisplay(vector<Parts>& part) {
        for(int val : entity) {
            cout << part[val].symbol;
        }
        cout << "\n\n\n";
    }
   
    void statsUpdate(vector<Parts>& part) {
        for(int val : entity) {
            stats['h'] += part[val].hp;
            stats['a'] += part[val].attack;
            stats['d'] += part[val].defense;
        }
    }
   
    void statsDisplay() {
        for (const auto& pair : stats) {
            cout << pair.first << " : " << pair.second << endl;
        }
    }

};


class Node {
public:
    string name;
    vector <Node*> children;
   
    Node(string name) {
        this->name = name;
    }
   
    ~Node() {};
   
    virtual void display() {
        for(int i = 0; i < children.size(); i++) {
            cout << static_cast<char>('a' + i) << ")" << children[i]->name << endl;
        }
    }
   
    virtual void shipMaker(SelectShip& s, int cursor) {
        cout << "I'm dummy function" << endl;
    }
   
};

class Warehouse : public Node {
public:
    vector <vector<char>> slot;
    vector <vector<int>> slotData;
    vector <int> place;
   
    Warehouse(vector <int> place, vector <vector<int>> slotData, string name) : Node(name) {
        this->place = place;
        this->slotData = slotData;
    }

    void slotMaker(vector <Parts>& part) {
       for(int i = 0; i < slotData.size(); i++) {
           vector<char> inner;
           for(int j = 0; j < slotData[i].size(); j++) {
               inner.push_back(part[slotData[i][j]].symbol);
           }
           slot.push_back(inner);
       }
    }
   
    void display() override {
        for(int i = 0; i < slot.size(); i++) {
            cout << static_cast<char>('a' + i) <<")";
            for(int j = 0; j < slot[i].size(); j++) {
                if(slot[i].size() == 1) {
                    cout << slot[i][j] << endl;
                } else {
                    cout << slot[i][j] << " ";
                }
            }
            cout << endl;
        }
    }
   
    void shipMaker(SelectShip& s, int cursor) override {
        for(int i = 0; i < place.size(); i++) {
            s.entity[place[i]] = slotData[cursor][i];
        }
    }

};

class PreBuilt : public Warehouse {
public:
    using Warehouse :: Warehouse;

    void display() override {
        for(int i = 0; i < slot.size(); i++) {
            cout << static_cast<char>('a' + i) <<")";
            for(int j = 0; j < slot[i].size(); j++) {
                cout<< slot[i][j];
            }
            cout << endl;
        }
    }

    void shipMaker(SelectShip& s, int cursor) override {
        for(int i = 0; i < slotData[cursor].size(); i++) {
            cout<<"entered";
            s.entity[i] = slotData[cursor][i];
        }
    }
};

void addChild(Node* parent, Node* child) {
        parent->children.push_back(child);
}

char controlInteraction() {
    return _getch();
}

void clearScreen() {
    cout << "\033[2J\033[H";
}

void navigStpop(stack <Node*>& st, int cursor) {
    if(cursor == 'e') cursor = 1;
    else cursor = st.size();
    for(int i = 0; i < cursor; i++) {
        st.pop();
    }
}

void stackInteraction(stack <Node*>& navigSt, SelectShip& s, int cursor, vector <Parts>& part) {
    if((navigSt.top()->children).size() == 0 && cursor != 'e' && cursor != 'l') {
        s.shipDisplay(part);
        navigSt.top()->shipMaker(s, (cursor - 'a'));
        clearScreen();
        s.shipDisplay(part);
    }else if(cursor == 'e' || cursor == 'l'){
        navigStpop(navigSt, cursor);
    }else{
        navigSt.push(navigSt.top()->children[cursor - 'a']);
    }
}

int pseudoMain(Node* root, vector<Parts>& part, SelectShip& s, stack<Node*>& navigSt) {
    navigSt.push(root);
    while(true) {
        // cout<< navigSt.size() << endl;
        navigSt.top()->display();
        int cursor = controlInteraction();
        // if(cursor == '\n') cursor = controlInteraction();
        clearScreen();
        if((cursor >= 'a' && cursor <= 'a' + (navigSt.top()->children.size() - 1)) || (cursor == 'e' || cursor == 'l') || (cursor >= 'a' && navigSt.top()->children.size() == 0))
            stackInteraction(navigSt, s, cursor, part);
        // cout<<cursor<<endl;
        if(navigSt.empty()) return 0;
    }
}

int main() {
    vector<Parts> part = {
   
        Parts('^', 30,50,0),
        Parts('<', 50,5,10),
        Parts('{', 40,5,10),
        Parts('T', 40,0,10),
        Parts('}', 40,5,10),
        Parts('>', 50,5,10),
        Parts('(', 30,0,20),
        Parts('@', 30,10,0),
        Parts(')', 30,0,20),
        Parts('[', 30,0,10),
        Parts('*', 20,5,5),
        Parts(']', 30,0,10),
        Parts('-', 20,10,0),
        Parts('!', 0,0,0),
        Parts(' ', 0,0,0)
   
    };
   
    SelectShip s({14,14,14,14,14}, {{'h', 0}, {'a', 0}, {'d', 0}});
   
    stack<Node*> navigStack;
   
    Node* root = new Node("MENU");
    Node* play = new Node("PLAY");
    Node* workShop = new Node("WORSHOP");
    Node* consShip = new Node("CONSTRUCT SHIP");
    Node* preBuilt = new Node("PRE-BUILT SHIPS");
    Warehouse* core = new Warehouse({2}, {{3},{7},{10},{12}},"CORE");
    Warehouse* body = new Warehouse({1,3}, {{2,4},{6,8},{9,11}}, "BODY");
    Warehouse* wing = new Warehouse({0,4}, {{1,5},{12,12}}, "WING");
    PreBuilt* maxhp = new PreBuilt({}, {{1, 2, 3, 4, 5}}, "MAX_HP SHIP");
    PreBuilt* maxatk = new PreBuilt({}, {{12, 2, 0, 4, 12}}, "MAX_ATTACK SHIP");
    PreBuilt* maxdef = new PreBuilt({}, {{1, 6, 3, 8, 5}}, "MAX_DEFENSE SHIP");

   
    core->slotMaker(part);
    body->slotMaker(part);
    wing->slotMaker(part);
   
    addChild(root, play);
    addChild(root, workShop);
    addChild(workShop, consShip);
    addChild(workShop, preBuilt);
    addChild(consShip, core);
    addChild(consShip, body);
    addChild(consShip, wing);
    addChild(preBuilt, maxhp);
    addChild(preBuilt, maxatk);
    addChild(preBuilt, maxdef);
   
    //cout<<consShip->children.size()<<endl;
   
    pseudoMain(root, part, s, navigStack);
    clearScreen();
    s.shipDisplay(part);
   
    // displayMenu(categories, part);
    return 0;
}