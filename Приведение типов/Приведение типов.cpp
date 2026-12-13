#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstdint>
#include <Windows.h>
using namespace std;

const int pausetime = 1000;

void task1();
void task2();
void task3();
void task4();
void task5();
int main()
{
	system("chcp 1251");
	system("cls");
	srand(time(0));
	int num = 1;
	while (num)
	{
		system("cls");
		string s;
		cout << "Введите номер задания: ";
		getline(cin, s);
		try
		{
			num = stoi(s);
			switch (num)
			{
			case 0:
			{
				break;
			}
			case 1:
			{
				task1();
				break;
			}
			case 2:
			{
				task2();
				break;
			}
			case 3:
			{
				task3();
				break;
			}
			case 4:
			{
				task4();
				break;
			}
			case 5:
			{
				task5();
				break;
			}
			default:
			{
				cout << "Задания с таким номером нет\n";
				Sleep(pausetime);
				break;
			}
			}
		}
		catch (invalid_argument& e)
		{
			cout << "Ошибка ввода: (" << e.what() << ")\n";
			Sleep(pausetime);
		}
		

	}
	return 0;
}

class Enemy
{
	string name;
	int HP;
public:
	Enemy(string n, int h): name(n), HP(h){}
	virtual~Enemy(){}
	virtual int GetDamage() = 0;
};
class Goblin : public Enemy
{
public:
	Goblin(string n = "Goblin", int h = 10) : Enemy(n, h) {}
	~Goblin(){}
	int GetDamage() {
		return 5;
	}
};
class Skeleton : public Enemy
{
public:
	Skeleton(string n = "Skeleton", int h = 5) : Enemy(n, h) {}
	~Skeleton() {}
	int GetDamage() {
		return 3;
	}
};
class Dragon : public Enemy
{
public:
	Dragon(string n = "Dragon", int h = 100) : Enemy(n, h) {}
	~Dragon() {}
	int GetDamage() {
		return 8;
	}
};
Enemy* SpawnEnemy()
{
	int en = rand() % 10;
	switch (en)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
		return dynamic_cast<Enemy*>(new Goblin);
		break;
	case 6:
	case 7:
	case 8:
		return dynamic_cast<Enemy*>(new Skeleton);
		break;
	case 9:
		return dynamic_cast<Enemy*>(new Dragon);
	default:
		return nullptr;
	}
}
void task1() {
	cout << "** Фабрика врагов **\n\n";
	int Goblins = 0, Skeletons = 0, Dragons = 0;
	Enemy* arr[10];
	for (Enemy *&a: arr)
	{
		a = SpawnEnemy();
		if (typeid(*a).name() == typeid(Goblin).name())
			Goblins++;
		else if (typeid(*a).name() == typeid(Skeleton).name())
			Skeletons++;
		else if (typeid(*a).name() == typeid(Dragon).name())
			Dragons++;
	}

	cout << "Гоблины: " << Goblins << " Скелеты: " << Skeletons << " Драконы: " << Dragons << '\n';

	system("pause");
	for (Enemy* a : arr)
	{
		delete a;
	}
}


class Media
{
protected:
	string title;
	int durationSec;
public:
	Media(const string& title, int durationSec)
		: title(title), durationSec(durationSec) {
	}
	virtual ~Media() {}
	virtual void Play() = 0;
	void PrintInfo()
	{
		cout << title << ", " << durationSec << " сек \n";
	}
};
class AudioTrack : public Media
{
protected:
	string artist;

public:
	AudioTrack(const string& title, int durationSec, const string& artist)
		: Media(title, durationSec), artist(artist) {
	}
	void Play() override
	{
		cout << "Играет трек исполнителя " << artist << " | "; PrintInfo();
	}
};
class VideoClip : public Media
{
protected:
	string resolution;
public:
	VideoClip(const string& title, int durationSec, const string& resolution)
		: Media(title, durationSec), resolution(resolution) {
	}
	void Play() override
	{
		cout << "Воспроизводится " << resolution << " видео "; PrintInfo();
	}
};
Media* CreateContent() {
	int md = rand() % 2;
	switch (md)
	{
	case 0:
		return dynamic_cast<Media*>(new AudioTrack("Audiotrack", rand() % 255, "Unknown"));
	case 1:
		return dynamic_cast<Media*>(new VideoClip("Videoclip", rand() % 255, "1920x1080"));
	default:
		return nullptr;
	}
}
void task2() {
	cout << "** Плейлист **\n\n";
	Media* playlist[10];
	for (Media*& m : playlist)
	{
		m = CreateContent();
	}
	for (Media* m : playlist)
	{
		//m->Play();
		if (dynamic_cast<AudioTrack*>(m))
		{
			m->PrintInfo();
			cout << '\n';
		}	
	}


	system("pause");
	for (Media* m : playlist)
	{
		delete m;
	}
}


class Employee
{
protected:
	string name;
public:
	Employee(const string& name) : name(name) {}
	virtual ~Employee() {}
	virtual double CalculateSalary() = 0;
	virtual void printInfo() = 0;
};
class Manager : public Employee
{
protected:
	double salary;
	double bonus;
public:
	Manager(const string& name, double salary, double bonus)
		: Employee(name), salary(salary), bonus(bonus) {
	}
	double CalculateSalary() override
	{
		return salary + bonus;
	}
	void printInfo() override
	{
		cout << "| Manager: " << name << " | Salary: " << salary << " | Bonus: " << bonus << " | TotalSalary: " << CalculateSalary() << " |";
	}
};
class Worker : public Employee
{
protected:
	double hourlyRate;
	double hours;
public:
	Worker(const string& name, double hourlyRate, double hours)
		: Employee(name), hourlyRate(hourlyRate), hours(hours) {
	}
	double CalculateSalary() override
	{
		return hourlyRate * hours;
	}
	void printInfo() override
	{
		cout << "| Worker: " << name << " | HourlyRate: " << hourlyRate << " | Hours: " << hours << " | TotalSalary: " << CalculateSalary() << " |";
	}
};
Employee* HireEmployee()
{
	int emp = rand() % 6;
	switch (emp)
	{
	case 0:
	case 1:
	case 2:
	case 3:
		return dynamic_cast<Employee*>(new Manager("Effectiency Manager", rand()*20.4, rand() % 700 * 100));
	case 4:
		return dynamic_cast<Employee*>(new Worker("Worker", rand() % 500, rand() % 200));
	case 5:
		return dynamic_cast<Employee*>(new Worker("Worker", rand() % 200, rand() % 500));
	default:
		return nullptr;
	}
}
void task3() {
	cout << "** Корпорация **\n\n";
	Employee* staff[20];
	vector<Manager*> managers;
	vector<Worker*> workers;
	for (Employee *&emp : staff)
	{
		emp = HireEmployee();
		if (dynamic_cast<Manager*>(emp))
		{
			managers.push_back(dynamic_cast<Manager*>(emp));
		}
		else if (dynamic_cast<Worker*>(emp))
		{
			workers.push_back(dynamic_cast<Worker*>(emp));
		}
	}
	for (Worker* w : workers)
	{
		w->printInfo();
		cout << '\n';
	}
	for (Manager* m : managers)
	{
		m->printInfo();
		cout << '\n';
	}

	system("pause");
	for (Employee* emp : staff)
	{
		delete emp;
	}
	system("cls");
}


void LegacyUpper(char* s)
{
	for (int i = 0; s[i]; i++)
		s[i] = toupper(s[i]);
}
void task4() {
	cout << "** const_cast **\n\n";
	char realBuffer[6] = {'H', 'e', 'l', 'l', 'o', '\0'};
	const char* readOnlyView = realBuffer;
	LegacyUpper(const_cast<char*>(readOnlyView));
	cout << readOnlyView << '\n';

	system("pause");
	system("cls");
}


double SafeAverage(int arr[], int size)
{
	int sum = 0;
	for (int i = 0; i < size; i++)
	{
		sum += arr[i];
	}
	return sum / static_cast<double>(size);
}
intptr_t GetAddressAsNumber(const void* p)
{
	return reinterpret_cast<intptr_t>(p);
}
void task5() {
	cout << "** reinterpret_cast **\n\n";
	int arr[10] = {4, 6, 2, 7, 3, 8, 1, 5, 9, 0};
	double average = SafeAverage(arr, 10);
	cout <<  average << '\n';
	cout << GetAddressAsNumber(&average) << '\n';

	//int example = 4;
	//reinterpret_cast<double>(example);
	
	system("pause");
	system("cls");
}