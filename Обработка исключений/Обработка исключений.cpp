#include <iostream>
using namespace std;

class Error
{

public:
	Error(){}
	~Error(){}
};
class InvalidArgument : public Error
{
	string text;
public:
	InvalidArgument(string s): text(s) {}
	~InvalidArgument(){}
	friend ostream &operator<<(ostream& os, const InvalidArgument& p)
	{
		os << p.text;
		return os;
	}
};

class Date
{
private:
	int day;
	int month;
	int year;
public:
	Date(int d, int m, int y) : day(d), month(m), year(y) {}
	Date() : day(1), month(1), year(2000) {}
	~Date() {}
	bool IsHiYear()
	{ 
		return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ;
	}
	void set_date(int d, int m, int y)
	{
		int maxDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
		if (y < 1)
			throw InvalidArgument("Год должен быть указан положительным числом\n");
		else
			year = y;
		if (IsHiYear()) maxDays[1] = 29;
		if (m < 1 || m > 12)
			throw InvalidArgument("Месяцы указываются в промежутке от 1 до 12\n");
		else
			month = m;
		if (d < 1 || d > maxDays[m - 1])
			throw InvalidArgument("Указанного дня нет в месяце\n");
		else
			day = d;
		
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
};


int main()
{
	system("chcp 1251");
	int number = 1;
	while (number > 0 && number <= 6)
	{
		system("cls");
		cout << "Выберите номер задания: ";
		cin >> number;
		cout << "\n";
		switch (number)
		{
		case 1:
		{
			try {
				Date data1;
				data1.set_date(29, 2, 2000);
				data1.print();
			}
			catch (InvalidArgument& e)
			{
				cout << "Ошибка: " << e << '\n';
			}
			break;
		}
		case 2:
		{
			
			break;
		}
		case 3:
		{
			
			break;
		}
		case 4:
		{
			
			break;
		}
		case 5:
		{
			
			break;
		}
		case 6:

			break;
		case 0:
			return 0;
		}
		cout << "\n";
		system("pause");
	}
}