#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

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

int main()
{
    system("chcp 1251");
	
	dot3D a, b;
	cin >> a >> b;
	ostringstream oss;
	istringstream iss; // прием строки
	oss << a << b;
	string result = oss.str();
	cout << result;
	return 0;
}