//Sajal Ishtiaq (24i-3041)
// BSE-2B

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <ctime>
#include <cstdlib>

using namespace std;
using namespace sf;

class Item;

class Pet 
{
protected:
    string name;
    int level;
    int health;
    int maxHealth;
    int attackPower;
    int defense;
    float speed;
    int trainingPoints;
    Item** items;
    int itemCount;
    bool isAlive;
    int maxItems;
public:
    Sprite sprite;

    void setSprite(const Texture& texture,float x,float y) 
    {
        sprite.setTexture(texture);
        sprite.setScale(0.8f,0.8f);
        FloatRect bounds=sprite.getLocalBounds();
        sprite.setOrigin(bounds.width/2,bounds.height/2);
        sprite.setPosition(x,y);
    }

    Pet(const string& n,int h=0,int ap=0,int d=0,float s=0.0,int maxIt=10) 
    {
        name=n;
        health=h;
        maxHealth=h;
        attackPower=ap;
        defense=d;
        speed=s;
        level=1;
        trainingPoints=0;
        itemCount=0;
        isAlive=true;
        maxItems=maxIt;
        items=new Item*[maxItems];
        sprite.setScale(0.2f,0.2f);
    }

    virtual ~Pet() 
    {
        for (int i=0;i<itemCount;++i) 
        {
            delete items[i];
        }
        delete[] items;
    }

    virtual void displayPet(RenderWindow& window,Font& font,float x,float y) const 
    {
        Text text;
        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(Color::White);
        text.setPosition(x,y);
        text.setString("Name: "+name+"\nLevel: "+to_string(level)+"\nHP: "+to_string(health)+"/"+to_string(maxHealth)+"\nATK: "+to_string(attackPower)+"\nDEF: "+to_string(defense)+"\nSPD: "+to_string(speed));
        Sprite displaySprite=sprite;
        displaySprite.setScale(0.8f,0.8f);
        displaySprite.setPosition(x+500,y+70);
        window.draw(text);
        window.draw(displaySprite);
    }

    string getName() const 
    { 
        return name; 
    }
    bool getStatus() const 
    {
        return isAlive; 
    }
    int getAttackPower() const 
    { 
        return attackPower; 
    }
    int getHealth() const 
    { 
        return health; 
    }
    int getDefense() const 
    { 
        return defense; 
    }
    int getTrainingPoints() const 
    { 
        return trainingPoints; 
    }
    int getLevel() const 
    { 
        return level; 
    }
    int getMaxHealth() const 
    { 
        return maxHealth; 
    }
    int getItemCount() const 
    { 
        return itemCount; 
    }
    Item* getItemAt(int index) const 
    { 
        return items[index]; 
    }
    float getSpeed() const 
    { 
        return speed; 
    }

    void setLevel(int l) 
    { 
        level=l; 
    }
    void setTrainingPoints(int points) 
    { 
        trainingPoints=points; 
    }
    void setName(string& n) 
    { 
        name=n; 
    }
    void setAliveStatus(bool status) 
    { 
        isAlive=status; 
    }

    void increaseHealth(int amount) 
    {
        health+=amount;
        if (health>maxHealth)
        {
            health=maxHealth;
        }
    }

    void increaseAttack(int amount) 
    { 
        attackPower+=amount; 
    }
    void increaseDefense(int amount) 
    { 
        defense+=amount; 
    }
    void increaseSpeed(float amount) 
    { 
        speed+=amount; 
    }
    void rechargeAbilities(int amount) 
    {
    }

    void increaseTrainingPoints(int points) 
    { 
        trainingPoints+=points; 
    }

    void levelUp()
    {
        level++;
        maxHealth+=10;
        health=maxHealth;
        attackPower+=3;
        defense+=2;
        speed+=0.5f;
        trainingPoints-=5;
    }

    bool addItem(Item* item);
    bool useItem(int index);

    virtual void useAbility()=0;
    virtual string getType() const=0;

    void decreaseHealth(int dmg) 
    {
        health -= dmg;
        if (health<=0)
        {
            health = 0;
            isAlive = false;
        }
    }

    Pet(const Pet&)=delete;
    Pet& operator=(const Pet&)=delete;
};

class Dragon:public Pet 
{
public:
    Dragon(const string& name):Pet(name,150,40,20,1.5f) 
    {
    }
    Dragon():Pet("Dragon",150,40,20,1.5f) 
    {
    }

    void useAbility() override 
    {  
    }
    string getType() const override 
    { 
        return "Dragon"; 
    }
};

class Phoenix:public Pet 
{
private:
    bool reborn;
public:
    Phoenix(const string& n):Pet(n,120,30,30,0.8f)
    {
        reborn = false;
    }
    Phoenix() : Pet("Phoenix", 120, 20, 30, 0.8f)
    {
        reborn = false;
    }

    void useAbility() override 
    {
        if (!reborn) 
        {
            reborn = true;
            setAliveStatus(true);
            health = maxHealth;
        }
    }
    string getType() const override 
    { 
        return "Phoenix"; 
    }
};

class Unicorn:public Pet 
{
public:
    Unicorn(const string& n):Pet(n, 80, 25, 10, 2.5f) 
    {
    }
    Unicorn() : Pet("Unicorn", 80, 25, 10, 2.5f) 
    {
    }

    void useAbility() override 
    {
    }
    string getType() const override 
    { 
        return "Unicorn"; 
    }
};

class Griffin:public Pet 
{
public:
    Griffin(const string& n):Pet(n, 100, 30, 15, 2.0f) 
    {
    }
    Griffin():Pet("Griffin", 100, 30, 15, 2.0f) 
    {
    }

    void useAbility() override 
    { 
    }
    string getType() const override 
    { 
        return "Griffin"; 
    }
};

Pet* createPet(const string& type,const string& name) 
{
    if (type == "Dragon")
    {
        return new Dragon(name);
    }
    if (type == "Phoenix")
    {
        return new Phoenix(name);
    }
    if (type == "Unicorn")
    {
        return new Unicorn(name);
    }
    if (type == "Griffin")
    {
        return new Griffin(name);
    }
    return NULL;
}

class TrainingCamp 
{
public:
    int trainPet(Pet* pet) 
    {
        int points = rand() % 5 + 3;
        pet->increaseTrainingPoints(points);
        return points;
    }

    void allocatePoints(Pet* pet, int choice, int points) 
    {
        int remaining = pet->getTrainingPoints();
        if (points <= 0 || points > remaining)
        {
            return;
        }

        switch (choice) 
        {
        case 1:
        {
            pet->increaseHealth(points * 10);
            break;
        }
        case 2:
        {
            pet->increaseAttack(points * 2);
            break;
        }
        case 3:
        {
            pet->increaseSpeed(points * 0.5f);
            break;
        }
        case 4:
        {
            pet->increaseDefense(points * 1);
            break;
        }
        }
        pet->setTrainingPoints(remaining - points);
    }
};

class Item 
{
protected:
    string name;
    string description;
    int cost;

public:
    Item(const string& n, const string& desc, int c)
    {
        name = n; 
        description = desc; 
        cost = c;
    }
    virtual ~Item() 
    {
    }

    string getName() const 
    { 
        return name; 
    }
    string getDescription() const 
    { 
        return description; 
    }
    int getCost() const 
    { 
        return cost; 
    }
    void setCost(int c) 
    { 
        cost = c; 
    }

    virtual void use(Pet* pet) = 0;
    virtual void display(RenderWindow& window, Font& font, float x, float y) const 
    {
        Text text;
        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(Color::Black);
        text.setPosition(x, y);
        text.setString("Item: " + name + "\nDesc: " + description + "\nCost: " + to_string(cost));
        window.draw(text);
    }
    virtual Item* clone() const = 0;
};

class HealingPotion:public Item 
{
    int healAmount;
public:
    HealingPotion(int amount = 50) : Item("Healing Potion", "Restores health", 100)
    {
        healAmount = amount;
    }
    void use(Pet* pet) override 
    { 
        pet->increaseHealth(healAmount); 
    }
    Item* clone() const override 
    { 
        return new HealingPotion(*this); 
    }
};

class ManaPotion:public Item 
{
private:
    int manaAmount;
public:
    ManaPotion(int amount = 30):Item("Mana Potion", "Refills abilities", 50) 
    {
        manaAmount = amount;
    }
    void use(Pet* pet) override 
    { 
        pet->rechargeAbilities(manaAmount); 
    }
    Item* clone() const override 
    { 
        return new ManaPotion(*this); 
    }
};

class BuffItem:public Item 
{
private:
    int attackBoost;
    float speedBoost;
public:
    BuffItem(int atk = 5, float spd = 1.0f) : Item("Buff Item", "Boosts attack and speed", 129) 
    {
        attackBoost = atk;
        speedBoost = spd;
    }
    void use(Pet* pet) override 
    {
        pet->increaseAttack(attackBoost);
        pet->increaseSpeed(speedBoost);
    }
    Item* clone() const override 
    { 
        return new BuffItem(*this); 
    }
};

class Shield:public Item 
{
private:
    int defenseBoost;
public:
    Shield(int boost = 10) : Item("Shield", "Increases defense", 149)
    {
        defenseBoost = boost;
    }
    void use(Pet* pet) override 
    { 
        pet->increaseDefense(defenseBoost); 
    }
    Item* clone() const override 
    { 
        return new Shield(*this); 
    }
};

bool Pet::addItem(Item* item) 
{
    if (itemCount < maxItems) 
    {
        items[itemCount++] = item;
        return true;
    }
    return false;
}

bool Pet::useItem(int index) 
{
    if (index >= 0 && index < itemCount && items[index]) 
    {
        items[index]->use(this);
        delete items[index];
        for (int i = index; i < itemCount - 1; ++i) 
        {
            items[i] = items[i + 1];
        }
        itemCount--;
        return true;
    }
    return false;
}

class Player 
{
private:
    char* name;
    Pet* pet;
    int coins;
    Item** ownedItems;
    int itemCapacity;
    int itemCount;
    Pet** pets;
    int petCount;
    int petCapacity;
    char** battleHistory;
    int battleHistoryCount;
    int battleHistoryCapacity;

public:
    Player()
    {
        pet = NULL;
        name = NULL;
        coins = 1000;
        itemCapacity = 10;
        itemCount = 0;
        petCount = 0;
        petCapacity = 4,
        battleHistoryCount = 0;
        battleHistoryCapacity = 10;
        ownedItems = new Item * [itemCapacity];
        for (int i = 0; i < itemCapacity; ++i)
        {
            ownedItems[i] = NULL;
        }
        pets = new Pet * [petCapacity];
        for (int i = 0; i < petCapacity; ++i)
        {
            pets[i] = NULL;
        }
        battleHistory = new char* [battleHistoryCapacity];
        for (int i = 0; i < battleHistoryCapacity; ++i)
        {
            battleHistory[i] = NULL;
        }
    }

    ~Player() 
    {
        delete[] name;
        for (int i = 0; i < itemCount; ++i)
        {
            delete ownedItems[i];
        }
        delete[] ownedItems;
        for (int i = 0; i < petCount; ++i)
        {
            delete pets[i];
        }
        delete[] pets;
        for (int i = 0; i < battleHistoryCount; ++i)
        {
            delete[] battleHistory[i];
        }
        delete[] battleHistory;
    }

    Player(const Player& other) 
    {
        coins = other.coins;
        itemCapacity = other.itemCapacity;
        itemCount = other.itemCount;
        petCount = other.petCount;
        petCapacity = other.petCapacity;
        pet = other.pet;
        battleHistoryCount = other.battleHistoryCount;
        battleHistoryCapacity = other.battleHistoryCapacity;
        size_t length = strlen(other.name) + 1;
        name = new char[length];
        strcpy_s(name, length, other.name);

        ownedItems = new Item * [itemCapacity];
        for (int i = 0; i < itemCount; ++i)
        {
            ownedItems[i] = other.ownedItems[i];
        }
        pets = new Pet * [petCapacity];
        for (int i = 0; i < petCount; ++i)
        {
            pets[i] = other.pets[i];
        }
        battleHistory = new char* [battleHistoryCapacity];
        for (int i = 0; i < battleHistoryCount; ++i) 
        {
            size_t length = strlen(other.battleHistory[i]) + 1;
            battleHistory[i] = new char[length];
            strcpy_s(battleHistory[i], length, other.battleHistory[i]);
        }
    }

    Player& operator=(const Player& other) 
    {
        if (this != &other) 
        {
            delete[] name;
            for (int i = 0; i < itemCount; ++i)
            {
                delete ownedItems[i];
            }
            delete[] ownedItems;
            for (int i = 0; i < petCount; ++i)
            {
                delete pets[i];
            }
            delete[] pets;
            for (int i = 0; i < battleHistoryCount; ++i)
            {
                delete[] battleHistory[i];
            }
            delete[] battleHistory;

            size_t length = strlen(other.name) + 1;
            name = new char[length];
            strcpy_s(name, length, other.name);

            coins = other.coins;
            itemCapacity = other.itemCapacity;
            itemCount = other.itemCount;
            petCount = other.petCount;
            petCapacity = other.petCapacity;
            battleHistoryCount = other.battleHistoryCount;
            battleHistoryCapacity = other.battleHistoryCapacity;
            pet = other.pet;

            ownedItems = new Item * [itemCapacity];
            for (int i = 0; i < itemCount; ++i)
            {
                ownedItems[i] = other.ownedItems[i];
            }
            pets = new Pet * [petCapacity];
            for (int i = 0; i < petCount; ++i)
            {
                pets[i] = other.pets[i];
            }
            battleHistory = new char* [battleHistoryCapacity];
            for (int i = 0; i < battleHistoryCount; ++i) 
            {
                size_t length = strlen(other.battleHistory[i]) + 1;
                battleHistory[i] = new char[length];
                strcpy_s(battleHistory[i], length, other.battleHistory[i]);
            }
        }
        return *this;
    }

    const char* getName() const 
    { 
        return name; 
    }
    Pet* getPet() const 
    { 
        return pet; 
    }
    void setName(const char* playerName) 
    {
        if (name) delete[] name;
        size_t length = strlen(playerName) + 1;
        name = new char[length];
        strcpy_s(name, length, playerName);
    }
    void setPet(Pet* p) 
    { 
        pet = p; 
    }
    int getCoins() const 
    { 
        return coins; 
    }
    void addCoins(int amount) 
    { 
        coins += amount; 
    }
    void deductCoins(int amount) 
    { 
        coins -= amount; 
        if (coins < 0)
        {
            coins = 0;
        }
    }
    int getItemCount() const 
    { 
        return itemCount; 
    }
    Item* getItemAt(int index) const 
    { 
        return (index >= 0 && index < itemCount) ? ownedItems[index] : NULL; 
    }
    int getPetCount() const 
    { 
        return petCount; 
    }
    Pet* getPetAt(int index) const 
    { 
        return (index >= 0 && index < petCount) ? pets[index] : NULL; 
    }
   
    void addItem(Item* item) 
    {
        if (itemCount >= itemCapacity) 
        {
            itemCapacity *= 2;
            Item** newItems = new Item * [itemCapacity];
            for (int i = 0; i < itemCount; ++i) newItems[i] = ownedItems[i];
            delete[] ownedItems;
            ownedItems = newItems;
        }
        ownedItems[itemCount++] = item;
    }

    void removeItem(int index) 
    {
        if (index >= 0 && index < itemCount && ownedItems[index]) 
        {
            delete ownedItems[index];
            for (int i = index; i < itemCount - 1; ++i) 
            {
                ownedItems[i] = ownedItems[i + 1];
            }
            ownedItems[itemCount - 1] = NULL;
            itemCount--;
        }
    }

    void useItem(int index, Pet* targetPet) 
    {
        if (index >= 0 && index < itemCount && ownedItems[index]) 
        {
            ownedItems[index]->use(targetPet);
            delete ownedItems[index];
            for (int i = index; i < itemCount - 1; ++i) ownedItems[i] = ownedItems[i + 1];
            itemCount--;
        }
    }

    
    void addPet(Pet* newPet) 
    {
        if (petCount >= petCapacity) 
        {
            petCapacity *= 2;
            Pet** newPets = new Pet * [petCapacity];
            for (int i = 0; i < petCount; ++i) newPets[i] = pets[i];
            delete[] pets;
            pets = newPets;
        }
        pets[petCount++] = newPet;
    }

    void addBattleHistory(const string& log) 
    {
        if (battleHistoryCount >= battleHistoryCapacity) 
        {
            battleHistoryCapacity *= 2;
            char** newHistory = new char* [battleHistoryCapacity];
            for (int i = 0; i < battleHistoryCount; ++i) newHistory[i] = battleHistory[i];
            delete[] battleHistory;
            battleHistory = newHistory;
        }
        size_t length = log.length() + 1;
        battleHistory[battleHistoryCount] = new char[length];
        strcpy_s(battleHistory[battleHistoryCount], length, log.c_str());
        battleHistoryCount++;
    }

    int getBattleHistoryCount() const 
    { 
        return battleHistoryCount; 
    }
    string getBattleHistory(int index) const 
    {
        if (index >= 0 && index < battleHistoryCount)
        {
            return string(battleHistory[index]);
        }
        return "";
    }

    Pet** getPetTeam(int size) 
    {
        Pet** team = new Pet * [size];
        for (int i = 0; i < size && i < petCount; ++i)
        {
            team[i] = pets[i];
        }
        return team;
    }

    Pet** getOpponentTeam(int size) 
    {
        Pet** team = new Pet * [size];
        for (int i = 0; i < size; ++i) 
        {
            int randType = rand() % 4;
            switch (randType) 
            {
            case 0:
            {
                team[i] = new Dragon();
                break;
            }
            case 1:
            {
                team[i] = new Phoenix();
                break;
            }
            case 2:
            {
                team[i] = new Unicorn();
                break;
            }
            case 3:
            {
                team[i] = new Griffin();
                break;
            }
            }
        }
        return team;
    }
    void display(RenderWindow& window, Font& font) const 
    {
        Text header;
        header.setFont(font);
        header.setCharacterSize(28);
        header.setFillColor(Color::Black);
        header.setPosition(50, 30);
        header.setString("Player Profile: " + string(name) + " | Coins: " + to_string(coins));
        window.draw(header);

        float startY = 80.f;
        for (int i = 0; i < petCount; ++i) 
        {
            RectangleShape card(Vector2f(700, 180));
            card.setFillColor(Color(40, 40, 40, 200));
            card.setPosition(50, startY);
            window.draw(card);
            pets[i]->displayPet(window, font, 70, startY + 20);
            startY += 200.f;
        }
    }
    void display(RenderWindow& window, Font& font, float scrollOffset) const 
    {
        Text header;
        header.setFont(font);
        header.setCharacterSize(28);
        header.setFillColor(Color::Black);
        header.setPosition(50, 30 - scrollOffset);
        header.setString("Player Profile: " + string(name) + " | Coins: " + to_string(coins));
        window.draw(header);

        float startY = 80.f - scrollOffset;
        for (int i = 0; i < petCount; ++i) 
        {
            RectangleShape card(Vector2f(700, 180));
            card.setFillColor(Color(40, 40, 40, 200));
            card.setPosition(50, startY);
            window.draw(card);
            pets[i]->displayPet(window, font, 70, startY + 20);
            startY += 200.f;
        }
    }
};

class Guild 
{
private:
    char* name;
    Player** players;
    int playerCount;
    int capacity;

public:
    Guild(const char* guildName, int maxCapacity) 
    {
        size_t length = strlen(guildName) + 1;
        name = new char[length];
        strcpy_s(name, length, guildName);
        capacity = maxCapacity;
        players = new Player * [capacity];
        playerCount = 0;
    }

    ~Guild() 
    {
        delete[] name;
        for (int i = 0; i < playerCount; ++i)
        {
            delete players[i];
        }
        delete[] players;
    }

    void addPlayer(Player* player) 
    {
        if (playerCount < capacity)
        {
            players[playerCount++] = player;
        }
    }

    void display(RenderWindow& window, Font& font) const 
    {
        Text text;
        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(Color::Black);
        text.setPosition(50, 50);
        text.setString("Guild: " + string(name) + "\nPlayers: " + to_string(playerCount));
        window.draw(text);
        for (int i = 0; i < playerCount; ++i)
        {
            players[i]->display(window, font);
        }
    }

    int getPlayerCount() const 
    { 
        return playerCount; 
    }
    Player* getPlayerAt(int index) const 
    { 
        return (index >= 0 && index < playerCount) ? players[index] : NULL; 
    }
};

class Shop 
{
private:
    static const int max = 4;
    Item** items;

public:
    Shop() 
    {
        items = new Item * [max];
        items[0] = new HealingPotion(100);
        items[1] = new ManaPotion(50);
        items[2] = new BuffItem(129);
        items[3] = new Shield(149);
    }

    ~Shop() 
    {
        for (int i = 0; i < max; ++i)
        {
            delete items[i];
        }
        delete[] items;
    }

    void display(RenderWindow& window, Font& font) 
    {
        Text text;
        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(Color::Black);
        text.setPosition(50, 50);
        text.setString("Shop Items:");
        window.draw(text);
        for (int i = 0; i < max; ++i) 
        {
            RectangleShape itemCard(Vector2f(700, 60));
            itemCard.setFillColor(Color(40, 40, 40, 200));
            itemCard.setPosition(50, 100 + i * 70);
            window.draw(itemCard);
            items[i]->display(window, font, 70, 110 + i * 70);
        }
    }

    void purchaseItem(Player* player, int choice) 
    {
        if (choice < 1 || choice > max)
        {
            return;
        }
        Item* selected = items[choice - 1];
        if (player->getCoins() >= selected->getCost()) 
        {
            player->deductCoins(selected->getCost());
            player->addItem(selected->clone());
        }
    }
};

class SaveProgress 
{
public:
    void saveData(Player* player) 
    {
        ofstream outFile("game.txt", ios::app);
        if (!outFile)
        {
            return;
        }

        outFile << "USERNAME:" << player->getName() << endl;
        outFile << "COINS:" << player->getCoins() << endl;
        outFile << "PETS:" << endl;
        for (int i = 0; i < player->getPetCount(); ++i) 
        {
            Pet* pet = player->getPetAt(i);
            outFile << pet->getName() << ":" << pet->getType() << ":Level=" << pet->getLevel() << ",HP=" << pet->getHealth()<< ",MaxHP=" << pet->getMaxHealth() << ",AP=" << pet->getAttackPower() << ",DEF=" << pet->getDefense()<< ",SPD=" << pet->getSpeed() << ",TP=" << pet->getTrainingPoints() << ",Alive=" << (pet->getStatus() ? "true" : "false") << endl;
        }
        outFile << "PLAYER_ITEMS:" << endl;
        for (int i = 0; i < player->getItemCount(); ++i) 
        {
            Item* item = player->getItemAt(i);
            outFile << item->getName() << ":" << item->getDescription() << ":" << item->getCost() << endl;
        }
        outFile << "BATTLE_HISTORY:" << endl;
        for (int i = 0; i < player->getBattleHistoryCount(); ++i) 
        {
            outFile << player->getBattleHistory(i) << endl;
        }

        outFile << "---" << endl;
        outFile.close();
    }

    Player* loadData(const string& username) 
    {
        ifstream inFile("savefile.txt");
        if (!inFile) return NULL;

        string line;
        Player* player = NULL;
        while (getline(inFile, line)) 
        {
            if (line.compare(0, 9, "USERNAME:") == 0 && line.substr(9) == username) 
            {
                player = new Player();
                player->setName(username.c_str());
                continue;
            }
            if (!player) continue;
            if (line.find("COINS:") == 0) 
            {
                player->addCoins(atoi(line.substr(6).c_str()) - 500);
            }
            else if (line == "PETS:") 
            {
                while (getline(inFile, line) && line != "PLAYER_ITEMS:" && line != "BATTLE_HISTORY:" && line != "---") {
                    size_t nameEnd = line.find(":");
                    size_t typeEnd = line.find(":", nameEnd + 1);
                    string name = line.substr(0, nameEnd);
                    string type = line.substr(nameEnd + 1, typeEnd - nameEnd - 1);
                    string stats = line.substr(typeEnd + 1);

                    Pet* pet = createPet(type, name);
                    size_t pos = 0;
                    while ((pos = stats.find(",")) != string::npos) 
                    {
                        string token = stats.substr(0, pos);
                        stats.erase(0, pos + 1);
                        size_t eq = token.find("=");
                        string key = token.substr(0, eq);
                        string val = token.substr(eq + 1);
                        if (key == "Level")
                        {
                            pet->setLevel(atoi(val.c_str()));
                        }
                        else if (key == "HP")
                        {
                            pet->increaseHealth(atoi(val.c_str()) - pet->getHealth());
                        }
                        else if (key == "AP")
                        {
                            pet->increaseAttack(atoi(val.c_str()) - pet->getAttackPower());
                        }
                        else if (key == "DEF")
                        {
                            pet->increaseDefense(atoi(val.c_str()) - pet->getDefense());
                        }
                        else if (key == "SPD")
                        {
                            pet->increaseSpeed(atof(val.c_str()) - pet->getSpeed());
                        }
                        else if (key == "TP")
                        {
                            pet->setTrainingPoints(atoi(val.c_str()));
                        }
                        else if (key == "Alive")
                        {
                            pet->setAliveStatus(val == "true");
                        }
                    }
                    player->addPet(pet);
                }
            }
            else if (line == "PLAYER_ITEMS:") 
            {
                while (getline(inFile, line) && !line.empty() && line.find(":") != string::npos) 
                {
                    size_t p1 = line.find(":");
                    size_t p2 = line.find(":", p1 + 1);
                    string itemName = line.substr(0, p1);
                    string desc = line.substr(p1 + 1, p2 - p1 - 1);
                    int cost = atoi(line.substr(p2 + 1).c_str());

                    Item* item = NULL;
                    if (itemName == "Healing Potion")
                    {
                        item = new HealingPotion();
                    }
                    else if (itemName == "Mana Potion")
                    {
                        item = new ManaPotion();
                    }
                    else if (itemName == "Buff Item")
                    {
                        item = new BuffItem();
                    }
                    else if (itemName == "Shield")
                    {
                        item = new Shield();
                    }
                    if (item) 
                    {
                        item->setCost(cost);
                        player->addItem(item);
                    }
                }
            }
            else if (line == "BATTLE_HISTORY:") 
            {
                while (getline(inFile, line) && line != "---") 
                {
                    if (!line.empty()) player->addBattleHistory(line);
                }
            }
            else if (line == "---") 
            {
                break;  
            }

        }
        inFile.close();
        return player;
    }

    bool doesPlayerExist(const string& username) 
    {
        ifstream inFile("savefile.txt");
        if (!inFile)
        {
            return false;
        }
        string line;
        while (getline(inFile, line)) 
        {
            if (line == "USERNAME:" + username) return true;
        }
        return false;
    }
};

struct Projectile 
{
    Pet* shooter;
    Vector2f position;
    float velocityX;
    CircleShape sprite;
};

class BattleScene 
{
private:
    struct BattlePet 
    {
        Pet* pet;
        Vector2f position;
        int lane;
        bool isUserControlled;
        bool isUserTeam;
        float shootCooldown;
        float abilityCooldown;
        float targetY;
    };
    BattlePet userTeam[3];

    Text timerText;
    BattlePet opponentTeam[3];
    int userTeamCount;
    int opponentTeamCount;
    Projectile projectiles[100];
    int projectileCount;
    bool battleOver;
    bool userWon;
    Clock battleClock;

    struct AbilityButton 
    {
        RectangleShape shape;
        Text text;
        void set(Font& font, const string& label, float x, float y) 
        {
            shape.setSize(Vector2f(50, 30));
            shape.setPosition(x, y);
            shape.setFillColor(Color::White);
            text.setFont(font);
            text.setString(label);
            text.setCharacterSize(16);
            text.setFillColor(Color::Black);
            text.setPosition(x + 5, y + 5);
        }
    };
    AbilityButton abilityButtons[3];

public:
    BattleScene() 
    {
        userTeamCount = 0;
        opponentTeamCount = 0;
        projectileCount = 0;
        battleOver = false;
        userWon = false;

    }

    void initialize(int mode, Pet** userPets, int userPetCount, Pet** opponentPets, int opponentPetCount, int controlledIndex, Texture& dragonTexture, Texture& phoenixTexture, Texture& unicornTexture, Texture& griffinTexture, Font& font) {
        userTeamCount = userPetCount;
        opponentTeamCount = opponentPetCount;
        float laneY[3] = { 200.f, 300.f, 400.f };
        for (int i = 0; i < userTeamCount; ++i) 
        {
            userTeam[i].pet = userPets[i];
            userTeam[i].position = Vector2f(100.f, laneY[i]);
            userTeam[i].lane = i;
            userTeam[i].isUserControlled = (i == controlledIndex);
            userTeam[i].isUserTeam = true;
            userTeam[i].shootCooldown = 0.f;
            userTeam[i].abilityCooldown = 0.f;
            userTeam[i].targetY = laneY[i];
            string type = userTeam[i].pet->getType();

            if (type == "Dragon")
            {
                userTeam[i].pet->setSprite(dragonTexture, 100.f, laneY[i]);
            }
            else if (type == "Phoenix")
            {
                userTeam[i].pet->setSprite(phoenixTexture, 100.f, laneY[i]);
            }
            else if (type == "Unicorn")
            {
                userTeam[i].pet->setSprite(unicornTexture, 100.f, laneY[i]);
            }
            else if (type == "Griffin")
            {
                userTeam[i].pet->setSprite(griffinTexture, 100.f, laneY[i]);
            }
            abilityButtons[i].set(font, "A" + to_string(i + 1), 50 + i * 60, 500);
        }
        timerText.setFont(font);
        timerText.setCharacterSize(24);
        timerText.setFillColor(Color::White);
        timerText.setPosition(650, 20); 
        for (int i = 0; i < opponentTeamCount; ++i) 
        {
            opponentTeam[i].pet = opponentPets[i];
            opponentTeam[i].position = Vector2f(700.f, laneY[i]);
            opponentTeam[i].lane = i;
            opponentTeam[i].isUserControlled = false;
            opponentTeam[i].isUserTeam = false;
            opponentTeam[i].shootCooldown = 0.f;
            opponentTeam[i].abilityCooldown = 0.f;
            opponentTeam[i].targetY = laneY[i];

            string type = opponentTeam[i].pet->getType();

            if (type == "Dragon")
            {
                opponentTeam[i].pet->setSprite(dragonTexture, 700.f, laneY[i]);
            }
            else if (type == "Phoenix")
            {
                opponentTeam[i].pet->setSprite(phoenixTexture, 700.f, laneY[i]);
            }
            else if (type == "Unicorn")
            {
                opponentTeam[i].pet->setSprite(unicornTexture, 700.f, laneY[i]);
            }
            else if (type == "Griffin")
            {
                opponentTeam[i].pet->setSprite(griffinTexture, 700.f, laneY[i]);
            }
        }
        projectileCount = 0;
        battleOver = false;
        userWon = false;
        battleClock.restart();
    }

    void update(float deltaTime) 
    {
        for (int i = 0; i < userTeamCount; ++i) 
        {
            if (!userTeam[i].isUserControlled) 
            {
                updateAIPet(userTeam[i], deltaTime);
            }
            else 
            {
                BattlePet& bp = userTeam[i];
                float speed = 200.f; 
                if (Keyboard::isKeyPressed(Keyboard::Up)) 
                {
                    bp.targetY -= speed * deltaTime;
                }
                if (Keyboard::isKeyPressed(Keyboard::Down)) 
                {
                    bp.targetY += speed * deltaTime;
                }
                float laneY = 200.f + bp.lane * 100.f;
                bp.targetY = clamp(bp.targetY, laneY - 50.f, laneY + 50.f);

                float dy = bp.targetY - bp.position.y;
                bp.position.y += dy * 0.02f;

                if (abs(dy) < 1.f)
                {
                    bp.position.y = bp.targetY;
                }
                bp.pet->sprite.setPosition(bp.position);
                bp.shootCooldown -= deltaTime;

                if (bp.shootCooldown < 0.f)
                {
                    bp.shootCooldown = 0.f;
                }
                bp.abilityCooldown -= deltaTime;
                if (bp.abilityCooldown < 0.f)
                {
                    bp.abilityCooldown = 0.f;
                }
            }
        }
        for (int i = 0; i < opponentTeamCount; ++i) 
        {
            updateAIPet(opponentTeam[i], deltaTime);
        }

        for (int i = 0; i < projectileCount; ++i) 
        {
            projectiles[i].position.x += projectiles[i].velocityX * deltaTime;
            projectiles[i].sprite.setPosition(projectiles[i].position);
            BattlePet* team = (projectiles[i].velocityX > 0) ? opponentTeam : userTeam;
            int teamCount = (projectiles[i].velocityX > 0) ? opponentTeamCount : userTeamCount;

            for (int j = 0; j < teamCount; ++j) 
            {
                if (team[j].pet->getStatus() && projectiles[i].sprite.getGlobalBounds().intersects(team[j].pet->sprite.getGlobalBounds())) 
                {
                    int damage = max(1, projectiles[i].shooter->getAttackPower() - team[j].pet->getDefense());
                    team[j].pet->decreaseHealth(damage);
                    for (int k = i; k < projectileCount - 1; ++k) 
                    {
                        projectiles[k] = projectiles[k + 1];
                    }
                    projectileCount--;
                    i--;
                    break;
                }
            }
        }

        bool userTeamAlive = false;
        for (int i = 0; i < userTeamCount; ++i) 
        {
            if (userTeam[i].pet->getStatus()) 
            {
                userTeamAlive = true;
                break;
            }
        }
        bool opponentTeamAlive = false;
        for (int i = 0; i < opponentTeamCount; ++i) 
        {
            if (opponentTeam[i].pet->getStatus()) 
            {
                opponentTeamAlive = true;
                break;
            }
        }
        if (!userTeamAlive) 
        {
            battleOver = true;
            userWon = false;
        }
        else if (!opponentTeamAlive) 
        {
            battleOver = true;
            userWon = true;
        }
        else if (battleClock.getElapsedTime().asSeconds() >= 60.f) 
        {
            battleOver = true;
            int userHealth = 0;
            for (int i = 0; i < userTeamCount; ++i)
            {
                userHealth += userTeam[i].pet->getHealth();
            }
            int opponentHealth = 0;
            for (int i = 0; i < opponentTeamCount; ++i)
            {
                opponentHealth += opponentTeam[i].pet->getHealth();
            }
            userWon = (userHealth > opponentHealth);
        }
    }
    void draw(RenderWindow& window) 
    {
        for (int i = 0; i < userTeamCount; ++i) 
        {
            if (userTeam[i].pet->getStatus()) 
            {
                window.draw(userTeam[i].pet->sprite);
                drawHealthBar(window, userTeam[i]);
                window.draw(abilityButtons[i].shape);
                window.draw(abilityButtons[i].text);
            }
        }
        for (int i = 0; i < opponentTeamCount; ++i) 
        {
            if (opponentTeam[i].pet->getStatus()) 
            {
                window.draw(opponentTeam[i].pet->sprite);
                drawHealthBar(window, opponentTeam[i]);
            }
        }
        for (int i = 0; i < projectileCount; ++i) 
        {
            window.draw(projectiles[i].sprite);
        }
        float elapsed = battleClock.getElapsedTime().asSeconds();
        int remaining = static_cast<int>(60 - elapsed);
        if (remaining < 0)
        {
            remaining = 0;
        }
        timerText.setString("Time: " + to_string(remaining) + "s");
        window.draw(timerText);

    }

    void handleInput(Event& event, Vector2i mousePos) 
    {
        if (event.type == Event::KeyPressed) 
        {
            for (int i = 0; i < userTeamCount; ++i) 
            {
                if (userTeam[i].isUserControlled) 
                {
                    BattlePet& bp = userTeam[i];
                    if (event.key.code == Keyboard::Space) 
                    {
                        if (bp.shootCooldown <= 0.f) 
                        {
                            shootProjectile(bp);
                            bp.shootCooldown = 0.5f; 
                        }
                    }
                }
            }
        }
        if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) 
        {
            for (int i = 0; i < userTeamCount; ++i) 
            {
                if (abilityButtons[i].shape.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                {
                    if (userTeam[i].abilityCooldown <= 0.f) 
                    {
                        userTeam[i].pet->useAbility();
                        userTeam[i].abilityCooldown = 10.f;
                    }
                }
            }
        }
    }

    bool isBattleOver() const 
    { 
        return battleOver;
    }
    bool getUserWon() const 
    { 
        return userWon; 
    }

private:
    void updateAIPet(BattlePet& bp, float deltaTime) 
    {
        float dy = bp.targetY - bp.position.y;
        bp.position.y += dy * 0.02f;

        if (abs(dy) < 1.f)
        {
            bp.position.y = bp.targetY;
        }
        if (abs(bp.position.y - bp.targetY) < 5.f) 
        {
            float laneY = 200.f + bp.lane * 100.f;
            bp.targetY = laneY + (rand() % 100 - 50);
        }
        bp.pet->sprite.setPosition(bp.position);

        bp.shootCooldown -= deltaTime;
        if (bp.shootCooldown <= 0.f) 
        {
            shootProjectile(bp);
            bp.shootCooldown = 1.5f + (rand() % 1000) / 1000.f;
        }

        bp.abilityCooldown -= deltaTime;
        if (bp.abilityCooldown <= 0.f && bp.pet->getHealth() < bp.pet->getMaxHealth() / 2) 
        {
            bp.pet->useAbility();
            bp.abilityCooldown = 10.f + (rand() % 5000) / 1000.f;
        }
    }

    void shootProjectile(BattlePet& bp) 
    {
        if (projectileCount < 100)
        {
            Projectile& p = projectiles[projectileCount];
            p.shooter = bp.pet;
            p.position = bp.position;
            p.velocityX = bp.isUserTeam ? 200.f : -200.f;
            p.sprite.setRadius(5.f);
            p.sprite.setFillColor(Color::Red);
            p.sprite.setPosition(p.position);
            projectileCount++;
        }
    }

    void drawHealthBar(RenderWindow& window, const BattlePet& bp)
    {
        if (!bp.pet->getStatus()) return;
        Vector2f pos = bp.pet->sprite.getPosition();

        float healthPercent = static_cast<float>(bp.pet->getHealth()) / bp.pet->getMaxHealth();
        RectangleShape background(Vector2f(40.f, 5.f));
        background.setFillColor(Color::Red);
        background.setPosition(pos.x - 20.f, pos.y - 30.f);
        window.draw(background);
        RectangleShape healthBar(Vector2f(40.f * healthPercent, 5.f));
        healthBar.setFillColor(Color::Green);
        healthBar.setPosition(pos.x - 20.f, pos.y - 30.f);
        window.draw(healthBar);
    }

    float clamp(float value, float min, float max) 
    {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }
};

class GameManager 
{
private:
    string gameState;
    Player* player;
    Guild* guild;
    Shop shop;
    TrainingCamp trainingCamp;
    SaveProgress save;
    Texture bgTexture, dragonTexture, phoenixTexture, unicornTexture, griffinTexture;
    Sprite background;
    Music bgMusic;
    SoundBuffer attackBuffer;
    Sound attackSound;
    string usernameInput;
    Text usernameText;
    RectangleShape usernameBox;
    Font font;
    Text usernameLabel;

    float profileScrollOffset;
    bool isDraggingScroll;
    float scrollBarWidth;
    float lastMouseY;
    bool petAdopted[4];
    int selectedPetIndex;
    CircleShape ball;
    Vector2f ballVelocity;
    int trainingScore;
    Clock trainingTimer;

    float gameDuration;
    bool gameActive;

    struct Button 
    {
        RectangleShape shape;
        Text text;
        void set(Font& font, const string& label, float x, float y) 
        {
            shape.setSize(Vector2f(150, 40));
            shape.setPosition(x, y);
            shape.setFillColor(Color::White);
            text.setFont(font);
            text.setString(label);
            text.setCharacterSize(20);
            text.setFillColor(Color::Black);
            text.setPosition(x + 10, y + 10);
        }
    };
    Button petSelectButtons[5];
    Sprite petSelectSprites[5];
    Button goBackButton;
    BattleScene* currentBattle;
    int selectedPetIndices[3];
    int selectedPetCount;
    bool petSelected[5];
    int maxSelection;
    int battleMode;
    Button soundToggleButton;
    Clock clock;
    float inventoryScrollOffset;
    float petSelectScrollOffset;      
    int selectedItemIndex;      
    bool lastUserWon;
    bool soundOn = true;
    int lastSelectedPetIndex;

public:
    GameManager() 
    {
        gameState = "Enter Name";
        player = NULL;
        guild= NULL;
        profileScrollOffset = 0.f;
        isDraggingScroll = false;
        scrollBarWidth = 20.f;
        lastMouseY = 0.f;
        selectedPetIndex = -1;
        trainingScore = 0;
        gameDuration = 30.f;
        gameActive = false;
        currentBattle = NULL;
        selectedPetCount = 0;
        maxSelection = 0;
        battleMode = 0;
        inventoryScrollOffset = 0.f;
        petSelectScrollOffset = 0.f;
        selectedItemIndex = -1;

        for (int i = 0; i < 4; ++i)
        {
            petAdopted[i] = false;
        }
        for (int i = 0; i < 5; ++i)
        {
            petSelected[i] = false;
        }

        if (!font.loadFromFile("arial.ttf")) 
        { 
            cerr << "Failed to load font!" << endl; exit(1);
        }

        usernameLabel.setFont(font);
        usernameLabel.setString("Enter the username:");
        usernameLabel.setCharacterSize(24);
        usernameLabel.setFillColor(Color::Black);
        usernameLabel.setPosition(300, 160);

        usernameText.setFont(font);
        usernameText.setCharacterSize(24);
        usernameText.setFillColor(Color::Black);
        usernameText.setPosition(310, 200);

        usernameBox.setSize(Vector2f(300, 40));
        usernameBox.setPosition(300, 200);
        usernameBox.setFillColor(Color::White);

        if (!bgTexture.loadFromFile("background.png")) 
        { 
            cerr << "Failed to load background texture!" << endl; exit(1); 
        }
        background.setTexture(bgTexture);
        Vector2u textureSize = bgTexture.getSize();
        Vector2u windowSize(800, 600);

        float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
        float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
        background.setScale(scaleX, scaleY);

        if (!dragonTexture.loadFromFile("dragon.png") ||!phoenixTexture.loadFromFile("phoenix.png") ||!unicornTexture.loadFromFile("unicorn.png") ||!griffinTexture.loadFromFile("griffin.png")) 
        {
            cerr << "Failed to load pet textures!" << endl; exit(1);
        }

        if (!bgMusic.openFromFile("bg_music.wav"))
        {
            exit(1);
        }
        bgMusic.setLoop(true);
        bgMusic.play();


        if (!attackBuffer.loadFromFile("attack.wav"))
        {
            exit(1);
        }
        attackSound.setBuffer(attackBuffer);

        ball.setRadius(20.f);
        ball.setFillColor(Color::Red);
        ball.setPosition(400, 300);
        ballVelocity = Vector2f(2.f, 2.f);
        soundToggleButton.set(font, "Sound: On", 300, 250);

        goBackButton.set(font, "Go Back", 40, 500);
        for (int i = 0; i < 5; ++i)
        {
            petSelectButtons[i].set(font, "", 0, 0);
        }
    }

    ~GameManager() 
    {
        delete player;
        delete guild;
        delete currentBattle;
    }

    bool isPetAdopted(const string& type) const 
    {
        if (type == "Dragon")
        {
            return petAdopted[0];
        }
        if (type == "Unicorn")
        {
            return petAdopted[1];
        }
        if (type == "Griffin")
        {
            return petAdopted[2];
        }
        if (type == "Phoenix")
        {
            return petAdopted[3];
        }
        return false;
    }

    void markPetAdopted(const string& type) 
    {
        if (type == "Dragon")
        {
            petAdopted[0] = true;
        }
        else if (type == "Unicorn")
        {
            petAdopted[1] = true;
        }
        else if (type == "Griffin")
        {
            petAdopted[2] = true;
        }
        else if (type == "Phoenix")
        {
            petAdopted[3] = true;
        }
    }

    void updateAdoptionStatus() 
    {
        for (int i = 0; i < player->getPetCount(); ++i)
        {
            Pet* pet = player->getPetAt(i);
            markPetAdopted(pet->getType());
        }
    }

    Pet** getGuildTeam(Pet* userPet)
    {
        Pet** team = new Pet * [3];
        team[0] = userPet;

        if (guild->getPlayerCount() >= 3) 
        {
            Player* p1 = guild->getPlayerAt(1);
            team[1] = p1->getPetAt(rand() % p1->getPetCount());
            Player* p2 = guild->getPlayerAt(2);
            team[2] = p2->getPetAt(rand() % p2->getPetCount());
        }

        else 
        {
            team[1] = player->getPetAt(rand() % player->getPetCount());
            team[2] = player->getPetAt(rand() % player->getPetCount());
        }
        return team;
    }

    void startBattle() 
    {
        Pet** userTeamPets = NULL;
        int userTeamCount = 0;

        if (battleMode == 1) 
        {
            userTeamCount = 1;
            userTeamPets = new Pet * [1];
            userTeamPets[0] = player->getPetAt(selectedPetIndices[0]);
        }
        else if (battleMode == 2) 
        {
            userTeamCount = 2;
            userTeamPets = new Pet * [2];
            userTeamPets[0] = player->getPetAt(selectedPetIndices[0]);
            userTeamPets[1] = player->getPetAt(selectedPetIndices[1]);
        }
        else if (battleMode == 3) 
        {
            userTeamCount = 3;
            Pet* userPet = player->getPetAt(selectedPetIndices[0]);
            userTeamPets = getGuildTeam(userPet);
        }
        else 
        {
            cout << "Error: Invalid battle mode (" << battleMode << "). Defaulting to 1v1." << endl;
            battleMode = 1;
            userTeamCount = 1;
            userTeamPets = new Pet * [1];
            userTeamPets[0] = player->getPetAt(selectedPetIndices[0]);
        }

        Pet** opponentTeam = player->getOpponentTeam(userTeamCount);

        currentBattle = new BattleScene();
        currentBattle->initialize(battleMode, userTeamPets, userTeamCount, opponentTeam, userTeamCount, 0, dragonTexture, phoenixTexture, unicornTexture, griffinTexture, font);

        if (battleMode != 3) 
        {
            delete[] userTeamPets;
        }
        else 
        {
            delete[] userTeamPets;
        }
        delete[] opponentTeam;

        gameState = "Battle";
    }

    void run() 
    {
        RenderWindow window(VideoMode(800, 600), "Magical Pets Kingdom");
        Button inventoryButtons[10];
        Button buttons[9];

        string labels[] = { "Profile", "Adopt Pet", "Training", "Arena", "History", "Shop", "Inventory", "Exit", "Settings" };
        
        for (int i = 0; i < 9; ++i) 
        {
            buttons[i].set(font, labels[i], 300, 50 + i * 60);
        }

        Button battleButtons[3];
        string battleLabels[] = { "1v1", "2v2", "Guild War" };

        for (int i = 0; i < 3; ++i) 
        {
            battleButtons[i].set(font, battleLabels[i], 300, 200 + i * 60);
        }

        Button adoptButtons[4];
        string adoptLabels[] = { "Dragon", "Unicorn", "Griffin", "Phoenix" };
        Sprite adoptSprites[4];

        for (int i = 0; i < 4; ++i) 
        {
            adoptButtons[i].set(font, adoptLabels[i], 500, 150 + i * 120);
            if (i == 0)
            {
                adoptSprites[i].setTexture(dragonTexture);
            }
            else if (i == 1)
            {
                adoptSprites[i].setTexture(unicornTexture);
            }
            else if (i == 2)
            {
                adoptSprites[i].setTexture(griffinTexture);
            }
            else if (i == 3)
            {
                adoptSprites[i].setTexture(phoenixTexture);
            }
            adoptSprites[i].setScale(0.4f, 0.4f);
            FloatRect bounds = adoptSprites[i].getLocalBounds();
            adoptSprites[i].setOrigin(bounds.width / 2, bounds.height / 2);
            adoptSprites[i].setPosition(300, 170 + i * 120);
        }

        while (window.isOpen()) 
        {
            float deltaTime = clock.restart().asSeconds();
            Event event;
            Vector2i mousePos = Mouse::getPosition(window);

            while (window.pollEvent(event)) 
            {
                if (event.type == Event::Closed) 
                {
                    if (player) save.saveData(player);
                    window.close();
                }

                if (gameState == "Enter Name") 
                {
                    if (event.type == Event::TextEntered) 
                    {
                        if (event.text.unicode == '\b') 
                        {
                            if (!usernameInput.empty())
                            {
                                usernameInput.pop_back();
                            }
                        }
                        else if (event.text.unicode == '\r') 
                        {
                            if (!usernameInput.empty()) 
                            {
                                if (save.doesPlayerExist(usernameInput)) 
                                {
                                    player = save.loadData(usernameInput);
                                    updateAdoptionStatus();
                                }
                                else 
                                {
                                    player = new Player();
                                    player->setName(usernameInput.c_str());
                                }
                                guild = new Guild("Magic Guild", 5);
                                guild->addPlayer(player);

                                for (int i = 0; i < 4; ++i) 
                                {
                                    Player* aiPlayer = new Player();
                                    aiPlayer->setName(("AI Player " + to_string(i + 1)).c_str());
                                    for (int j = 0; j < 3; ++j) 
                                    {
                                        string type = (j % 4 == 0) ? "Dragon" : (j % 4 == 1) ? "Phoenix" : (j % 4 == 2) ? "Unicorn" : "Griffin";
                                        Pet* pet = createPet(type, type + " of AI " + to_string(i + 1));
                                        if (type == "Dragon")
                                        {
                                            pet->setSprite(dragonTexture, 0, 0);
                                        }
                                        else if (type == "Phoenix")
                                        {
                                            pet->setSprite(phoenixTexture, 0, 0);
                                        }
                                        else if (type == "Unicorn")
                                        {
                                            pet->setSprite(unicornTexture, 0, 0);
                                        }
                                        else if (type == "Griffin")
                                        {
                                            pet->setSprite(griffinTexture, 0, 0);
                                        }
                                        aiPlayer->addPet(pet);
                                    }
                                    guild->addPlayer(aiPlayer);
                                }

                                for (int i = 0; i < player->getPetCount(); ++i)
                                {
                                    Pet* pet = player->getPetAt(i);
                                    if (pet->getType() == "Dragon")
                                    {
                                        pet->setSprite(dragonTexture, 50, 150 + i * 100);
                                    }
                                    else if (pet->getType() == "Phoenix")
                                    {
                                        pet->setSprite(phoenixTexture, 50, 150 + i * 100);
                                    }
                                     
                                    else if (pet->getType() == "Unicorn")
                                    {
                                        pet->setSprite(unicornTexture, 50, 150 + i * 100);
                                    }
                                        
                                    else if (pet->getType() == "Griffin")
                                    {
                                        pet->setSprite(griffinTexture, 50, 150 + i * 100);
                                    }
                                        
                                }
                                gameState = "START";
                            }
                        }
                        else if (event.text.unicode < 128 && isprint(event.text.unicode))
                        {
                            if (usernameInput.length() < 20)
                            {
                                usernameInput += static_cast<char>(event.text.unicode);
                            }
                        }
                        usernameText.setString(usernameInput);
                    }
                }
                else if (gameState == "Profile") 
                {
                    if (event.type == Event::MouseWheelScrolled) 
                    {
                        if (event.mouseWheelScroll.wheel == Mouse::VerticalWheel) 
                        {
                            profileScrollOffset -= event.mouseWheelScroll.delta * 20;
                            float totalContentHeight = player->getPetCount() * 200.f;
                            float visibleHeight = 600.f;
                            float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                            profileScrollOffset = clamp(profileScrollOffset, 0.f, maxScroll);
                        }
                    }
                    else if (event.type == Event::MouseButtonPressed) 
                    {
                        if (event.mouseButton.button == Mouse::Left) 
                        {
                            Vector2i mousePos = Mouse::getPosition(window);
                            float totalContentHeight = player->getPetCount() * 200.f;
                            float visibleHeight = 600.f;

                            if (totalContentHeight > visibleHeight) 
                            {
                                float scrollBarHeight = visibleHeight * (visibleHeight / totalContentHeight);
                                float scrollBarPosition = (profileScrollOffset / totalContentHeight) * visibleHeight;
                                FloatRect thumbRect(780 - scrollBarWidth + 2, scrollBarPosition + 2,scrollBarWidth - 4, scrollBarHeight - 4);
                                if (thumbRect.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                                {
                                    isDraggingScroll = true;
                                    lastMouseY = static_cast<float>(mousePos.y);
                                }
                            }

                            if (goBackButton.shape.getGlobalBounds().contains(static_cast<float>(mousePos.x),
                                static_cast<float>(mousePos.y))) 
                            {
                                gameState = "START";
                            }
                        }
                    }
                    else if (event.type == Event::MouseMoved && isDraggingScroll) 
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        float deltaY = static_cast<float>(mousePos.y) - lastMouseY;
                        lastMouseY = static_cast<float>(mousePos.y);
                        float totalContentHeight = player->getPetCount() * 200.f;
                        float visibleHeight = 600.f;
                        float scrollRatio = totalContentHeight / visibleHeight;
                        profileScrollOffset += deltaY * scrollRatio;
                        float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                        profileScrollOffset = clamp(profileScrollOffset, 0.f, maxScroll);
                    }
                    else if (event.type == Event::MouseButtonReleased) 
                    {
                        if (event.mouseButton.button == Mouse::Left) 
                        {
                            isDraggingScroll = false;
                        }
                    }
                }
                else if (gameState == "Training") 
                {
                    if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) 
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        if (player && player->getPetCount() > 0) 
                        {
                            int petDisplayCount = std::min(player->getPetCount(), 5);

                            for (int i = 0; i < petDisplayCount; ++i) 
                            {
                                if (petSelectButtons[i].shape.getGlobalBounds().contains(mousePos.x, mousePos.y))
                                {
                                    selectedPetIndex = i;
                                    gameState = "Training Game";
                                    trainingScore = 0;
                                    gameActive = true;
                                    trainingTimer.restart();
                                    ball.setPosition(400, 300);
                                    ballVelocity = Vector2f(2.f, 2.f);
                                }
                            }
                        }
                        if (goBackButton.shape.getGlobalBounds().contains(mousePos.x, mousePos.y))
                        {
                            gameState = "START";
                        }
                    }
                }
                else if (gameState == "Training Game") 
                {
                    if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) 
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        if (gameActive && ball.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                        {
                            trainingScore++;
                            float x = static_cast<float>(rand() % (800 - 40) + 20);
                            float y = static_cast<float>(rand() % (600 - 40) + 20);
                            ball.setPosition(x, y);
                            ballVelocity.x = (rand() % 2 + 2);
                            ballVelocity.y = (rand() % 2 + 2);
                            attackSound.play();
                        }
                        if (goBackButton.shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                        {
                            gameState = "Training";
                            gameActive = false;
                        }
                    }
                }
                else if (gameState == "Arena") 
                {
                    if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) 
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        for (int i = 0; i < 3; ++i) 
                        {
                            if (battleButtons[i].shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                            {
                                gameState = "Select Pets";
                                maxSelection = (i == 0) ? 1 : (i == 1) ? 2 : 3;
                                battleMode = i + 1;
                                selectedPetCount = 0;
                                for (int j = 0; j < 5; ++j) petSelected[j] = false;
                            }
                        }

                        if (goBackButton.shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                        {
                            gameState = "START";
                        }
                    }
                }
                else if (gameState == "Select Pets") 
                {
                    if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        int petDisplayCount = std::min(player->getPetCount(), 5);

                        for (int i = 0; i < petDisplayCount; ++i) 
                        {
                            if (petSelectButtons[i].shape.getGlobalBounds().contains(mousePos.x, mousePos.y))
                            {
                                if (!petSelected[i] && selectedPetCount < maxSelection) 
                                {
                                    petSelected[i] = true;
                                    selectedPetIndices[selectedPetCount] = i;
                                    selectedPetCount++;
                                    if (selectedPetCount == maxSelection) 
                                    {
                                        startBattle();
                                    }
                                }
                                else if (petSelected[i]) 
                                {
                                    petSelected[i] = false;
                                    for (int j = 0; j < selectedPetCount; ++j)
                                    {
                                        if (selectedPetIndices[j] == i) 
                                        {
                                            for (int k = j; k < selectedPetCount - 1; ++k) 
                                            {
                                                selectedPetIndices[k] = selectedPetIndices[k + 1];
                                            }
                                            selectedPetCount--;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        if (goBackButton.shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                        {
                            gameState = "Arena";
                        }
                    }
                }
                else if (gameState == "Battle") 
                {
                    currentBattle->handleInput(event, mousePos);
                }
                else if (gameState == "Inventory") 
                {
                    if (event.type == Event::MouseWheelScrolled) 
                    {
                        if (event.mouseWheelScroll.wheel == Mouse::VerticalWheel) 
                        {
                            inventoryScrollOffset -= event.mouseWheelScroll.delta * 20;
                            float totalContentHeight = player->getItemCount() * 60.f;
                            float visibleHeight = 600.f;
                            float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                            inventoryScrollOffset = clamp(inventoryScrollOffset, 0.f, maxScroll);
                        }
                    }
                    else if (event.type == Event::MouseButtonPressed) 
                    {
                        if (event.mouseButton.button == Mouse::Left) 
                        {
                            Vector2i mousePos = Mouse::getPosition(window);
                            float totalContentHeight = player->getItemCount() * 60.f;
                            float visibleHeight = 600.f;

                            if (totalContentHeight > visibleHeight) 
                            {
                                float scrollBarHeight = visibleHeight * (visibleHeight / totalContentHeight);
                                float scrollBarPosition = (inventoryScrollOffset / totalContentHeight) * visibleHeight;
                                FloatRect thumbRect(780 - scrollBarWidth + 2, scrollBarPosition + 2,
                                    scrollBarWidth - 4, scrollBarHeight - 4);
                                if (thumbRect.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                                {
                                    isDraggingScroll = true;
                                    lastMouseY = static_cast<float>(mousePos.y);
                                }
                            }
                            float startY = 100.f - inventoryScrollOffset;
                            for (int i = 0; i < player->getItemCount(); ++i) 
                            {
                                FloatRect itemRect(50, startY + i * 60, 700, 60);
                                if (itemRect.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                                {
                                    selectedItemIndex = i;
                                    gameState = "Select Pet for Item";
                                }
                            }
                            if (goBackButton.shape.getGlobalBounds().contains(static_cast<float>(mousePos.x),static_cast<float>(mousePos.y))) 
                            {
                                gameState = "START";
                            }
                        }
                    }
                    else if (event.type == Event::MouseMoved && isDraggingScroll)
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        float deltaY = static_cast<float>(mousePos.y) - lastMouseY;
                        lastMouseY = static_cast<float>(mousePos.y);
                        float totalContentHeight = player->getItemCount() * 60.f;
                        float visibleHeight = 600.f;
                        float scrollRatio = totalContentHeight / visibleHeight;
                        inventoryScrollOffset += deltaY * scrollRatio;
                        float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                        inventoryScrollOffset = clamp(inventoryScrollOffset, 0.f, maxScroll);
                    }
                    else if (event.type == Event::MouseButtonReleased) 
                    {
                        if (event.mouseButton.button == Mouse::Left) 
                        {
                            isDraggingScroll = false;
                        }
                    }
                }
                else if (gameState == "Select Pet for Item") 
                {
                    if (event.type == Event::MouseWheelScrolled) 
                    {
                        if (event.mouseWheelScroll.wheel == Mouse::VerticalWheel) 
                        {
                            petSelectScrollOffset -= event.mouseWheelScroll.delta * 20;
                            float totalContentHeight = player->getPetCount() * 200.f;
                            float visibleHeight = 600.f;
                            float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                            petSelectScrollOffset = clamp(petSelectScrollOffset, 0.f, maxScroll);
                        }
                    }
                    else if (event.type == Event::MouseButtonPressed)
                    {
                        if (event.mouseButton.button == Mouse::Left) 
                        {
                            Vector2i mousePos = Mouse::getPosition(window);
                            float totalContentHeight = player->getPetCount() * 200.f;
                            float visibleHeight = 600.f;
                            if (totalContentHeight > visibleHeight) 
                            {
                                float scrollBarHeight = visibleHeight * (visibleHeight / totalContentHeight);
                                float scrollBarPosition = (petSelectScrollOffset / totalContentHeight) * visibleHeight;
                                FloatRect thumbRect(780 - scrollBarWidth + 2, scrollBarPosition + 2,scrollBarWidth - 4, scrollBarHeight - 4);
                                if (thumbRect.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                                {
                                    isDraggingScroll = true;
                                    lastMouseY = static_cast<float>(mousePos.y);
                                }
                            }
                            float startY = 80.f - petSelectScrollOffset;
                            for (int i = 0; i < player->getPetCount(); ++i) 
                            {
                                FloatRect petRect(50, startY + i * 200, 700, 180);
                                if (petRect.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                                {
                                    Pet* selectedPet = player->getPetAt(i);
                                    Item* selectedItem = player->getItemAt(selectedItemIndex);
                                    if (selectedPet->addItem(selectedItem)) 
                                    {
                                        player->removeItem(selectedItemIndex);
                                        save.saveData(player);
                                    }
                                    gameState = "Inventory";
                                }
                            }
                            if (goBackButton.shape.getGlobalBounds().contains(static_cast<float>(mousePos.x),static_cast<float>(mousePos.y)))
                            {
                                gameState = "Inventory";
                            }
                        }
                    }
                    else if (event.type == Event::MouseMoved && isDraggingScroll) 
                    {
                        Vector2i mousePos = Mouse::getPosition(window);
                        float deltaY = static_cast<float>(mousePos.y) - lastMouseY;
                        lastMouseY = static_cast<float>(mousePos.y);
                        float totalContentHeight = player->getPetCount() * 200.f;
                        float visibleHeight = 600.f;
                        float scrollRatio = totalContentHeight / visibleHeight;
                        petSelectScrollOffset += deltaY * scrollRatio;
                        float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                        petSelectScrollOffset = clamp(petSelectScrollOffset, 0.f, maxScroll);
                    }
                    else if (event.type == Event::MouseButtonReleased) 
                    {
                        if (event.mouseButton.button == Mouse::Left) 
                        {
                            isDraggingScroll = false;
                        }
                    }
                }
                else if (event.type == Event::MouseButtonPressed) 
                {
                    Vector2i mousePos = Mouse::getPosition(window);

                    if (gameState == "START") 
                    {
                        for (int i = 0; i < 9; ++i) 
                        {
                            if (buttons[i].shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                            {
                                if (labels[i] == "Exit") 
                                {
                                    save.saveData(player);
                                    window.close();
                                }
                                else 
                                {
                                    gameState = labels[i];
                                }
                            }
                        }
                    }
                    else if (gameState == "Adopt Pet") 
                    {
                        for (int i = 0; i < 4; ++i) 
                        {
                            if (!petAdopted[i] && adoptButtons[i].shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                            {
                                string type = adoptLabels[i];
                                Pet* newPet = createPet(type, type);
                                if (type == "Dragon") newPet->setSprite(dragonTexture, 0, 0);
                                else if (type == "Phoenix") newPet->setSprite(phoenixTexture, 0, 0);
                                else if (type == "Unicorn") newPet->setSprite(unicornTexture, 0, 0);
                                else if (type == "Griffin") newPet->setSprite(griffinTexture, 0, 0);
                                player->addPet(newPet);
                                markPetAdopted(type);
                                save.saveData(player);
                                gameState = "START";
                            }
                        }
                        if (goBackButton.shape.getGlobalBounds().contains(mousePos.x, mousePos.y)) 
                        {
                            gameState = "START";
                        }
                    }
                    else if (gameState == "Shop") 
                    {
                        for (int i = 0; i < 4; ++i) 
                        {
                            if (FloatRect(600.f, 110.f + i * 70.f, 80.f, 40.f).contains(static_cast<float>(mousePos.x),static_cast<float>(mousePos.y))) 
                            {
                                shop.purchaseItem(player, i + 1);
                                save.saveData(player);
                            }
                        }
                        if (goBackButton.shape.getGlobalBounds().contains(static_cast<float>(mousePos.x),static_cast<float>(mousePos.y))) 
                        {
                            gameState = "START";
                        }
                    }

                    else if (gameState == "Battle Result" || gameState == "History") 
                    {
                        if (goBackButton.shape.getGlobalBounds().contains(mousePos.x, mousePos.y))
                        {
                            gameState = "START";
                        }
                    }
                    else if (gameState == "Settings" && event.type == Event::MouseButtonPressed) 
                    {
                        Vector2i mousePos = Mouse::getPosition(window);

                        if (soundToggleButton.shape.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) 
                        {
                            soundOn = !soundOn;
                            soundToggleButton.text.setString(soundOn ? "Sound: On" : "Sound: Off");
                            if (soundOn) 
                            {
                                if (bgMusic.getStatus() != SoundSource::Playing)
                                {
                                    bgMusic.play();
                                }
                            }
                            else
                            {
                                if (bgMusic.getStatus() == SoundSource::Playing)
                                {
                                    bgMusic.pause();
                                }
                            }
                        }

                        if (goBackButton.shape.getGlobalBounds().contains(static_cast<float>(mousePos.x),static_cast<float>(mousePos.y))) 
                        {
                            gameState = "START";
                        }
                    }


                }
            }

            if (gameState == "Training Game" && gameActive) 
            {
                float deltaTime = trainingTimer.getElapsedTime().asSeconds();

                if (deltaTime >= gameDuration) 
                {
                    gameActive = false;
                    int levelsGained = 0;
                    if (selectedPetIndex >= 0 && selectedPetIndex < player->getPetCount()) 
                    {
                        Pet* selectedPet = player->getPetAt(selectedPetIndex);
                        int points = trainingScore;

                        if (points > 0) 
                        {
                            selectedPet->increaseTrainingPoints(points);
                            int pointsForHealth = points / 2;
                            trainingCamp.allocatePoints(selectedPet, 1, pointsForHealth);
                            levelsGained = selectedPet->getTrainingPoints() / 5;
                            for (int i = 0; i < levelsGained; i++) 
                            {
                                selectedPet->levelUp();
                            }
                            save.saveData(player);
                        }
                    }
                    int pointsEarned = trainingScore;
                    trainingScore = (pointsEarned << 16) | levelsGained;
                }
                else 
                {
                    Vector2f pos = ball.getPosition();
                    pos += ballVelocity * deltaTime / 60.f;
                    if (pos.x < 20 || pos.x > 780)
                    {
                        ballVelocity.x = -ballVelocity.x;
                    }
                    if (pos.y < 20 || pos.y > 580)
                    {
                        ballVelocity.y = -ballVelocity.y;
                    }
                    ball.setPosition(pos);
                }
            }

            if (gameState == "Battle" && currentBattle) 
            {
                currentBattle->update(deltaTime);
                if (currentBattle->isBattleOver()) 
                {

                    player->addBattleHistory(currentBattle->getUserWon() ? "Victory" : "Defeat");
                    if (currentBattle->isBattleOver()) 
                    {
                        lastUserWon = currentBattle->getUserWon();
                        lastSelectedPetIndex = selectedPetIndices[0];
                        player->addBattleHistory(lastUserWon ? "Victory" : "Defeat");
                        delete currentBattle;
                        currentBattle = NULL;
                        gameState = "Battle Result";
                    }
                }
            }

            window.clear();
            window.draw(background);

            if (gameState == "Enter Name") 
            {
                window.draw(usernameLabel);
                window.draw(usernameBox);
                window.draw(usernameText);
            }

            else if (gameState == "START") 
            {
                Text title("Magical Pets Kingdom", font, 30);
                title.setPosition(250, 20);
                title.setFillColor(Color::Black);
                window.draw(title);
                for (int i = 0; i < 9; ++i) 
                {
                    window.draw(buttons[i].shape);
                    window.draw(buttons[i].text);
                }
            }
            else if (gameState == "Settings") 
            {
                Text title;
                title.setFont(font);
                title.setString("Settings");
                title.setCharacterSize(30);
                title.setFillColor(Color::Black);
                title.setPosition(300, 100);
                window.draw(title);

                RectangleShape soundButton(Vector2f(120, 40));
                soundButton.setPosition(450.f, 195.f);
                soundButton.setFillColor(Color::White);

                Text soundText;
                soundText.setFont(font);
                soundText.setCharacterSize(18);
                soundText.setFillColor(Color::Black);
                soundText.setPosition(455.f, 200.f);
                window.draw(soundText);
                window.draw(soundToggleButton.shape);
                window.draw(soundToggleButton.text);

                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }


            else if (gameState == "Profile") 
            {
                float totalContentHeight = player->getPetCount() * 200.f;
                float visibleHeight = 600.f;
                float maxScroll = max(0.f, totalContentHeight - visibleHeight);
                profileScrollOffset = clamp(profileScrollOffset, 0.f, maxScroll);
                player->display(window, font, profileScrollOffset);
                if (totalContentHeight > visibleHeight) 
                {
                    float scrollBarHeight = visibleHeight * (visibleHeight / totalContentHeight);
                    float scrollBarPosition = (profileScrollOffset / totalContentHeight) * visibleHeight;
                    RectangleShape scrollBack(Vector2f(scrollBarWidth, visibleHeight));
                    scrollBack.setFillColor(Color(60, 60, 60));
                    scrollBack.setPosition(780 - scrollBarWidth, 0);
                    window.draw(scrollBack);
                    RectangleShape scrollThumb(Vector2f(scrollBarWidth - 4, scrollBarHeight - 4));
                    scrollThumb.setFillColor(Color(100, 100, 100));
                    scrollThumb.setPosition(780 - scrollBarWidth + 2, scrollBarPosition + 2);
                    window.draw(scrollThumb);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Adopt Pet") 
            {
                Text title("Adopt a Pet", font, 30);
                title.setPosition(300, 50);
                window.draw(title);
                for (int i = 0; i < 4; ++i) 
                {
                    RectangleShape card(Vector2f(100, 100));
                    card.setFillColor(Color(40, 40, 40, 200));
                    card.setPosition(250, 130 + i * 120);
                    window.draw(card);

                    if (petAdopted[i]) 
                    {
                        adoptButtons[i].shape.setFillColor(Color(100, 100, 100));
                        adoptButtons[i].text.setFillColor(Color(150, 150, 150));
                    }
                    else 
                    {
                        adoptButtons[i].shape.setFillColor(Color::White);
                        adoptButtons[i].text.setFillColor(Color::Black);
                    }
                    window.draw(adoptSprites[i]);
                    window.draw(adoptButtons[i].shape);
                    window.draw(adoptButtons[i].text);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Training") 
            {
                Text title("Select a Pet to Train", font, 30);
                title.setPosition(250, 50);
                window.draw(title);
                if (!player || player->getPetCount() == 0) 
                {
                    Text noPets("No pets available. Adopt a pet first!", font, 24);
                    noPets.setPosition(200, 300);
                    noPets.setFillColor(Color::Red);
                    window.draw(noPets);
                }
                else 
                {
                    int petDisplayCount = std::min(player->getPetCount(), 5);
                    for (int i = 0; i < petDisplayCount; ++i) 
                    {
                        Pet* pet = player->getPetAt(i);
                        if (pet) 
                        {
                            petSelectButtons[i].set(font, pet->getName(), 500, 130 + i * 120);
                            Sprite& sprite = petSelectSprites[i];

                            if (pet->getType() == "Dragon")
                            {
                                sprite.setTexture(dragonTexture);
                            }
                            else if (pet->getType() == "Phoenix")
                            {
                                sprite.setTexture(phoenixTexture);
                            }
                            else if (pet->getType() == "Unicorn")
                            {
                                sprite.setTexture(unicornTexture);
                            }
                            else if (pet->getType() == "Griffin")
                            {
                                sprite.setTexture(griffinTexture);
                            }
                            sprite.setScale(0.4f, 0.4f);
                            FloatRect bounds = sprite.getLocalBounds();
                            sprite.setOrigin(bounds.width / 2, bounds.height / 2);
                            sprite.setPosition(300, 150 + i * 120);

                            RectangleShape card(Vector2f(600, 100));
                            card.setFillColor(Color(40, 40, 40, 200));
                            card.setPosition(100, 110 + i * 120);
                            window.draw(card);
                            window.draw(sprite);
                            window.draw(petSelectButtons[i].shape);
                            window.draw(petSelectButtons[i].text);
                        }
                    }
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Training Game") 
            {
                Text title("Click the Ball!", font, 30);
                title.setPosition(300, 50);
                window.draw(title);
                Text scoreText("Score: " + to_string(trainingScore), font, 24);
                scoreText.setPosition(50, 50);
                scoreText.setFillColor(Color::Black);
                window.draw(scoreText);

                Text timeText("Time: " + to_string(static_cast<int>(gameDuration - trainingTimer.getElapsedTime().asSeconds())), font, 24);
                timeText.setPosition(600, 50);
                timeText.setFillColor(Color::Black);
                window.draw(timeText);

                if (gameActive) 
                {
                    window.draw(ball);
                }
                else 
                {
                    int pointsEarned = trainingScore >> 16;
                    int levelsGained = trainingScore & 0xFFFF;
                    int healthGained = (pointsEarned / 2) * 10;
                    Text result("Training Complete! Earned " + to_string(pointsEarned) + " points, +" + to_string(healthGained) + " health, +" + to_string(levelsGained) + " levels", font, 24);
                    result.setPosition(100, 300);
                    result.setFillColor(Color::Green);
                    window.draw(result);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Arena") 
            {
                Text title("Arena", font, 30);
                title.setPosition(350, 100);
                window.draw(title);

                for (int i = 0; i < 3; ++i) 
                {
                    window.draw(battleButtons[i].shape);
                    window.draw(battleButtons[i].text);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Select Pets") 
            {
                Text title("Select Pets for Battle", font, 30);
                title.setPosition(250, 50);
                window.draw(title);
                int petDisplayCount = std::min(player->getPetCount(), 5);

                for (int i = 0; i < petDisplayCount; ++i) 
                {
                    RectangleShape card(Vector2f(700, 180));
                    card.setFillColor(petSelected[i] ? Color(100, 100, 100) : Color(40, 40, 40, 200));
                    card.setPosition(50, 110 + i * 200);
                    window.draw(card);
                    player->getPetAt(i)->displayPet(window, font, 70, 130 + i * 200);
                    petSelectButtons[i].shape.setPosition(600, 130 + i * 200);
                    petSelectButtons[i].text.setString("Select");
                    window.draw(petSelectButtons[i].shape);
                    window.draw(petSelectButtons[i].text);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }

            else if (gameState == "Battle")
            {
                if (currentBattle) currentBattle->draw(window);
            }
            else if (gameState == "Battle Result") 
            {
                Text result(lastUserWon ? "Victory!" : "You Lose!", font, 40);
                result.setPosition(300, 200);
                result.setFillColor(lastUserWon ? Color::Green : Color::Red);
                window.draw(result);

                if (player->getPetCount() > 0 && lastSelectedPetIndex >= 0)
                {

                    player->getPetAt(lastSelectedPetIndex)->displayPet(window, font, 50, 150);
                }

                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Shop") 
            {
                shop.display(window, font);
                for (int i = 0; i < 4; ++i) 
                {
                    RectangleShape buyBtn(Vector2f(80, 40));
                    buyBtn.setFillColor(Color::White);
                    buyBtn.setOutlineColor(Color::Black);
                    buyBtn.setOutlineThickness(2.f);
                    buyBtn.setPosition(600.f, 110.f + i * 70.f);
                    window.draw(buyBtn);

                    Text buyText("Buy", font, 20);
                    buyText.setFillColor(Color::Black);
                    buyText.setPosition(610.f, 115.f + i * 70.f);
                    window.draw(buyText);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
                Text coinsText("Coins: " + to_string(player->getCoins()), font, 24);
                coinsText.setPosition(500, 50);
                window.draw(coinsText);
            }
            else if (gameState == "History") 
            {
                Text title("Battle History", font, 30);
                title.setPosition(300, 50);
                window.draw(title);
                Text text;
                text.setFont(font);
                text.setCharacterSize(20);
                text.setFillColor(Color::Black);

                for (int i = 0; i < player->getBattleHistoryCount(); ++i) 
                {
                    text.setString(to_string(i + 1) + ". " + player->getBattleHistory(i));
                    text.setPosition(50, 100 + i * 30);
                    window.draw(text);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Inventory") 
            {
                Text title("Inventory", font, 30);
                title.setPosition(350, 50 - inventoryScrollOffset);
                window.draw(title);
                float startY = 100.f - inventoryScrollOffset;

                for (int i = 0; i < player->getItemCount(); ++i) 
                {
                    RectangleShape itemCard(Vector2f(700, 60));
                    itemCard.setFillColor(Color(40, 40, 40, 200));
                    itemCard.setPosition(50, startY + i * 60);
                    window.draw(itemCard);
                    Item* item = player->getItemAt(i);
                    item->display(window, font, 70, startY + i * 60 + 10);
                }
                float totalContentHeight = player->getItemCount() * 60.f;
                float visibleHeight = 600.f;

                if (totalContentHeight > visibleHeight) 
                {
                    float scrollBarHeight = visibleHeight * (visibleHeight / totalContentHeight);
                    float scrollBarPosition = (inventoryScrollOffset / totalContentHeight) * visibleHeight;
                    RectangleShape scrollBack(Vector2f(scrollBarWidth, visibleHeight));
                    scrollBack.setFillColor(Color(60, 60, 60));
                    scrollBack.setPosition(780 - scrollBarWidth, 0);
                    window.draw(scrollBack);
                    RectangleShape scrollThumb(Vector2f(scrollBarWidth - 4, scrollBarHeight - 4));
                    scrollThumb.setFillColor(Color(100, 100, 100));
                    scrollThumb.setPosition(780 - scrollBarWidth + 2, scrollBarPosition + 2);
                    window.draw(scrollThumb);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }
            else if (gameState == "Select Pet for Item") 
            {
                Text title("Select a Pet to Equip Item", font, 30);
                title.setPosition(250, 30 - petSelectScrollOffset);
                window.draw(title);
                float startY = 80.f - petSelectScrollOffset;
                for (int i = 0; i < player->getPetCount(); ++i) 
                {
                    RectangleShape card(Vector2f(700, 180));
                    card.setFillColor(Color(40, 40, 40, 200));
                    card.setPosition(50, startY + i * 200);
                    window.draw(card);
                    player->getPetAt(i)->displayPet(window, font, 70, startY + i * 200 + 20);
                }

                float totalContentHeight = player->getPetCount() * 200.f;
                float visibleHeight = 600.f;

                if (totalContentHeight > visibleHeight) 
                {
                    float scrollBarHeight = visibleHeight * (visibleHeight / totalContentHeight);
                    float scrollBarPosition = (petSelectScrollOffset / totalContentHeight) * visibleHeight;
                    RectangleShape scrollBack(Vector2f(scrollBarWidth, visibleHeight));
                    scrollBack.setFillColor(Color(60, 60, 60));
                    scrollBack.setPosition(780 - scrollBarWidth, 0);
                    window.draw(scrollBack);
                    RectangleShape scrollThumb(Vector2f(scrollBarWidth - 4, scrollBarHeight - 4));
                    scrollThumb.setFillColor(Color(100, 100, 100));
                    scrollThumb.setPosition(780 - scrollBarWidth + 2, scrollBarPosition + 2);
                    window.draw(scrollThumb);
                }
                window.draw(goBackButton.shape);
                window.draw(goBackButton.text);
            }

            window.display();
        }
   
        }
private:
    float clamp(float value, float min, float max) 
    {
        if (value < min)
        {
            return min;
        }
        if (value > max)
        {
            return max;
        }
        return value;
    }
};

int main() 
{
    srand(time(NULL));
    GameManager game;
    game.run();
    return 0;
}