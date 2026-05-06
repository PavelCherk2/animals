#include <iostream>
using namespace std;

class Herbivores abstract
{
public:
	virtual void EatGrass() abstract;
	virtual double GetWeight() abstract;
};

class Bison : public Herbivores
{
	double weight;
	bool Islive;
public:
	Bison(): weight(100), Islive(true) {}
	void EatGrass() override
	{
		weight += 10;
		cout << "Bison eat\n";
	}
	double GetWeight() override
	{
		return weight;
	}
};

class Wildebeest : public Herbivores
{
	double weight;
	bool Islive;
public:
	Wildebeest() : weight(80), Islive(true) {}
	void EatGrass() override
	{
		weight += 10;
		cout << "Wildebeest eat\n";
	}
	double GetWeight() override
	{
		return weight;
	}
};

class Carnivore abstract
{
public:
	virtual void Eat(Herbivores* animal) abstract;
};

class Lion : public Carnivore
{
	double power;
public:
	Lion() : power(100) {}
	void Eat(Herbivores* animal) override
	{
		if (animal->GetWeight() < power)
		{
			power += 10;
			cout << "Lion eat herbivore!" << endl;
			cout << "Herbovore weight: " << animal->GetWeight() << endl;
			cout << "Lion power: " << power << endl;
		}
		else
		{
			power -= 10;
			cout << "Lion doesnt eat herbivore!" << endl;
			cout << "Lion power: " << power << endl;
		}
	}
};

class Wolf : public Carnivore
{
	double power;
public:
	Wolf() : power(100) {}
	void Eat(Herbivores* animal) override
	{
		if (animal->GetWeight() < power)
		{
			power += 10;
			cout << "Wolf eat herbivore!" << endl;
			cout << "Herbovore weight: " << animal->GetWeight() << endl;
			cout << "Wolf power: " << power << endl;
		}
		else
		{
			power -= 10;
			cout << "Wolf doesnt eat herbivore!" << endl;
			cout << "Wolf power: " << power << endl;
		}
	}
};


class Continent abstract
{
public:
	virtual Herbivores* CreateHerbivore() abstract;
	virtual Carnivore* CreateCarnivore() abstract;
};

class Africa : public Continent
{
public:
	Herbivores* CreateHerbivore() override
	{
		return new Wildebeest();
	}
	Carnivore* CreateCarnivore() override
	{
		return new Lion();
	}
};

class NorthAmerica: public Continent
{
public:
	Herbivores* CreateHerbivore() override
	{
		return new Bison();
	}
	Carnivore* CreateCarnivore() override
	{
		return new Wolf();
	}
};

class Environment
{
	Herbivores* herbivore;
	Carnivore* carnivore;
public:
	Environment(Continent* factory)
	{
		herbivore = factory->CreateHerbivore();
		carnivore = factory->CreateCarnivore();
	}
	void EatGrass()
	{
		herbivore->EatGrass();
	}
	void Eat()
	{
		carnivore->Eat(herbivore);
	}
};

void main()
{
	Continent* continent = new Africa();
	Environment* environment = new Environment(continent);
	environment->EatGrass();
	environment->Eat();
	delete continent;
	delete environment;

	cout << endl;

	continent = new NorthAmerica();
	environment = new Environment(continent);
	environment->EatGrass();
	environment->Eat();
	delete continent;
	delete environment;
}
