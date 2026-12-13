#include <iostream>
#include <iomanip>
#include <sstream>
#include <Windows.h>
#include <stdexcept>
#include <fstream>
#include <filesystem>
#include <memory>
#include <cmath>
using namespace std;

//class dot3D
//{
//private:
//	int x, y, z;
//public:
//	dot3D(int a = 0, int b = 0, int c = 0): x(a), y(b), z(c){}
//	~dot3D(){}
//
//	friend ostream& operator<<(ostream& stream, dot3D& dot);
//	friend istream& operator>>(istream& stream, dot3D& dot);
//};
//ostream& operator<<(ostream& stream, dot3D& dot)
//{
//	stream << "( " << dot.x << ", ";
//	stream << dot.y << ", ";
//	stream << dot.z << " )\n";
//	return stream;
//}
//istream& operator>>(istream& stream, dot3D& dot)
//{
//	cout << "( ";
//	stream >> dot.x >> dot.y >> dot.z;
//	cout << " )\n";
//	return stream;
//}
//ostream& setup(ostream& stream)
//{
//	stream.setf(ios::left);
//	stream << setw(5) << setfill('$');
//	return stream;
//}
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
const int pausetime = 1000;
class txtFile
{
	string filename;
	streampos readPos = 0;
	streampos writePos = 0;

	void checkExists() const
	{
		if (!filesystem::exists(filename))
			throw runtime_error("Файл был удален вне объекта");
	}
public:
	txtFile(string n) : filename(n + ".txt")
	{
		if (filesystem::exists(filename))
			throw invalid_argument("Файл уже существует");
		else
		{
			ofstream f(filename);
			if (!f.is_open())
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
		if (filesystem::remove(filename))
			cout << "Файл " << filename << " удалён\n";
		else
			throw invalid_argument("Файл был удален или недоступен");
	}

	template <typename T> //Запись
	txtFile& operator<<(const T& value)
	{
		checkExists();
		ofstream f(filename, ios::app);
		if (!f.is_open())
			throw runtime_error("Не удалось открыть файл для записи");
		f.seekp(writePos);
		f << value;
		writePos = f.tellp();
		return *this;
	}
	template <typename T> //Чтение 
	txtFile& operator>>(T& value)
	{
		checkExists();
		ifstream f(filename);
		if (!f.is_open())
			throw runtime_error("Не удалось открыть файл для чтения");

		f.seekg(readPos);
		if (!(f >> value))
			throw runtime_error("Не удалось прочитать данные");
		if (f.eof())
		{
			f.clear();
			f.seekg(0, ios::end);
		}
		readPos = f.tellg();
		return *this;
	}
	void rewind_g() { readPos = 0;}
	void rewind_p() { writePos = 0; }
	void rewind() { rewind_g(); rewind_p(); }
	void clear()
	{
		checkExists();
		ofstream f(filename, ios::trunc);
		if (!f.is_open())
			throw runtime_error("Не удалось очистить файл");
		rewind();
	}
	string readAll() const
	{
		checkExists();
		ifstream f(filename);
		if (!f.is_open())
			throw runtime_error("Не удалось открыть файл для чтения");
		return string(istreambuf_iterator<char>(f), istreambuf_iterator<char>());
	}

	friend ostream& operator<<(ostream& out, const txtFile& f)
	{
		cout << f.readAll() << '\n';
		return out;
	}
};

void task1(txtFile& f1);
void task2(txtFile& f2);
void task3(txtFile& f3);
void task4(txtFile& f4);
void task5(txtFile& f5);
void task6(txtFile& f6);
void task7(txtFile& f7);
void task8(txtFile& f8);
void task9(txtFile& f9);
int main()
{
	system("chcp 1251");
	system("cls");
	txtFile f("Tasks");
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
				task1(f);
				break;
			}
			case 2:
			{
				task2(f);
				break;
			}
			case 3:
			{
				task3(f);
				break;
			}
			case 4:
			{
				task4(f);
				break;
			}
			case 5:
			{
				task5(f);
				break;
			}
			case 6:
			{
				task6(f);
				break;
			}
			case 7:
			{
				task7(f);
				break;
			}
			case 8:
			{
				task8(f);
				break;
			}
			case 9:
			{
				task9(f);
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


class inum
{
private:
	double real;
	double im;
	double r;
	double phi;
public:
	enum inum_type
	{
		alg, tri
	};
	inum(double a = 0, double b = 0) : real(a), im(b)
	{
		r = sqrt(real * real + im * im);
		phi = atan(im / real);
		if (im / real > 0 && im < 0)
			phi += 3.14;
		if (im / real < 0 && im > 0)
			phi += 3.14;
	}
	double getRE() const { return real; }
	double getIM() const { return im; }
	void setRE(double NewREAL) { real = NewREAL; }
	void setIM(double NewIM) { im = NewIM; }

	void PrintInum(inum_type a = alg)
	{
		if (a == alg)
		{
			cout << real;
			if (im >= 0.0)
				cout << "+" << im << "i";
			else if (im < 0.0)
				cout << im << "i";
		}
		else if (a == tri)
		{
			cout << r << "cos(" << phi << ")+i*sin(" << phi << ")";
		}
	}
	inum operator+(inum& other)
	{
		return { real + other.real, im + other.im };
	}
	inum operator-(inum& other)
	{
		return { real - other.real, im - other.im };
	}
	inum operator*(inum& other)
	{
		return { real * other.real - im * other.im, real * other.im + other.real * im };
	}
	inum operator/(inum& other)
	{
		return { (real * other.real + im * other.im) / (other.real * other.real + other.im * other.im),(im * other.real - real * other.im) / (other.real * other.real + other.im * other.im) };
	}
	double Module() {
		return (sqrt(pow(real, 2) + pow(im, 2)));
	}
	~inum() {}
};
void task1(txtFile& f1) {
	try
	{
		srand(time(0));
		vector<inum> Inums;
		int Ncount = (rand() % 10) + 3;
		// Запись
		for (int i = 0; i < Ncount; i++)
		{
			f1 << rand() % 15 << ' ';
		}
		// Чтение с проверкой
		while(true)
		{
			int a, b;
			try
			{
				f1 >> a;
			}
			catch (runtime_error& e)
			{
				cout << "Файл обработан\n";
				Sleep(pausetime);
				break;
			}
			try
			{
				f1 >> b;
			}
			catch (runtime_error& e)
			{
				cout << "Файл обработан. Внутри есть лишнее число, не вошедшее в результат: " << a << '\n';
				Sleep(pausetime);
				break;
			}
			Inums.push_back(inum{ static_cast<double>(a) , static_cast<double>(b) });
		}
		// Обработка вывода из файла
		for (inum inum : Inums)
		{
			inum.PrintInum(inum::alg); cout << " | Модуль: " << inum.Module();
			cout << '\n';
		}
		cout << '\n';
		system("pause");
		system("cls");
		f1.clear();
	}
	catch (exception& e)
	{
		cerr << "Ошибка: " << e.what() << '\n';
		Sleep(pausetime);
	}
	

}


class NameAndAddress
{
	string name;
	string address;
public:
	NameAndAddress(string n = "", string a = "") : name(n), address(a) {}
	~NameAndAddress(){}
	friend ostream& operator<<(ostream& f, NameAndAddress& ob)
	{
		f << "Имя: " << ob.name << " Адрес: " << ob.address << '\n';
		return f;
	}
	friend istream& operator>>(istream& f, NameAndAddress& ob)
	{
		cout << "Введите имя: ";
		getline(f, ob.name);
		cout << "Введите адрес: ";
		getline(f, ob.address);
		return f;
	}

};
void task2(txtFile& f2) {
	NameAndAddress a;
	cin >> a;
	cout << a;

	system("pause");
	system("cls");
}


class FormatSettings
{
	int wid;
	int precis;
	char fillchar;
public:
	FormatSettings(int w = 20, int p = 6, char f = ' ') : wid(w), precis(p), fillchar(f) {}
	~FormatSettings(){}
	void setWidth(int w)
	{
		wid = w;
	}
	void setPrecision(int p)
	{
		precis = p;
	}
	void setFillChar(char c)
	{
		fillchar = c;
	}

	int getWidth()
	{
		return wid;
	}
	int getPrecision()
	{
		return precis;
	}
	char getFillChar()
	{
		return fillchar;
	}

	friend ostream& operator<<(ostream& stream, FormatSettings& fs)
	{
		stream.width(fs.wid); stream.precision(fs.precis); stream.fill(fs.fillchar);
		return stream;
	}

};
void task3(txtFile& f3) {
	FormatSettings fs(10, 4, '#');
	cout << fs << 42.4534554 << '\n';

	system("pause");
	system("cls");
}


void task4(txtFile& f4) {

}


void task5(txtFile& f5) {

}


void task6(txtFile& f6) {

}


void task7(txtFile& f7) {

}


void task8(txtFile& f8) {

}


void task9(txtFile& f9) {

}