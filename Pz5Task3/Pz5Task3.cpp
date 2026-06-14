#include <windows.h>
#include <tchar.h>
#include <iostream>
#include <clocale>

BOOL IsStringUnicode(const void* ptr)
{
    if (!ptr) return FALSE;

    int flags = IS_TEXT_UNICODE_STATISTICS | IS_TEXT_UNICODE_CONTROLS;

    BOOL bRes = IsTextUnicode(ptr, 256, &flags);

    const char* bytePtr = (const char*)ptr;
    if (!bRes && bytePtr[1] == 0 && bytePtr[3] == 0 && bytePtr[0] != 0)
    {
        bRes = TRUE;
    }

    return bRes;
}

int CompareUnknownTexts(const void* Text1, const void* Text2)
{
    BOOL b1 = IsStringUnicode(Text1);
    BOOL b2 = IsStringUnicode(Text2);

    wchar_t* p1 = NULL;
    wchar_t* p2 = NULL;

    if (!b1)
    {
        size_t len = strlen((const char*)Text1) + 1;
        p1 = new wchar_t[len];
        MultiByteToWideChar(CP_ACP, 0, (const char*)Text1, -1, p1, (int)len);
    }
    else
    {
        p1 = (wchar_t*)Text1;
    }

    if (!b2)
    {
        size_t len = strlen((const char*)Text2) + 1;
        p2 = new wchar_t[len];
        MultiByteToWideChar(CP_ACP, 0, (const char*)Text2, -1, p2, (int)len);
    }
    else
    {
        p2 = (wchar_t*)Text2;
    }

    int result = _wcsicmp(p1, p2);

    if (!b1) delete[] p1;
    if (!b2) delete[] p2;

    return result;
}

void SortUnknownEncodingStrings(void* arr[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (CompareUnknownTexts(arr[j], arr[j + 1]) > 0)
            {
                void* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void PrintUnknownElement(int index, const void* ptr)
{
    if (IsStringUnicode(ptr))
    {
        wprintf(L"  [%d] [Unicode] %ls\n", index, (const wchar_t*)ptr);
    }
    else
    {
        printf("  [%d] [ASCII]   %s\n", index, (const char*)ptr);
    }
}

int _tmain(int argc, _TCHAR* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    _wsetlocale(LC_ALL, L"Ukrainian");

    _tprintf(_TEXT("=== СОРТУВАННЯ МАСИВУ З НЕВІДОМИМ КОДУВАННЯМ РЯДКІВ ===\n\n"));

    const int SIZE = 6;
    void* mixedLines[SIZE] = {
        (void*)"Чернівці",          
        (void*)L"Київ",             
        (void*)"Харків",            
        (void*)L"Одеса",            
        (void*)"Львів",             
        (void*)L"Дніпро"            
    };

    _tprintf(_TEXT("Масив ДО сортування (вхідний хаотичний стан):\n"));
    for (int i = 0; i < SIZE; i++)
    {
        PrintUnknownElement(i, mixedLines[i]);
    }
    _tprintf(_TEXT("-------------------------------------------------------\n"));

    SortUnknownEncodingStrings(mixedLines, SIZE);

    _tprintf(_TEXT("Масив ПІСЛЯ сортування (впорядкований за зростанням):\n"));
    for (int i = 0; i < SIZE; i++)
    {
        PrintUnknownElement(i, mixedLines[i]);
    }
    _tprintf(_TEXT("-------------------------------------------------------\n"));

    return 0;
}