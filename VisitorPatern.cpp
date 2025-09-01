#include <iostream>
#include <string>
#include <vector>
using namespace std;

class IVisitor;

class Animal {
public:
    Animal(const string& name) : m_name(name) {}
    virtual void accept(IVisitor& visitor) {
        visitor.visit(*this);
    }
    virtual string makeNoise(){
        return "Making unknown noice";
    }

    string getName() const {return m_name;}

private:
    string m_name;
};

class IVisitor {
public:  
    virtual void visit(Animal& animal) {
        cout << animal.getName() << " says: " << animal.makeNoise() << endl;
    }
};

class Cat : public Animal {
public:
    Cat(const string& name) : Animal(name) {}
    void accept(IVisitor & visitor) override {
        visitor.visit(*this);
    }

    string makeNoise() override {
        return "Meow";
    }
};

class Dog : public Animal {
public:
    Dog(const string& name) : Animal(name) {}
    void accept(IVisitor & visitor) override {
        visitor.visit(*this);
    }

    string makeNoise() override {
        return "Woof";
    }
};

class YellowVisitor : public IVisitor {
public:
    void visit(Animal& animal) override {
        cout << "\033[33m" << animal.getName() << " says: " << animal.makeNoise() << "\033[0m" << endl;
    }
};

class BlueVisitor : public IVisitor {
public:
    void visit(Animal& animal) override {
        cout << "\033[34m" << animal.getName() << " says: " << animal.makeNoise() << "\033[0m" << endl;
    }
};



int main (){
    vector<Animal*> animals;
    
    animals.push_back(new Cat("Whiskers"));
    animals.push_back(new Dog("Buddy"));
    animals.push_back(new Animal("Generic Animal"));
    animals.push_back(new Cat("Fluffy"));
    animals.push_back(new Dog("Rex"));
    animals.push_back(new Animal("Mystery Creature"));
    
    cout << "Yellow Visitor Output" << endl;
    YellowVisitor yellowVisitor;
    for (Animal* animal : animals) {
        animal->accept(yellowVisitor);
    }
    
    cout << endl;
    
    cout << "Blue Visitor Output" << endl;
    BlueVisitor blueVisitor;
    for (Animal* animal : animals) {
        animal->accept(blueVisitor);
    }


    return 0;
}