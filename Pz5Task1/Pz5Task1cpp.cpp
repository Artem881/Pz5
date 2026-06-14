#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <clocale>

enum COMP_RESULT {
    DIRS_EQUAL = 0,     
    DIRS_NOT_EQUAL,     
    INVALID_PARAMETERS  
};

int CompareDirectories(const TCHAR* tcPath1, const TCHAR* tcPath2)
{
    if (!tcPath1 || !tcPath2)
    {
        return INVALID_PARAMETERS;
    }

    size_t len1 = _tcslen(tcPath1);
    size_t len2 = _tcslen(tcPath2);

    if (len1 > 0 && tcPath1[len1 - 1] == _TEXT('\\'))
    {
        len1--;
    }

    if (len2 > 0 && tcPath2[len2 - 1] == _TEXT('\\'))
    {
        len2--;
    }

    if (len1 != len2)
    {
        return DIRS_NOT_EQUAL;
    }

    if (len1 == 0)
    {
        return DIRS_EQUAL;
    }

    if (_tcsnicmp(tcPath1, tcPath2, len1) == 0)
    {
        return DIRS_EQUAL;
    }

    return DIRS_NOT_EQUAL;
}

void RunTest(const TCHAR* p1, const TCHAR* p2)
{
    int res = CompareDirectories(p1, p2);

    _tprintf(_TEXT(" Шлях 1: %s\n"), p1);
    _tprintf(_TEXT(" Шлях 2: %s\n"), p2);
    _tprintf(_TEXT(" Результат: "));

    if (res == DIRS_EQUAL)
        _tprintf(_TEXT("ОДНАКОВІ (OK)\n"));
    else if (res == DIRS_NOT_EQUAL)
        _tprintf(_TEXT("РІЗНІ (Different)\n"));
    else
        _tprintf(_TEXT("ПОМИЛКА (NULL параметри)\n"));

    _tprintf(_TEXT("--------------------------------------------------\n"));
}

int _tmain(int argc, _TCHAR* argv[])
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    _wsetlocale(LC_ALL, L"Ukrainian");

    _tprintf(_TEXT("=== ТЕСТУВАННЯ УНІВЕРСАЛЬНОЇ ФУНКЦІЇ ПОРІВНЯННЯ КАТАЛОГІВ ===\n\n"));

#ifdef UNICODE
    _tprintf(_TEXT("[Конфігурація середовища: UNICODE / Двобайтова]\n\n"));
#else
    _tprintf(_TEXT("[Конфігурація середовища: ANSI / Однобайтова]\n\n"));
#endif

    RunTest(_TEXT("C:\\Windows\\System32"), _TEXT("c:\\windows\\system32"));
    RunTest(_TEXT("D:\\MyProjects\\"), _TEXT("D:\\MyProjects"));
    RunTest(_TEXT("c:\\user\\downloads"), _TEXT("C:\\User\\Downloads\\"));
    RunTest(_TEXT("E:\\Games\\"), _TEXT("e:\\GAMES\\"));
    RunTest(_TEXT("C:\\Program Files"), _TEXT("C:\\ProgramData"));

    return 0;
}