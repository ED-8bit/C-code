#include <iostream>
#include <string>
#include <stdexcept>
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
	Media* playlist[10];
	for (Media*& m : playlist)
	{
		m = CreateContent();
	}
	for (Media* m : playlist)
	{
		m->Play();
		//if (dynamic_cast<AudioTrack*>(m))
		//{
		//	m->PrintInfo();
		//	cout << '\n';
		//}	
	}


	system("pause");
	for (Media* m : playlist)
	{
		delete m;
	}
}


void task3() {

}
void task4() {

}
void task5() {

}