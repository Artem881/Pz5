#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <clocale>

void SortStrings(const TCHAR* arr[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (_tcscmp(arr[j], arr[j + 1]) > 0)
            {
                const TCHAR* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void PrintStrings(const TCHAR* arr[], int count)
{
    for (int i = 0; i < count; i++)
    {
        _tprintf(_TEXT("  [%d] %s\n"), i, arr[i]);
    }
    _tprintf(_TEXT("---------------------------------------\n"));
}

int _tmain(int argc, _TCHAR* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    _wsetlocale(LC_ALL, L"Ukrainian");

    _tprintf(_TEXT("=== ДЕМОНСТРАЦІЯ УНІВЕРСАЛЬНОГО СОРТУВАННЯ РЯДКІВ ===\n\n"));

#ifdef UNICODE
    _tprintf(_TEXT("Поточна конфігурація проекту: UNICODE (2 байти на символ)\n\n"));
#else
    _tprintf(_TEXT("Поточна конфігурація проекту: ANSI / MULTI-BYTE (1 байт на символ)\n\n"));
#endif

    const int SIZE = 5;
    const TCHAR* textLines[SIZE] = {
        _TEXT("Яблуко"),
        _TEXT("Ананас"),
        _TEXT("Вишня"),
        _TEXT("Груша"),
        _TEXT("Банан")
    };

    _tprintf(_TEXT("Масив до сортування:\n"));
    PrintStrings(textLines, SIZE);

    SortStrings(textLines, SIZE);

    _tprintf(_TEXT("Масив після сортування (в порядку зростання):\n"));
    PrintStrings(textLines, SIZE);

    return 0;
}