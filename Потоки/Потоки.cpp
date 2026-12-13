#include <iostream>
#include <iomanip>
#include <sstream>
#include <Windows.h>
#include <stdexcept>
#include <fstream>
#include <filesystem>
#include <memory>
using namespace std;

const int pausetime = 1000;

class dot3D
{
private:
	int x, y, z;
public:
	dot3D(int a = 0, int b = 0, int c = 0): x(a), y(b), z(c){}
	~dot3D(){}

	friend ostream& operator<<(ostream& stream, dot3D& dot);
	friend istream& operator>>(istream& stream, dot3D& dot);
};
ostream& operator<<(ostream& stream, dot3D& dot)
{
	stream << "( " << dot.x << ", ";
	stream << dot.y << ", ";
	stream << dot.z << " )\n";
	return stream;
}
istream& operator>>(istream& stream, dot3D& dot)
{
	cout << "( ";
	stream >> dot.x >> dot.y >> dot.z;
	cout << " )\n";
	return stream;
}
ostream& setup(ostream& stream)
{
	stream.setf(ios::left);
	stream << setw(5) << setfill('$');
	return stream;
}
//int main()
//{
//    system("chcp 1251");
//	
//	dot3D a, b;
//	cin >> a >> b;
//	ostringstream oss;
//	istringstream iss; // прием строки
//	oss << a << b;
//	string result = oss.str();
//	cout << result;
//	return 0;
//}

void task1();
void task2();
void task3();
void task4();
void task5();
void task6();
void task7();
void task8();
void task9();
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
			case 6:
			{
				task6();
				break;
			}
			case 7:
			{
				task7();
				break;
			}
			case 8:
			{
				task8();
				break;
			}
			case 9:
			{
				task9();
				break;
			}
			default:
			{
				throw invalid_argument("Задания с таким номером нет");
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

class txtFile
{
	string filename;
	unique_ptr<fstream> filestream;
public:
	txtFile(string n) : filename(n+".txt")
	{
		if (filesystem::exists(filename))
			throw invalid_argument("Файл уже существует");
		else
		{
			filestream = make_unique<fstream>(filename, ios::in | ios::out | ios::trunc);
			if (!filestream->is_open())
				throw runtime_error("Не удалось создать файл");
			else
			{
				cout << "Файл " << filename << " создан\n";
			}
		}
		
	}
	txtFile(const txtFile&) = delete;
	txtFile& operator=(const txtFile&) = delete;
	~txtFile() noexcept(false)
	{
		if (filestream && filestream->is_open())
			filestream->close();

		if (filesystem::remove(filename))
			cout << "Файл " << filename << " удалён\n";
		else
			throw invalid_argument("Файл был удален или недоступен");
	}
	
	template <typename T>
	txtFile& operator<<(const T& value) { *filestream << value; return *this; }

	template <typename T>
	txtFile& operator>>(T& value) { *filestream >> value; return *this; }
};

void task1() {
	try
	{
		txtFile a("textfile");
		a << "Привет " << 42 << '\n';
		a << flush;
		system("pause");
		system("cls");
	}
	catch (exception& e)
	{
		cerr << "Ошибка: " << e.what() << '\n';
		Sleep(pausetime);
	}
	

}


void task2() {

}


void task3() {

}


void task4() {

}


void task5() {

}


void task6() {

}


void task7() {

}


void task8() {

}


void task9() {

}