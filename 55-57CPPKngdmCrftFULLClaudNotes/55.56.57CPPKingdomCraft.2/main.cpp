#include <iostream>
using namespace std;

//Polymorphism lesson
//Base class pointers(Enemy*) can point to derived class objects. A pointer lives on the stack. We use a pointer of
// the Enemy class so that the derived class can use the base class functions polymorphically. Which means they dont
//have to be explicitly described within the derived class to access. Example: When enemy2 pointer is set in this example
// if no "attack()" function exists in the Monster class it just uses a default attack() function that is in enemy class.
// Polymorphic means "many" forms. In the instance of Ninja n since the Ninja class has its own attack function we 
// override the Enemy base class attack function even when we Enemy enemy1 pointer to the n object
//

class Enemy {//This is our "parent"/base class - the blueprint all enemies share
protected://"protected" means child/derived classes can see these variables
	int attackPower;//Stores how much damage this enemy does when attacking. This is a storage variable that the 
	//derived classes can use within their attack function to set the damage from the attack function.
public://"public" means anyone can use these functions
	//Constructor - This is a special function that runs automatically when you create an Enemy object
	//Think of it like: when a new enemy is born, it starts with 1 attack power until we give it more.
	Enemy(): attackPower(1){}//Constructor: runs automatically when Enemy is created.  Sets attackPower to 1 by default

	void setAttackPower(int a) {//Function to change how much damage this enemy does
		attackPower = a;//Takes the number 'a' and stores it in attackPower
	}

	virtual void attack() {//"virtual" means child/derived classes can replace this with their own version
		cout << "I am default attack " << attackPower << " damage" << endl;//Displays attack message
	}
};

class EnemyZ {//Another parent/base class - but this one is "abstract" (see below)
public://Anyone can use these functions
	virtual void attack() = 0;//"=0" makes this a PURE virtual function - child/derived classes MUST create their own version
	//This is a PURE virtual function (notice the "=0"). It MUST be overridden by any derived class or we will get a compile
	//error. This makes EnemyZ an "abstract class" that cannot be created on its own - it only exists to be inherited from
};

class Ninja : public Enemy {//Ninja is a child/derived clas that inherits from Enemy(":public Enemy" means inheritance)
public://Anyone can use these functions
	void attack() {//Ninja's custom attack - this REPLACES (overrides) Enemy's attack()
		cout << "Ninja attack! " << attackPower << " damage \n";//Shows ninja-specific attack message
		//Note: attackPower comes from the Enemy parent class - Ninja can use it becasue it's "protected"
	}

};

class Monster : public Enemy {//Monster is another child/derived class of Enemy
public:

	void attack() {//Monster's custom attack - also replaces Enemy's attack()
		cout << "Monster attack!" << attackPower << " damage \n";
	}
};

class Goblin : public Enemy {//Goblin is a child class of Enemy
public:
	//void attack(){//This is commented out - Goblin doesn;t have its own attack()
	//cout << "Goblin attack! " << attackPower << " damage \n";
	//}//Since Goblin has NO custom attack(), it will use Enemy's default attack() instead
};

class Orc : public EnemyZ {//Orc is a child/derived class of EnemyZ (NOT Enemy)
public:
	//Because attack() is a PURE virtual function in EnemyZ, we must override it here. If we don't write this funcion,
	//the program wont compile - we'll get an error.
	void attack() {//Orc MUST have this function because EnemyZ requites it (pure virtual)
		cout << "Orc attack!\n";
	}
};


int main() {//This is where our program starts running
	Ninja n;//Creates a Ninja object named 'n'(attackPower starts at 1 automatically)
	Monster m;//Creates a Monster object named 'm'(attackPower starts at 1 automatically)
	Goblin g;//Creates a Goblin object named 'g' (attackPower starts at 1 automatically)
	//When we create goblin, the Enemy constructor runs and sets attack power to 1
	Enemy e;//Creates a generic Enemy object named 'e' (attackPower starts at 1 automatically)
	Orc o;//Creates an orc object named'o'

	Enemy* enemy1 = &n;//Creates a pointer named enemy1 that points to the Ninja object 'n'
	Enemy* enemy2 = &m;//Creates a pointer named enemy2 that points to the Monster object 'm'
	Enemy* enemy3 = &g;//Creates a pointer named enemy3 that points to the Goblin object 'g'
	EnemyZ* enemy4 = &o;//Creates a pointer named enemy4 that points to the Orc object 'o'
	//The '&' means "address of" - we're storing the memory location where these objects live

	enemy1->setAttackPower(7);//Using a pointer, set Ninja's attack power to 7
	enemy2->setAttackPower(3);//Using the pointer, set Monster's attack power to 3
	//enemy3 -> setAttackPower(5);//Using a pointer, set Goblin's attack power to 5
	//We commented this out so goblin keeps the default 1 attack power 
	e.setAttackPower(1);//Set the generic Enemy's attack power to 1 (it was already 1, so no change

	n.attack();//Calls Ninja's attack() - displays "Ninja attack! 7 damage"
	m.attack();//Calls Monster's attack() - displays "Monster attack! 3 damage!
	g.attack();//Goblin has no custom attack(), so it uses Enemy's default - displays "I am default attack 1 damage"
	e.attack();//Calls Enemy's default attack - displays"I am defalut attack 1 damage"
	o.attack();//Calls Orc's attack() - displays "Orc attack!"
	enemy4->attack();//Uses the pointer to call Orc's attack() - same result as above

}