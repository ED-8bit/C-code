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
		ofstream f(filename, ios::in | ios::out);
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
	void reverse()
	{
		string temp = readAll();
		for (size_t i = 0; i < temp.size() / 2; i++)
		{
			swap(temp[i], temp[temp.size() - 1 - i]);
		}
		ofstream f(filename, ios::out | ios::trunc);
		if (!f.is_open())
			throw runtime_error("Не удалось открыть файл для инвертирования содержимого");
		f << temp;
		writePos = f.tellp();
	}
	void onespace()
	{
		string temp = readAll();
		size_t s = temp.size();
		for (size_t i = 0; temp[i]; i++)
		{
			if (isspace(temp[i]) && isspace(temp[i + 1]))
			{
				for (size_t d = i + 1; d < temp.size() - 1; d++)
				{
					temp[d] = temp[d + 1];
				}
				i--;
				s--;
			}
		}
		temp.resize(s);
		ofstream f(filename, ios::out | ios::trunc);
		if (!f.is_open())
			throw runtime_error("Не удалось открыть файл для удаления лишних пробелов");
		f << temp;
		writePos = f.tellp();
	}


	friend ostream& operator<<(ostream& out, const txtFile& f)
	{
		cout << f.filename << ":\n" << f.readAll() << '\n';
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
	}
	catch (exception& e)
	{
		cerr << "Ошибка: " << e.what() << '\n';
		Sleep(pausetime);
	}
	cout << '\n';
	system("pause");
	system("cls");
	f1.clear();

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
	f2.clear();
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
	f3.clear();
	system("cls");
}


void task4(txtFile& f4) {
	try
	{
		string text("Hello world\nHave a nice day :)");
		f4 << text;
		f4.reverse();
		cout << f4;
	}
	catch (exception& e)
	{
		cerr << "Ошибка: " << e.what() << '\n';
		Sleep(pausetime);
	}
	system("pause");
	f4.clear();
	system("cls");
}


void task5(txtFile& f5) {
	try
	{
		string text("Hello     world\n   Have    a     nice day    :)");
		f5 << text;
		f5.onespace();
		cout << f5;
	}
	catch (exception& e)
	{
		cerr << "Ошибка: " << e.what() << '\n';
		Sleep(pausetime);
	}
	system("pause");
	f5.clear();
	system("cls");
}


class Date
{
private:
	int day;
	int month;
	int year;
public:
	Date(int d = 1, int m = 1, int y = 2000) { set_date(d, m, y); }
	~Date() {}
	bool IsHiYear()
	{
		return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
	}
	void set_date(int d, int m, int y)
	{
		if (y < 1)
			throw invalid_argument("Год должен быть указан положительным числом\n");
		if (m < 1 || m > 12)
			throw invalid_argument("Месяцы указываются в промежутке от 1 до 12\n");

		int maxDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		if (IsHiYear()) maxDays[1] = 29;
		if (d < 1 || d > maxDays[m - 1])
			throw invalid_argument("Указанного дня нет в месяце\n");

		day = d; month = m; year = y;
	}
	void print()
	{
		if (day > 9) cout << day;
		else cout << '0' << day;
		cout << '.';
		if (month > 9) cout << month;
		else cout << '0' << month;
		cout << '.';
		cout << year;
	}
	string getdate() const
	{
		string temp;
		if (day > 9) temp += to_string(day);
		else temp += ('0' + to_string(day));
		temp += '.';
		if (month > 9) temp += to_string(month);
		else temp += ('0' + to_string(month));
		temp += '.';
		temp += to_string(year);

		return temp;
	}

	friend ostream& operator<<(ostream& d, const Date& ob)
	{
		d << ob.getdate();
		return d;
	}
	friend istream& operator>>(istream& id, Date& ob)
	{
		int d, m, y;
		id >> d >> m >> y;
		id.ignore();
		ob.set_date(d, m, y);
		return id;
	}

	int getDay() const
	{
		return day;
	}
	int getMonth() const 
	{
		return month;
	}
	int getYear() const
	{
		return year;
	}
};
class Product
{
	int ID = -1;
	string Supllier = "";
	string Name = "";
	int Count = 0;
	int Price = 0;
	Date Reception = Date{1, 1, 2000};
	Date Expiration = Date{ 1,1,2000 };
public:
	Product(int i, string s, string n, int c, int p, Date r, Date e): ID(i), Supllier(s), Name(n), Count(c), Price(p), Reception(r), Expiration(e){}
	Product(){}
	~Product(){}

	friend ostream& operator<<(ostream& out, const Product& ob)
	{
		out << ob.ID << ';' << ob.Supllier << ';' << ob.Name << ';'
			<< ob.Count << ';' << ob.Price << ';';
		out << ob.Reception.getDay() << ' ' << ob.Reception.getMonth() << ' ' << ob.Reception.getYear() << ';';
		out << ob.Expiration.getDay() << ' ' << ob.Expiration.getMonth() << ' ' << ob.Expiration.getYear() << ";\n";
		return out;
	}
	friend istream& operator>>(istream& in, Product& ob)
	{
		char trashcan;
		int d, m, y;
		in >> ob.ID >> trashcan;
		getline(in, ob.Supllier, ';');
		getline(in, ob.Name, ';');
		in >> ob.Count >> trashcan >> ob.Price >> trashcan;
		in >> d >> m >> y >> trashcan;
		ob.Reception.set_date(d, m, y);
		in >> d >> m >> y >> trashcan;
		ob.Expiration.set_date(d, m, y);
		return in;
	}

};

void task6(txtFile& f6) {
	try
	{
		Product prod1(9, "Веселый молочник", "Бидон молока", 50, 500, Date{ 15, 12, 2026 }, Date{ 31, 12, 2045 });
		Product prod2(10, "Веселый молочник", "Ящик сметаны", 25, 100, Date{ 15, 12, 2026 }, Date{ 31, 12, 2045 });
		Product prod3(9, "Простоквашино", "Ящик йогуртов", 100, 150, Date{ 15, 12, 2026 }, Date{ 31, 12, 2045 });
		Product prod4;
		Product prod5;
		Product prod6;
		f6 << prod1 << prod2 << prod3;
		cout << f6;
		cout << '\n';
		f6 >> prod4 >> prod5 >> prod6;
		cout << prod4 << prod5 << prod6;
	}
	catch (exception& e)
	{
		cerr << "Ошибка: " << e.what() << '\n';
		Sleep(pausetime);
	}
	system("pause");
	f6.clear();
	system("cls");
}


void task7(txtFile& f7) {

}


void task8(txtFile& f8) {

}


void task9(txtFile& f9) {

}