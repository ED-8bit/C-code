#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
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
	none, black, white, pink, yellow, red, green, blue
}; 
struct Point;   
struct ChessPoint {
	char X;
	int Y;   

	ChessPoint(char x = 'A', int y = 1) : X(toupper(x)), Y(y) {}
	ChessPoint(Point point);   

	bool operator==(const ChessPoint& other) const
	{
		return X == other.X && Y == other.Y;
	}
};
struct Point {
	int X;
	int Y;

	Point(int x = 0, int y = 0) : X(x), Y(y) {}
	Point(ChessPoint chesspoint);   

	bool operator==(const Point& other) const
	{
		return X == other.X && Y == other.Y;
	}
};
Point coord(ChessPoint chesspoint)
{
	Point res;
	res.X = chesspoint.X - 'A';   
	res.Y = 8 - chesspoint.Y;     
	return res;
}
ChessPoint coord(Point point)
{
	ChessPoint res;
	res.X = point.X + 'A';
	res.Y = 8 - point.Y;          
	return res;
}
ChessPoint::ChessPoint(Point point) { *this = coord(point); }
Point::Point(ChessPoint chesspoint) { *this = coord(chesspoint); }
bool onBoardPoint(ChessPoint point) {
	Point dot(point);
	return !(dot.X < 0 || dot.Y < 0 || dot.X >= 8 || dot.Y >= 8);
}
class ChessBoard;   
class Figure
{
protected:
	ChessBoard& board;
	Color team;
	ChessPoint point;
public:
	Figure(ChessBoard& b, Color t, ChessPoint p) : board(b), team(t), point(p) {}
	virtual ~Figure() {}
	Color getColor() { return team; }
	virtual char symbol() { return '?'; }   
	virtual void move(ChessPoint chesspoint) = 0;
};
class King : public Figure
{
public:
	King(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	void move(ChessPoint) override { throw "Ход этой фигуры не реализован"; }
	char symbol() override { return team == white ? 'K' : 'k'; }
};
class Queen : public Figure
{
public:
	Queen(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	void move(ChessPoint) override { throw "Ход этой фигуры не реализован"; }
};
class Knight : public Figure
{
public:
	Knight(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	void move(ChessPoint) override { throw "Ход этой фигуры не реализован"; }
};
class Tower : public Figure
{
public:
	Tower(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	void move(ChessPoint) override { throw "Ход этой фигуры не реализован"; }
};
class Pawn : public Figure
{
public:
	Pawn(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	void move(ChessPoint) override { throw "Ход этой фигуры не реализован"; }
	char symbol() override { return team == white ? 'P' : 'p'; }
};
class Bishop : public Figure   
{
public:
	Bishop(ChessBoard& b, Color t, ChessPoint p) : Figure(b, t, p) {}
	char symbol() override { return team == white ? 'B' : 'b'; }
	void move(ChessPoint destination) override;   
};

class ChessBoard
{
protected:
	unique_ptr<Figure> Grid[8][8];   
	void CheckBishops()
	{
		bool seen[3][2] = {};  
		for (int x = 0; x < 8; x++)
			for (int y = 0; y < 8; y++)
			{
				if (!Grid[x][y]) continue;
				if (typeid(*Grid[x][y]) != typeid(Bishop)) continue;
				int team = Grid[x][y]->getColor();
				int cell = CellColor(ChessPoint(Point(x, y))) == white ? 0 : 1;
				if (seen[team][cell])
					throw "Два слона одной команды стоят на клетках одного цвета";
				seen[team][cell] = true;
			}
	}
public:

	Color FigureOnCell(ChessPoint point) {
		Point dot(point);
		if (Grid[dot.X][dot.Y])
			return Grid[dot.X][dot.Y]->getColor();
		return none;
	}
	Color CellColor(ChessPoint point)
	{
		Point dot(point);
		return (dot.X + dot.Y) % 2 == 0 ? white : black;
	}

	ChessBoard(ChessPoint whiteBishop2 = ChessPoint('F', 1))
	{
		GridInit(whiteBishop2);
		CheckBishops();   
	}
	void GridInit(ChessPoint whiteBishop2) {
		Grid[2][0] = make_unique<Bishop>(*this, black, ChessPoint('C', 8));
		Grid[5][0] = make_unique<Bishop>(*this, black, ChessPoint('F', 8));
		Grid[2][7] = make_unique<Bishop>(*this, white, ChessPoint('C', 1));
		Grid[3][7] = make_unique<King>(*this, white, ChessPoint('D', 1));
		Grid[3][4] = make_unique<Pawn>(*this, black, ChessPoint('D', 4));
		Point p(whiteBishop2);
		Grid[p.X][p.Y] = make_unique<Bishop>(*this, white, whiteBishop2);
	}
	void step(string from, string to)
	{
		if (from.size() != 2 || to.size() != 2)
			throw "Клетка должна быть записана как буква и цифра";
		ChessPoint a(from[0], from[1] - '0');   
		ChessPoint b(to[0], to[1] - '0');
		if (!onBoardPoint(a)) throw "Исходной клетки нет на доске";
		if (!onBoardPoint(b)) throw "Клетки назначения нет на доске";

		Point pa(a), pb(b);
		if (!Grid[pa.X][pa.Y]) throw "В исходной клетке нет фигуры";

		Grid[pa.X][pa.Y]->move(b);  

		Grid[pb.X][pb.Y] = std::move(Grid[pa.X][pa.Y]);
	}
	void print()
	{
		for (int y = 0; y < 8; y++)
		{
			cout << 8 - y << " ";
			for (int x = 0; x < 8; x++)
				cout << (Grid[x][y] ? Grid[x][y]->symbol() : '-') << ' ';
			cout << "\n";
		}
		cout << "  a b c d e f g h\n";
	}
};
void Bishop::move(ChessPoint destination)
{
	if (destination == point)
		throw "Фигура уже стоит на этой клетке";
	if (!onBoardPoint(destination))
		throw "Клетки назначения нет на доске";

	Point cur(point), next(destination);
	int ddx = next.X - cur.X, ddy = next.Y - cur.Y; // расстояние по осям
	if (abs(ddx) != abs(ddy))
		throw "Слон ходит только по диагонали";

	int dx = ddx > 0 ? 1 : -1;   
	int dy = ddy > 0 ? 1 : -1;  
	
	for (int x = cur.X + dx, y = cur.Y + dy; x != next.X; x += dx, y += dy)
		if (board.FigureOnCell(ChessPoint(Point(x, y))) != none)
			throw "На пути слона стоит фигура";

	if (board.FigureOnCell(destination) == team)
		throw "Клетка назначения занята своей фигурой";

	point = destination;   
}


class MagicFlower
{
	int size;
	Color color;
	static int WhiteCount;
	static int PinkCount;
	void incrementCount(Color c)
	{
		switch (c)
		{
		case white:
			++WhiteCount;
			break;
		case pink:
			++PinkCount;
			break;
		}
	}
	void decrementCount(Color c)
	{
		switch (c)
		{
		case white:
			--WhiteCount;
			break;
		case pink:
			--PinkCount;
			break;
		}
	}
public:
	MagicFlower(int s, Color c) : size(s)
	{
		if (c == white || c == pink)
			color = c;
		else
			color = (PinkCount > WhiteCount) ? white : pink;
		incrementCount(color);
	}
	~MagicFlower()
	{
		decrementCount(color);
	}
	MagicFlower(const MagicFlower& other) : size(other.size), color(other.color) {
		incrementCount(color);
	}

	MagicFlower& operator=(const MagicFlower& other) {
		if (this != &other) {
			decrementCount(color);
			size = other.size;
			color = other.color;
			incrementCount(color);
		}
		return *this;
	}
	void print()
	{
		cout << size << " лепестков ";
		switch (color)
		{
		case white:
			cout << "белого ";
			break;
		case pink:
			cout << "розового ";
			break;
		}
		cout << " цвета\n";
	}
};
int MagicFlower::WhiteCount = 0;
int MagicFlower::PinkCount = 0;
bool isPerfectNumber(int n)
{
	if (n < 1)
		throw InvalidArgument("Количество лепестков не может быть меньше 1 ");

	int SumOfDels = 0;
	for (int i = n - 1; i > 0; i--)
	{
		if (n % i == 0)
			SumOfDels += i;
	}
	return (SumOfDels == n) ? true : false;

}
MagicFlower MFC(int n, Color c)
{
	if (isPerfectNumber(n))
	{
		MagicFlower res(n, c);
		return res;
	}
	else
		throw InvalidArgument("Указанное число лепестков несовершенно ");
}


class WaterFinished : public exception
{

public:
	WaterFinished(){}
	~WaterFinished(){}

	const char* what() const noexcept override
	{
		return "Вода закончилась ";
	}
};
class DoorOpened : public exception
{

public:
	DoorOpened() {}
	~DoorOpened() {}

	const char* what() const noexcept override
	{
		return "Дверь стиралки открыта ";
	}
};
class WrongObjecctInside : public exception
{

public:
	WrongObjecctInside() {}
	~WrongObjecctInside() {}

	const char* what() const noexcept override
	{
		return "Внутри стиралки посторонний объект ";
	}
};

class WashingMachine
{

public:
	WashingMachine(){}
	~WashingMachine(){}

	void wash()
	{
		int res = rand() % 4;
		switch (res)
		{
		case 0:
			cout << "Стирка прошла успешно ";
			break;

		case 1:
			throw WaterFinished();
			break;

		case 2:
			throw DoorOpened();
			break;

		case 3:
			throw WrongObjecctInside();
			break;
		default:
			return;
		}

	}
};


class LibraryException : public exception
{
protected:
	string err;
public:
	LibraryException(string e) { err = e; }
	~LibraryException(){}
	const char* what() const noexcept override
	{
		return err.c_str();
	}
};
class BookNotFoundException : public LibraryException
{

public:
	BookNotFoundException(): LibraryException("Книга с таким названием не найдена в каталоге "){}
	~BookNotFoundException(){}

};
class BookAlreadyCheckedOutException : public LibraryException
{

public:
	BookAlreadyCheckedOutException() : LibraryException("Книга уже выдана другому читателю ") {}
	~BookAlreadyCheckedOutException(){}

};

class Library
{

public:
	Library(){}
	~Library(){}

	void CheckOutBook(string title)
	{
		if (title == "Муму")
			cout << "Книга есть в библиотеке \n";
		else if (title == "Война и мир")
			throw BookAlreadyCheckedOutException();
		else
			throw BookNotFoundException();
	}
};

void printINT(string input)
{
	try
	{
		size_t pos = 0;
		int number = stoi(input, &pos);
		if (pos != input.length()) {
			throw std::invalid_argument("обнаружены лишние символы после числа ");
		}
		cout << "Получено число: " << number << '\n';
	}
	catch (invalid_argument& e)
	{
		cerr << "Ошибка: Строка не является числом (" << e.what() << ")\n";
	}
	catch (out_of_range& e)
	{
		cerr << "Ошибка: Число выходит за пределы int (" << e.what() << ")\n";
	}
}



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
			system("cls");
			try {
				cout << "\n\n";
				ChessBoard board(ChessPoint('F', 1));
				for (int x = 0; x < 5; x++)
				{
					try
					{
						board.print();
						string f, t;
						cout << "Введите ваш ход: \nОт ";
						cin >> f; cout << "К  "; cin >> t;
						system("cls");
						board.step(f, t);
						cout << "\n\n";
					}
					catch (const char* msg)
					{
						cout << "Ошибка: " << msg << "\n\n";
					}
				}
			}
			catch (const char* msg)
			{
				system("cls");
				cout << "Ошибка инициализации: " << msg << "\n\n";
			}
			break;
		}
		case 3:
		{
			try
			{
				MagicFlower r1 = MFC(6, white);
				MagicFlower r2 = MFC(28, pink);
				MagicFlower r3 = MFC(6, pink);
				MagicFlower r4 = MFC(28, black);
				MagicFlower r5 = MFC(28, black);
				MagicFlower r6 = MFC(496, black);
				r1.print();
				r2.print();
				r3.print();
				r4.print();
				r5.print();
				r6.print();
			}
			catch (InvalidArgument msg)
			{
				cout << "Ошибка: " << msg;
			}
			break;
		}
		case 4:
		{
			WashingMachine machine;
			try
			{
				machine.wash();
				cout << '\n';
			}
			catch (exception& e)
			{
				cerr << "Ошибка: " << e.what() << '\n';
			}
			break;
		}
		case 5:
		{
			Library lib;
				while (true)
				{
					try
					{
						string name;
						cout << "Введите название книги: "; getline(cin >> ws, name);
						lib.CheckOutBook(name);
					}
					//catch (BookNotFoundException& e)
					//{
					//	cerr << "Ошибка: " << e.what() << '\n';
					//}
					//catch (BookAlreadyCheckedOutException& e)
					//{
					//	cerr << "Ошибка: " << e.what() << '\n';
					//}
					catch (LibraryException& e)
					{
						cerr << "Ошибка: " << e.what() << '\n';
					}
				}
			break;
		}
		case 6:
		{
			printINT("123abc");
			break;
		}
		case 0:
			return 0;
		}
		cout << "\n";
		system("pause");
	}
}