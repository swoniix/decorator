#include <iostream>
#include <string>

using namespace std;

class IHero
{
public:
  virtual ~IHero() = default;
  virtual string GetName() const = 0;
  virtual int GetAttack() const = 0;
  virtual int Move() const = 0;
  virtual int GetHealth() const = 0;
  virtual int GetDefense() const = 0;
};

class Human : public IHero
{
public:
  string GetName() const override
  {
    return "Human";
  }
  int GetAttack() const override
  {
    return 20;
  }
  int Move() const override
  {
    return 20;
  }
  int GetHealth() const override
  {
    return 150;
  }
  int GetDefense() const override
  {
    return 0;
  }
};

class Elf : public IHero
{
public:
  string GetName() const override
  {
    return "Elf";
  }
  int GetAttack() const override
  {
    return 15;
  }
  int Move() const override
  {
    return 30;
  }
  int GetHealth() const override
  {
    return 100;
  }
  int GetDefense() const override
  {
    return 0;
  }
};

class Decorator : public IHero
{
protected:
  IHero *m_hero;

public:
  Decorator(IHero *hero) : m_hero(hero) {}
  virtual ~Decorator()
  {
    delete m_hero;
  }

  string GetName() const override
  {
    return m_hero->GetName();
  }
  int GetAttack() const override
  {
    return m_hero->GetAttack();
  }
  int Move() const override
  {
    return m_hero->Move();
  }
  int GetHealth() const override
  {
    return m_hero->GetHealth();
  }
  int GetDefense() const override
  {
    return m_hero->GetDefense();
  }
};

class HumanWarrior : public Decorator
{
public:
  HumanWarrior(IHero *hero) : Decorator(hero) {}
  string GetName() const override
  {
    return Decorator::GetName() + " -> Warrior";
  }
  int GetAttack() const override
  {
    return Decorator::GetAttack() + 20;
  }
  int Move() const override
  {
    return Decorator::Move() + 10;
  }
  int GetHealth() const override
  {
    return Decorator::GetHealth() + 50;
  }
  int GetDefense() const override
  {
    return Decorator::GetDefense() + 20;
  }
};

class Swordsman : public Decorator
{
public:
  Swordsman(IHero *hero) : Decorator(hero) {}
  string GetName() const override
  {
    return Decorator::GetName() + " -> Spear carrier";
  }
  int GetAttack() const override
  {
    return Decorator::GetAttack() + 40;
  }
  int Move() const override
  {
    return Decorator::Move() - 10;
  }
  int GetHealth() const override
  {
    return Decorator::GetHealth() + 50;
  }
  int GetDefense() const override
  {
    return Decorator::GetDefense() + 40;
  }
};

class Archer : public Decorator
{
public:
  Archer(IHero *hero) : Decorator(hero) {}
  string GetName() const override
  {
    return Decorator::GetName() + " -> Archer";
  }
  int GetAttack() const override
  {
    return Decorator::GetAttack() + 20;
  }
  int Move() const override
  {
    return Decorator::Move() + 20;
  }
  int GetHealth() const override
  {
    return Decorator::GetHealth() + 50;
  }
  int GetDefense() const override
  {
    return Decorator::GetDefense() + 10;
  }
};

class Rider : public Decorator
{
public:
  Rider(IHero *hero) : Decorator(hero) {}
  string GetName() const override
  {
    return Decorator::GetName() + " -> Rider";
  }
  int GetAttack() const override
  {
    return Decorator::GetAttack() - 10;
  }
  int Move() const override
  {
    return Decorator::Move() + 40;
  }
  int GetHealth() const override
  {
    return Decorator::GetHealth() + 200;
  }
  int GetDefense() const override
  {
    return Decorator::GetDefense() + 100;
  }
};

void PrintStats(IHero *hero)
{
  cout << "Name: " << hero->GetName() << endl;
  cout << "ATK: " << hero->GetAttack() << " | SPEED: " << hero->Move()
       << " | HP: " << hero->GetHealth() << " | DEF: " << hero->GetDefense() << endl;
  cout << "----------------------------" << endl;
}

int main()
{
  IHero *myHero = new Human();
  PrintStats(myHero);
  myHero = new HumanWarrior(myHero);
  PrintStats(myHero);
  myHero = new Archer(myHero);
  PrintStats(myHero);
  delete myHero;
}