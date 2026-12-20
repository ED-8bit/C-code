#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;


template<class T1>
class List
{
	struct Node {
		T1 elem;
		Node* next;
		Node(T1 e, Node* n = nullptr) : elem(e), next(n) {}
	};

	Node* root;
	Node** last;
public:
	List() : root(nullptr), last(&root) {}
	~List()
	{
		Node* CurNode = root;
		Node* NextNode;
		while (CurNode != nullptr)
		{
			NextNode = CurNode->next;
			delete CurNode;
			CurNode = NextNode;
		}
	}
	bool IsEmpty() {
		return root == nullptr;
	}
	void AddFront(T1 value)
	{
		Node* NewRoot = new Node(value, root);
		root = NewRoot;
		if (*last == root)
			last = &NewRoot->next;
	}
	void AddBack(T1 value)
	{
		Node* NewLast = new Node(value);
		*last = NewLast;
		last = &NewLast->next;
	}
	void Remove(T1 value)
	{
		Node* back = nullptr, * cur = root;
		while (cur != nullptr)
		{
			if (cur->elem == value)
			{
				if (back == nullptr)
					root = cur->next;
				else
					back->next = cur->next;

				if (cur->next == nullptr) // удалили последний элемент
				{
					if (back == nullptr) last = &root;
					else last = &back->next;
				}
				delete cur;
				break;
			}
			back = cur;
			cur = cur->next;
		}
	}
	T1 Get(int index)
	{
		if (index < 0)
			throw invalid_argument("Номер не может быть отрицательным");
		Node* cur = root;
		for (int i = 0; i < index && cur != nullptr; i++)
			cur = cur->next;
		if (cur == nullptr)
			throw invalid_argument("Нет элемента с таким номером");
		return cur->elem;
	}
	T1 PopFront()
	{
		if (IsEmpty())
			throw invalid_argument("Список пуст");
		Node* old = root;
		T1 value = old->elem;
		root = old->next;
		if (root == nullptr)
			last = &root;
		delete old;
		return value;
	}
	friend ostream& operator<<(ostream& out, List& l)
	{
		for (Node* cur = l.root; cur != nullptr; cur = cur->next)
			out << cur->elem << ' ';
		return out;
	}
	void Print()
	{
		if (!IsEmpty())
			cout << *this << '\n';
	}
};
template<class K, class V>
class Dictionary
{
	struct Node {
		K key;
		V value;
		Node* next;
		Node(K k, V v, Node* n = nullptr) : key(k), value(v), next(n) {}
	};

	Node* root;
	Node** last;

	Node* FindNode(K key)
	{
		for (Node* cur = root; cur != nullptr; cur = cur->next)
			if (cur->key == key)
				return cur;
		return nullptr;
	}
public:
	Dictionary() : root(nullptr), last(&root) {}
	~Dictionary()
	{
		Node* CurNode = root;
		Node* NextNode;
		while (CurNode != nullptr)
		{
			NextNode = CurNode->next;
			delete CurNode;
			CurNode = NextNode;
		}
	}
	bool IsEmpty() {
		return root == nullptr;
	}
	bool Contains(K key)
	{
		return FindNode(key) != nullptr;
	}
	void Add(K key, V value)
	{
		Node* found = FindNode(key);
		if (found != nullptr)
		{
			found->value = value;
			return;
		}
		Node* NewLast = new Node(key, value);
		*last = NewLast;
		last = &NewLast->next;
	}
	void Remove(K key)
	{
		Node* back = nullptr, * cur = root;
		while (cur != nullptr)
		{
			if (cur->key == key)
			{
				if (back == nullptr)
					root = cur->next;
				else
					back->next = cur->next;

				if (cur->next == nullptr)
				{
					if (back == nullptr) last = &root;
					else last = &back->next;
				}
				delete cur;
				break;
			}
			back = cur;
			cur = cur->next;
		}
	}
	V Get(K key)
	{
		Node* found = FindNode(key);
		if (found == nullptr)
			throw invalid_argument("Ключ не найден");
		return found->value;
	}
	friend ostream& operator<<(ostream& out, Dictionary& d)
	{
		for (Node* cur = d.root; cur != nullptr; cur = cur->next)
			out << cur->key << ": " << cur->value << '\n';
		return out;
	}
	void Print()
	{
		cout << *this;
	}
};
template <class T>
struct Pair
{
	T p1;
	T p2;
};
struct LZ77Token
{
	int offset;
	int length;
	char next_char;
};
class LZ77Encoder
{
	int window_size;
	int lookahead;
public:
	LZ77Encoder(int w = 4096, int l = 18) : window_size(w), lookahead(l) {}
	~LZ77Encoder(){}
	
	Pair<int> find_longest_match(string data, int curPos)
	{
		int best_offset = 0, best_length = 0;
		int window_start = max(0, curPos - window_size);

		for (size_t i = window_start; i < curPos; i++)
		{
			int length = 0;
			while ((length < lookahead) && (curPos + length < data.size()) && (data[i + length] == data[curPos + length]))
			{
				length++;
			}
			if (length > best_length)
			{
				best_offset = curPos - i;
				best_length = length;
			}
		}

		return Pair<int>{best_offset, best_length};
	}
	List<LZ77Token> encode(string data)
	{
		List<LZ77Token> tokens;
		int pos = 0;
		int n = data.size();

		while (pos < n)
		{
			Pair<int> OL = find_longest_match(data, pos);
			int offset = OL.p1, length = OL.p2;
			char next_char;

			if (pos + length < n)
			{
				next_char = data[pos + length];
			}

			tokens.AddBack(LZ77Token{ offset, length, next_char });
			pos += length + 1;

		}
		return tokens;
	}
	string decode(List<LZ77Token> tokens)
	{
		string output;
		while (!tokens.IsEmpty())
		{
			LZ77Token token = tokens.PopFront();
			if (token.length > 0)
			{
				int start_pos = output.size() - token.offset;
				for (size_t i = 0; i < token.length; i++)
				{
					
				}
			}
		}
	}
};



int main()
{


	return 0;
}