#include<bits/stdc++.h>
using namespace std;

// Component interface: defines the interface for objects that can have responsibilities added to them dynamically
class ICharacter{
public:
    virtual string getAbilities() const =0;
    virtual ~ICharacter(){} // virtual destructor for interface
};

// Concrete Component:  Basic Mario character with no power-ups
class Mario: public ICharacter{
public:
   string getAbilities() const override{
     return "Mario: Basic abilities";
   }
};

// Abstract Decorator: defines the interface for decorators that can add responsibilities to characters
class CharacterDecorator: public ICharacter{
protected:
    ICharacter* character;
public:
    CharacterDecorator(ICharacter* c){
        this->character = c;  // has-a relationship with ICharacter
    }
    string getAbilities() const override{
        return character->getAbilities();
    }
    virtual ~CharacterDecorator(){
        delete character;
    }
};

// Concrete Decorator: Height increasing power up
class HeightPowerUp: public CharacterDecorator{
    public:
     HeightPowerUp(ICharacter* c): CharacterDecorator(c){ }
     
    string getAbilities() const override{
        return character->getAbilities() + ", Height Power Up: Jump higher";
    }
};

// Concrete Decorator: Gun Shooting power up
class GunPowerUp: public CharacterDecorator{
    public:
     GunPowerUp(ICharacter* c): CharacterDecorator(c){ }

     string getAbilities() const override{
        return character->getAbilities() + ", Gun Power Up: Shoot bullets";
     }
};

// Concrete Decorator: Star Power up (temporary ability)
class StarPowerUp: public CharacterDecorator{
public:
    StarPowerUp(ICharacter* c): CharacterDecorator(c){}
    string getAbilities() const override{
        return character->getAbilities() + ", Star Power Up: Invincible for a short time";
    }

    ~StarPowerUp(){
        cout<<"Star Power Up expired!"<<endl;
    }
};

int main(){
    // Create a basic Mario Character
    ICharacter* mario = new Mario();
    cout<<"Basic Mario Abilities: "<<mario->getAbilities()<<endl;

    // Decorator Mario with Height power up
    mario = new HeightPowerUp(mario);
    cout<<"Mario with Height Power Up Abilities: "<<mario->getAbilities()<<endl;

    // Decorator Mario with Gun power up
    mario = new GunPowerUp(mario);
    cout<<"Mario with Gun Power Up Abilities: "<<mario->getAbilities()<<endl;

    // Decorator Mario with Star power up
    mario = new StarPowerUp(mario);
    cout<<"Mario with Star Power Up Abilities: "<<mario->getAbilities()<<endl;

    // Clean up
    delete mario;
    return 0;
}