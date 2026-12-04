#include "filey.h"
#include "log.h"
#include <fstream>
#include <sstream>
#include <string>

std::string readFile(const std::string& path)
{
    std::ifstream in(path);
    if (!in.is_open()) {
        logErr("Открытие файла " + path + " неуспешно");
        return "";
    }

    std::ostringstream ss;
    ss << in.rdbuf(); // Читает весь файл целиком без изменения переносов строк
    return ss.str();
}
