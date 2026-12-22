#include <iostream>
#include <string>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <conio.h>
using namespace std;

unsigned char toupper_r(unsigned char r)
{
    if ((r > 223) && (r < 255))
    {
        r -= 32;
    }
    else if (r == 184)
    {
        r = 168;
    }
    else
    {
        r = toupper(r);
    }
    return r;
}
unsigned char tolower_r(unsigned char r)
{
    if ((r > 191) && (r < 224))
    {
        r += 32;
    }
    else if (r == 168)
    {
        r = 184;
    }
    else
    {
        r = tolower(r);
    }
    return r;
}
void one_space(string& str)
{
    string res;
    bool prevSpace = false;
    for (char c : str)
    {
        if (isspace(static_cast<unsigned char>(c)))
        {
            if (!prevSpace && !res.empty())
                res += ' ';
            prevSpace = true;
        }
        else
        {
            res += c;
            prevSpace = false;
        }
    }

    if (!res.empty() && res.back() == ' ')
        res.pop_back();
    str = res;
}

int countWords(const string& str)
{
    string s = str;
    one_space(s);

    if (s.size() == 0)
        return 0;
    int count = 1;
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == ' ')
            count++;
    }
    return count;
}

bool isPalindrome(string s)
{
    
    for (size_t i = 0; i < s.size() / 2; i++)
    {
        if (toupper_r(s[i]) != toupper_r(s[s.size() - 1 - i]))
            return false;
    }
    return true;
}

string decryptCaesar(string s, int k)
{
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] >= 'A' && s[i] <= 'Z')
        {
            s[i] = char('A' + (s[i] - 'A' - k + 26) % 26);
        }
        if (s[i] >= 'a' && s[i] <= 'z')
        {
            s[i] = char('a' + (s[i] - 'a' - k + 26) % 26);
        }
        if (s[i] >= 'А' && s[i] <= 'Я')
        {
            s[i] = toupper_r(char('А' + (s[i] - 'Я' - k + 31) % 31));
        }
        if (s[i] >= 'а' && s[i] <= 'я')
        {
            s[i] = tolower_r(char('а' + (s[i] - 'я' - k + 31) % 31));
        }
        
    }
    return s;
}

bool validIPPart(const string& part)
{
    if (part.empty())
        return false;

    int value = 0;
    for (size_t i = 0; i < part.size(); i++)
    {
        if (!isdigit(static_cast<unsigned char>(part[i])))
            return false;

        value = value * 10 + (part[i] - '0');
        if (value > 255)
            return false;
    }
    return true;
}
bool isIP(const string& s)
{
    size_t start = 0;

    for (int i = 0; i < 3; i++)
    {
        size_t pos = s.find('.', start);
        if (pos == string::npos)
            return false;

        if (!validIPPart(s.substr(start, pos - start)))
            return false;

        start = pos + 1;
    }

    if (s.find('.', start) != string::npos)
        return false;

    return validIPPart(s.substr(start));
}

void ReplaceAll(string& text, const string& target, const string& replacement)
{
    if (target.empty())
        return;

    size_t pos = 0;
    while ((pos = text.find(target, pos)) != string::npos)
    {
        text.replace(pos, target.size(), replacement);
        pos += replacement.size();
    }
}

string MaskCardNumber(const string& card)
{
    if (card.size() <= 4)
        return card;

    string result;
    for (size_t i = 0; i < card.size() - 4; i++)
        result += '*';

    result.append(card, card.size() - 4, 4);
    return result;
}

string GetExtension(const string& filename)
{
    size_t pos = filename.find('.');
    if (pos == string::npos)
        return "";

    return filename.substr(pos + 1);
}

bool IsExtension(const string& filename, const string& ext)
{
    return GetExtension(filename).compare(ext) == 0;
}

void LegacyLog(const char* message)
{
    printf("[LOG] %s\n", message);
}

int main()
{
    system("chcp 1251");

    int choose;
    string s1, s2, s3;

    while (true)
    {
        system("cls");

        cout << "** Меню **\n\n";
        cout << "1. Подсчёт слов в строке\n";
        cout << "2. Проверка на палиндром\n";
        cout << "3. Шифр Цезаря: расшифровка\n";
        cout << "4. Проверка IP-адреса\n";
        cout << "5. Найти и заменить все вхождения\n";
        cout << "6. Маскировка номера банковской карты\n";
        cout << "7. Определение расширения файла\n";
        cout << "8. Мост к устаревшему API через c_str()\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";
        cin >> choose;

        switch (choose)
        {
        case 1:
            system("cls");
            cout << "Введите строку: ";
            cin.ignore();
            getline(cin, s1);
            cout << "Количество слов: " << countWords(s1) << '\n';
            system("pause");
            break;

        case 2:
            system("cls");
            cout << "Введите строку: ";
            cin.ignore();
            getline(cin, s1);

            if (isPalindrome(s1))
                cout << "Палиндром\n";
            else
                cout << "Не палиндром\n";

            system("pause");
            break;

        case 3:
        {
            system("cls");
            cout << "Введите шифровку: ";
            cin.ignore();
            getline(cin, s1);

            int k;
            cout << "Введите K: ";
            cin >> k;

            cout << "Результат расшифровки: " << decryptCaesar(s1, k) << '\n';
            system("pause");
            break;
        }

        case 4:
            system("cls");
            cout << "Введите IP-адрес: ";
            cin.ignore();
            getline(cin, s1);

            cout << (isIP(s1) ? 1 : 0) << '\n';
            system("pause");
            break;

        case 5:
            system("cls");
            cout << "Введите текст: ";
            cin.ignore();
            getline(cin, s1);

            cout << "Что заменить: ";
            getline(cin, s2);

            cout << "На что заменить: ";
            getline(cin, s3);

            ReplaceAll(s1, s2, s3);
            cout << "Результат: " << s1 << '\n';
            system("pause");
            break;

        case 6:
            system("cls");
            cout << MaskCardNumber("4111111111111111") << '\n';
            cout << MaskCardNumber("378282246310005") << '\n';
            system("pause");
            break;

        case 7:
            system("cls");
            cout << "archive.tar.gz -> " << GetExtension("archive.tar.gz") << '\n';
            cout << "photo.jpg -> " << GetExtension("photo.jpg") << '\n';
            cout << "README -> [" << GetExtension("README") << "]\n";

            cout << (IsExtension("photo.jpg", "jpg") ? "да" : "нет") << '\n';

            cout << (IsExtension("archive.tar.gz", "gz") ? "да" : "нет") << '\n';
            system("pause");
            break;

        case 8:
        {
            system("cls");

            string message = "2026-12-22 12:00:00 ";
            message += "Event: ";
            message += "application started";

            LegacyLog(message.c_str());
            system("pause");
            break;
        }

        case 0:
            exit(0);
            break;

        default:
            cout << "Ошибка\n";
            system("pause");
            break;
        }
    }

    return 0;
}