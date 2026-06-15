#include "ProjectSystem.h"

#include <clocale>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    std::setlocale(LC_ALL, "");

#ifdef _WIN32
    constexpr UINT chineseConsoleCodePage = 936;
    SetConsoleOutputCP(chineseConsoleCodePage);
    SetConsoleCP(chineseConsoleCodePage);
#endif

    std::cout << "欢迎进入软件项目任务信息管理系统。\n";
    ProjectSystem system;
    system.run();
    return 0;
}
