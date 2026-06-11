#include <iostream>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <random>
#include <algorithm>
#include <list>
#include <deque>

using Entity = std::vector<std::vector<int>>;
static const int height = 25;
static const int width = 25;
static const int xScale = 5;

//returns the key which you pressed

char keyGiver() {
    if(kbhit()){
        char con = _getch();
        return con;
    }else{
        return '\0';
    }
}

//gives random x coordinate for enemiess

std::vector <int> xCoordinateMaker() {
    std::vector <int> randomPool;
    std::random_device rd;
    std::uniform_int_distribution<int> dist(0,4);
    for(int i = 0; i < 10; i++){
        int x = dist(rd);
        randomPool.push_back(x);
    }
    return randomPool;
}

//parts class, atoms of the game

class Parts{
public:
    char symbol;
    int healthPoints;
    int attack;
    int defense;
    int shield;

    Parts(char symbol, int hp, int attack, int defense, int shield){ //constructor
        this->symbol = symbol;
        this->healthPoints = hp;
        this->attack = attack;
        this->defense = defense;
        this->shield = shield;
    }
};

//this struct handles stats

struct Stats {
    int hp, atk, def, sp;

    //gives the total stats by adding atk, def, hp from individual parts

    void totalStats(const Entity& planeData, const std::vector<Parts>& part) {
        for(int i = 0; i < planeData.size(); i++){
            for(int j = 0; j < planeData[i].size(); j++){
                hp += part[planeData[i][j]].healthPoints;
                atk += part[planeData[i][j]].attack;
                def += part[planeData[i][j]].defense;
                sp += part[planeData[i][j]].shield;
            }
        }
    }
        
    //counts damage dealt on current opponent or user

    int damageDealer(int defen) {
        if(defen < atk) {
            return atk * ((100.0f) / (100 + defen));
        }else{
            return 15;
        }
    }

};

//each bullets

struct Bullet {
    int val;
    int x, y;
    
    void coordinateModifier(int ux, int uy) {   //modifies bullets coordinates
        this->x = ux;
        this->y = uy + 2;
    }

    void bulletMovement() {     //increments the bullet position on y axis
        y += 2;
    }
};

//gun class that manages the bullets flow

class Gun {
public:
    std::deque <Bullet> active;
    std::deque <Bullet> inactive;

    Gun() {}

    void BulletLoading(std::deque <Bullet>& bul) {
        inactive = std::move(bul);
    }

    Bullet inactive_pop(int& xCoordinate, int& yCoordinate) {
        if(!inactive.empty()) {
            //std::cout << "entered in IP" <<std::endl;
            Bullet b = inactive.front();
            inactive.pop_front();
            b.coordinateModifier(xCoordinate, yCoordinate);
            return b;
        }
        return {0, 0, 0};
    }

    Bullet active_pop() {
        if(!active.empty()) {
            Bullet b = active.front();
            active.pop_front();
            return b;
        }
        return {0, 0, 0};
    }

    void inactive_push() {
        Bullet b = active_pop();
        if(b.val != 0) {
            inactive.push_back(b);
        }
    }

    void active_push(int& xCoordinate, int& yCoordinate) {
        Bullet b = inactive_pop(xCoordinate, yCoordinate);
        if(b.val != 0) {
            active.push_back(b);
        }
    }

    void bulletAdder(int& xCoordinate, int& yCoordinate, char& key) {
        if(key == ' ' && !inactive.empty()) {
            active_push(xCoordinate, yCoordinate);
        }else {
            inactive_push();
            active_push(xCoordinate, yCoordinate);
        }
    }
};

//in game entity (absract class)

class Character {
public:
    Entity entity;     //holds the character layout info
    Stats base;         //base stats
    Stats current;      //current stats
    bool isAlive;
    int xCoordinate;
    int yCoordinate;

    Character(Entity entity, Stats base, Stats current, bool isAlive,int xCoordinate, int yCoordinate){
        this->entity = entity;
        this->base = base;
        this->current = current;
        this->isAlive = isAlive;
        this->xCoordinate = xCoordinate;
        this->yCoordinate = yCoordinate;
    }

    Character() {}  //default constructor

    //pure virtual function

    virtual void insertEntity(int (&grid)[height][width]) = 0;

    //hp reduction of the entity using the damage calc by damage formula

    void HPReduction(Character* obj) {
        if(current.sp > 0) {
            current.sp -= obj->current.damageDealer(current.def);
        }

        if(current.sp <= 0){
            current.hp -= obj->current.damageDealer(current.def) + current.sp;
            current.sp = 0;
        }
    }
        
    //checks characters hp and labels it as dead or alive

    void deathCondition(){
        if(current.hp <= 0) isAlive = false;
    }

};

//enemy blueprint

class Enemy : public Character{
public:

    using Character :: Character;   //using constructor of the character class as enemy doesn't have any new attributes

    ~Enemy() {}

    //inserts the enemies in the display grid

    void insertEntity(int (&grid)[height][width]) override {
        int filler = xCoordinate * xScale;   //tells where to start
        for(int i = 0; i < entity[0].size(); i++) {
            grid[yCoordinate][filler + i] = entity[0][i];
        }
    }
    
    //updates y coordinate of the enemy to move it down

    void yCoordinateUpdate(){
        yCoordinate -= 2;
    }

    virtual void smartMovement(Character* obj) {
        std::cout << "Dummy" << std::endl;
    }
};

//boss blueprint

class Boss : public Enemy {
public:
    std::list <int> bullets;
    int cooldown;

    Boss(Entity ent, Stats b, Stats curr, bool isAlive, std::list <int> bul, int cd, int x, int y) : Enemy(ent, b, curr, isAlive, x, y) {
        this->bullets = bul;
        this->cooldown = cd;
    }

    void smartMovement(Character* obj) override{
        if(cooldown > 0) {
            if(obj->xCoordinate < xCoordinate && xCoordinate > 0) xCoordinate--;
            if(obj->xCoordinate > xCoordinate && xCoordinate <= 5) xCoordinate++;
        }else{
            if(obj->xCoordinate <= xCoordinate && xCoordinate > 0) xCoordinate++;
            if(obj->xCoordinate >= xCoordinate && xCoordinate <= 5) xCoordinate++;
        }
    }

    //bullets movement effect

    void bulletMovement(){
        bullets.splice(bullets.end(), bullets, bullets.begin());
    }

    //inserts the bullets in the display grid

    void insertBullet(int (&grid)[height][width], int filler) {
        int i = 1;
        for(int val : bullets) {
            // if(i == y) break;
            grid[yCoordinate - i][filler + 2] = val;
            i++;
        }
    }

    //inserts user plane into the display grid

    void insertEntity(int (&grid)[height][width]) override {
        int filler = xCoordinate * 5;
        for(int i = 0; i < entity.size(); i++) {
            for(int j = 0; j < entity[i].size(); j++) {
                grid[yCoordinate - i][filler + j] = entity[i][j];
            }
        }
        insertBullet(grid, filler);
    }
};

//user blueprint

class Ship : public Character {
public:
    Gun gun;     //stores bullet data in it

    Ship(Entity ent, Stats b, Stats curr, bool isAlive, Gun g, int x, int y) : Character(ent, b, curr, isAlive, x, y) {
        this->gun = g;
    }

    ~Ship() {}

    //re-allocates bullet to gain moving effect within bullet vector

    void bulletMove(){
        if(!gun.active.empty()){
            for(Bullet& b : gun.active) {
                if(b.y <= height - 3)   b.bulletMovement();
            }
        }
    }

    //inserts the bullets in the display grid

    void insertBullet(int (&grid)[height][width]) {
        for(const Bullet& b : gun.active) {
            grid[b.y][(b.x * xScale) + (entity[0].size() / 2)] = b.val;
        }
    }

    //inserts user plane into the display grid

    void insertEntity(int (&grid)[height][width]) override {
        int filler = xCoordinate * xScale;
        for(int i = 0; i < entity[0].size(); i++) {
            grid[yCoordinate][filler + i] = entity[0][i];
        }
        insertBullet(grid);
    }

    //movement of the user

    int userMovement(char& key) { //gets the pressed key
        std::cout << "enterd\n";
            if(key == 'e'){
                return 1;
            }else{
                if(key == 'a' && xCoordinate > 0){
                    xCoordinate -= 1;
                }else if(key == 'd' && xCoordinate < 5){
                    xCoordinate += 1;
                }
                return 0;
            }
            return 0;
    }
};

//rendering class

class FrameMaker {
public:
    int grid[height][width]; //frame grid

    FrameMaker() {};

    //resets the grid for each frame by filling it with spaces

    void gridReset() {
        std::fill(&grid[0][0], &grid[0][0] + 25 * 25, 14);
    }

    //prints the grid with parts

    void printGrid(const std::vector <Parts>& part) {
        for(int i = height - 1; i >= 0; i--) {
            for(int j = width - 1; j >= 0; j--) {
                std::cout << part[grid[i][width - 1 - j]].symbol;
            }
            std::cout << "\n";
        }
    }

    //prints the grid with indices representing the parts

    // void printGrid() {
    //     for(int i = 24; i >= 0; i--) {
    //         for(int j = 24; j >= 0; j--) {
    //             std::cout << grid[i][24 - j];
    //         }
    //         std::cout << std::endl;
    //     }
    // }

    //helps in overriding while inserting enemies, user in the grid

    void overrideHelper(Character* ptr) { 
        ptr->insertEntity(grid);     //overriden
    }

    //helps in filling enemies in the grid

    void entityIterator(std::vector<Ship*>& ships) { //function overloading
        for(int i = 0; i < ships.size(); i++) {
            if(ships[i]->isAlive) {
                overrideHelper(ships[i]);
            }
        }
    }

    //helps in filling user and bullets in the grid

    void entityIterator(std::vector<Enemy*>& ships, bool& a_dead) { //function overloading
        for(int i = 0; i < ships.size(); i++) {
            if(ships[i]->isAlive) {
                overrideHelper(ships[i]);
                a_dead = false;
            }
        }
    }

};

void statsDisplay(bool isCol, int uhp, int usp) {
    if(!isCol) {
        std::cout << std::endl;
    }
    std::cout << "HP: " <<uhp << "\t" << "SP: " << usp << std::endl;
}

std::string reset() {
    return "\033[0m";
}

std::string green() {
    return "\033[92m";
}

std::string red() {
    return "\033[31m";
}

//creates enemies and stores in in dead enemies vector as all enemies created are not alive

std::vector <Enemy*> enemyMaker(Entity& enemyData, const std::vector<int>& randomPool, int vertical, Stats& base){
    std::vector<Enemy*> deadEnemies;
    for(int i = 0; i < randomPool.size(); i++){
        Enemy* e = new Enemy(enemyData, base, base, true, randomPool[i], vertical);
        deadEnemies.push_back(e);
    }
    return deadEnemies;
}

void Delete(std::vector<Enemy*>& aliveEnemies, std::vector<Enemy*>& deadEnemies, std::vector<Ship*>& ships, Boss* boss) {
    for(int i = 0; i < aliveEnemies.size(); i++) {
        delete aliveEnemies[i];
        aliveEnemies[i] = NULL;
        
    }

    for(int i = 0; i < deadEnemies.size(); i++) {
        delete deadEnemies[i];
        deadEnemies[i] = NULL;
        
    }

    for(int i = 0; i < ships.size(); i++) {
        delete ships[i];
        ships[i] = NULL;
        
    }

    delete boss;
    boss = NULL;
}

//detects the collision between enemies and user in multiple ways

bool collisionDetector(std::vector<Enemy*>& aliveEnemies, std::vector<Ship*>& ships) {
    bool collision = false;
    for(Enemy* obj : aliveEnemies) {
        if(obj->isAlive) {
            if(obj->yCoordinate == ships[0]->yCoordinate) {
                obj->isAlive = false;
                ships[0]->HPReduction(obj);
            }else if(!ships[0]->gun.active.empty()) {
                for(const Bullet& b : ships[0]->gun.active) {
                    if(obj->xCoordinate == b.x && obj->yCoordinate == b.y) {
                        for(int i = 0; i < height - b.y - 1; i++){
                            ships[0]->gun.inactive_push();
                        }
                        ships[0]->gun.active_push(ships[0]->xCoordinate, ships[0]->yCoordinate);
                        obj->deathCondition();
                        obj->HPReduction(ships[0]);
                        std::cout << "HP: " << obj->current.hp << "\t" << "SP: " << obj->current.sp << std::endl;
                        collision = true;
                    }
                }
            }
        }
    }
    // if(collision == false) {
    //     ships[0]->gun.bulletAdder(ships[0]->xCoordinate, ships[0]->yCoordinate, key);
    // }
    return collision;
}

//makes the enemies alive, and transfer to alive vector

void enemyBirth(std::vector<Enemy*>& deadEnemies, std::vector<Enemy*>& aliveEnemies, Enemy* obj){
    obj = *(deadEnemies.end() - 1);
    obj->isAlive = true;
    aliveEnemies.push_back(obj);
    deadEnemies.pop_back();
}

//updates y coordinate of each enemies everytime

void enemyUpdator(std::vector<Enemy*>& aliveEnemies){
    for(int i = 0; i < aliveEnemies.size(); i++){
        if(aliveEnemies[i]->isAlive == true){
            aliveEnemies[i]->yCoordinateUpdate();
        }
    }
}

std::vector <Ship*> userMaker(Entity& userData, Stats& base, Gun bullets) {
    Ship* s = new Ship(userData, base, base, true, bullets, 0, 0);
    return {s};
}

Boss* bossMaker(Entity& bossData, Stats& base, std::list<int>& bullets) {
    Boss* b = new Boss(bossData, base, base, true, bullets, 20, 0, 0);
    return b;
}

void collisionAlert(bool isCollided) {
    if(isCollided) {
        std::cout << red();
    }else{
        std::cout << green();
    }
}

//ansi code that clears the screen and moves the cursor to top left

void clearScreen() {
    std::cout << "\033[2J\033[H";
}

void hideCursor() {
    std::cout << "\033[?25l";
}

void showCursor() {
    std::cout << "\033[?25h";
}

Stats statsMaker(std::vector<Parts>& part, Entity& planeData) {
    Stats baseStats = {0, 0, 0, 0};
    baseStats.totalStats(planeData, part);
    return baseStats;
}

std::vector <Parts> createParts() {
    return {
        
   Parts('^', 25, 30, 0, 0), 
    Parts('<', 25, 5, 5, 0),
    Parts('{', 25, 5, 5, 1),  
    Parts('T', 40, 0, 10, 10),
    Parts('}', 25, 5, 5, 1),  
    Parts('>', 25, 5, 5, 0),
    Parts('(', 30, 0, 20, 3), 
    Parts('@', 30, 10, 0, 20),
    Parts(')', 30, 0, 20, 3), 
    Parts('[', 30, 0, 10, 3), 
    Parts('*', 20, 5, 5, 10), 
    Parts(']', 30, 0, 10, 5), 
    Parts('-', 40, 20, 15, 10),
    Parts('!', 0, 0, 0, 0),   
    Parts(' ', 0, 0, 0, 0)    


    };
}

Entity userLayout() {
    return {{1,2,0,4,5}};
}

Entity enemyLayout() {
    return {{14,1,12,5,14}};
}

Entity bossLayout() {
    return {{14, 6, 12, 8, 14}, {1, 6, 7, 8, 5}, {14, 6, 14, 8, 14}};
}

std::deque <Bullet> bulletLayout() {
    return {
        {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1},
        {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1},
        {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1},
        {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1}, {13, 0, 1}, {14, 0, 1}
    };

}

std::list <int> bossBulletLayout() {
    return {13,14,13,14,13,14,13,14,13,14,13,14,13,14,13,14,13,14,13,14,13};
}

//runner loop
int gameRunner(std::vector<Ship*>& ships, std::vector<Parts>& part, std::vector<Enemy*>& aliveEnemies, std::vector<Enemy*>& deadEnemies, FrameMaker& frame){
    int count = 0;
    bool a_dead = true, isCollided = false;
    Enemy e;    //enemy object created to help with birth
    Enemy* obj = &e;
    while(true) {
        std::cout << "x: " << ships[0]->xCoordinate << "\ty: " << ships[0]->yCoordinate << "\n";
        a_dead = true;
        frame.gridReset();
        char key = keyGiver();
        ships[0]->userMovement(key);
        ships[0]->gun.bulletAdder(ships[0]->xCoordinate, ships[0]->yCoordinate, key);
        ships[0]->bulletMove();
        if(count == 10){
            if(!deadEnemies.empty()) enemyBirth(deadEnemies, aliveEnemies, obj);
            enemyUpdator(aliveEnemies);
            count = 0;
        }
        if(aliveEnemies.size() != 0){
            isCollided = collisionDetector(aliveEnemies, ships);
            frame.entityIterator(aliveEnemies, a_dead);
            std::cout << std::endl;
        }
        collisionAlert(isCollided);
        statsDisplay(isCollided, ships[0]->current.hp, ships[0]->current.sp);
        frame.entityIterator(ships);
        frame.printGrid(part);
        if(ships[0]->userMovement(key) == 1 || (a_dead && (!aliveEnemies.empty() && deadEnemies.empty()))) return 0;
        Sleep(50);
        clearScreen();
        count++;
    }
}

int main(){
    auto part= createParts();
    //character layouts
    auto planeData = userLayout();
    auto bossData = bossLayout();
    auto enemyData = enemyLayout();
    //bullets layouts
    auto bulletData = bulletLayout();
    auto bossBullets = bossBulletLayout();
    //stats
    auto userStats = statsMaker(part, planeData);
    auto enemyStats = statsMaker(part, enemyData);
    auto bossStats = statsMaker(part, bossData);
    //random spawn points
    auto randomPool = xCoordinateMaker();
    //characters creation
    Gun userGun;
    auto ships = userMaker(planeData, userStats, userGun);
    auto deadEnemies = enemyMaker(enemyData, randomPool, 24, enemyStats);
    auto boss = bossMaker(bossData, bossStats, bossBullets);
    FrameMaker f;
    std::vector <Enemy*> aliveEnemies;
    int row = 25, column = 25;
    ships[0]->gun.BulletLoading(bulletData);
    std::cout << green();
    hideCursor();
    gameRunner(ships, part, aliveEnemies, deadEnemies, f);
    showCursor();
    std::cout << reset();
    // std::cout << deadEnemies[0]->base.hp << std::endl;
    // std::cout << deadEnemies[0]->base.atk << std::endl;
    // std::cout << deadEnemies[0]->base.def << std::endl;
    // std::cout << ships[0]->base.hp << std::endl;
    // std::cout << ships[0]->base.atk << std::endl;
    // std::cout << ships[0]->base.def << std::endl;
    Delete(aliveEnemies, deadEnemies, ships, boss);
    return 0;
}

//   -( )-
//  <-(@)->
//    (-)