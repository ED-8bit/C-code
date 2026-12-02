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

enum Color
{
	none, black, white
};
struct ChessPoint{
	char X;
	size_t Y;

	ChessPoint(char x = 'A', size_t y = 1): X(toupper(x)), Y(y){}
};
struct Point {
	size_t X;
	size_t Y;

	Point(size_t x = 0, size_t y = 0) : X(x), Y(y) {}
};

class Figure
{
	ChessBoard &board;
	Color team;
	ChessPoint point;
public:
	Figure(ChessBoard &b, Color t, ChessPoint p): board(b), team(t), point(p) {}
	~Figure(){}
	Color getColor() {
		return team;
	}
	virtual void move() = 0;

};
class King : public Figure
{
public:
	King(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	~King() {}
	void move() override
	{

	}


};
class Queen : public Figure
{
public:
	Queen(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	~Queen() {}
	void move() override
	{

	}


};
class Elefant : public Figure
{
public:
	Elefant(ChessBoard &b, Color t, ChessPoint p): Figure(b, t, p){}
	~Elefant(){}
	void move() override
	{

	}


};
class Knight : public Figure
{
public:
	Knight(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	~Knight() {}
	void move() override
	{

	}


};
class Tower : public Figure
{
public:
	Tower(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	~Tower() {}
	void move() override
	{

	}


};
class Pawn : public Figure
{
public:
	Pawn(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	~Pawn() {}
	void move() override
	{

	}


};

class ChessBoard
{
	unique_ptr<Figure> Grid[8][8];
	//  - # - # - # - #
	//  # - # - # - # -
	//  - # - # - # - #
	//  # - # - # - # -
	//  - # - # - # - #
	//  # - # - # - # -
	//  - # - # - # - #
	//  # - # - # - # -
	Point coord(ChessPoint chesspoint)
	{
		Point res;
		res.X = chesspoint.X - 65;
		res.Y = 8 - chesspoint.Y;
		return res;
	}
	Color FigureOnCell(ChessPoint point) {
		Point dot = coord(point);
		Color fig = Grid[dot.X][dot.Y].get()->getColor();
		if (fig == NULL)
			return none;
		return fig;
	}
	Color CellColor(ChessPoint point)
	{
		Point dot = coord(point);
		if (dot.X % 2 != 0 && dot.Y % 2 != 0)
			return black;
		else
			return white;
	}
public:
	ChessBoard()
	{
		GridInit();
	}
	~ChessBoard(){}
	void GridInit() {
		Grid[2][0] = make_unique<Elefant>(this, black, ChessPoint{ 8, 'C' });
		Grid[5][0] = make_unique<Elefant>(this, black, ChessPoint{ 8,'F' });
		Grid[2][7] = make_unique<Elefant>(this, white, ChessPoint{ 1,'C' });
		Grid[5][7] = make_unique<Elefant>(this, white, ChessPoint{ 1,'F' });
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
				int d, m, y;
				cin >> d >> m >> y;
				data1.set_date(d, m, y);
				system("cls");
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