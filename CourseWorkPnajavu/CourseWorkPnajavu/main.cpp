#include <iostream>
#include <string>
#include "ConsoleUI.h"
#include "Exceptions.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // русские буквы в консоли Windows
    SetConsoleCP(CP_UTF8);
#endif

    std::string dataDir = (argc > 1) ? argv[1] : "data";  // каталог с файлами данных

    try {
        ConsoleUI ui(dataDir);  // загружает данные из файлов
        ui.run();
    } catch (const HrException& e) {
        std::cout << "Критическая ошибка: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cout << "Непредвиденная ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
